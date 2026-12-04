using System;
using System.Collections.Generic;
using System.Linq;

namespace FileSystemSim
{
    // ==================== ПРАВА ДОСТУПА ====================
    [Flags]
    public enum AccessRights
    {
        None = 0,
        Read = 1,
        Write = 2,
        Delete = 4,
        Full = Read | Write | Delete
    }

    // ==================== БАЗОВЫЙ КЛАСС ====================
    public abstract class FileSystemItem
    {
        private string _name;
        private DateTime _created;
        private DateTime _modified;
        private bool _isSystem;

        public string Name
        {
            get => _name;
            protected set
            {
                if (string.IsNullOrWhiteSpace(value))
                    throw new ArgumentException("Имя не может быть пустым.");
                _name = value;
            }
        }

        public DateTime Created
        {
            get => _created;
            protected set => _created = value;
        }

        public DateTime Modified
        {
            get => _modified;
            protected set => _modified = value;
        }

        public bool IsSystem
        {
            get => _isSystem;
            protected set => _isSystem = value;
        }

        public AccessRights Rights { get; set; } = AccessRights.Full;

        protected FileSystemItem(string name, bool isSystem = false)
        {
            Name = name;
            _created = DateTime.Now;
            _modified = DateTime.Now;
            _isSystem = isSystem;
        }

        public abstract long GetSize();
        public abstract FileSystemItem Clone();

        // Теперь public — доступно из FileSystemService
        public void CheckAccess(AccessRights required)
        {
            if ((Rights & required) != required)
                throw new UnauthorizedAccessException(
                    $"Нет прав ({required}) для '{Name}'. Текущие права: {Rights}.");
        }

        public void CheckSystem()
        {
            if (IsSystem)
                throw new InvalidOperationException(
                    $"'{Name}' — системный элемент, операция запрещена.");
        }

        public virtual void PrintInfo(string indent = "")
        {
            string sys = IsSystem ? " [SYSTEM]" : "";
            Console.WriteLine($"{indent}{GetType().Name}: {Name} " +
                              $"({GetSize()} байт){sys}");
        }
    }

    // ==================== ФАЙЛ ====================
    public class File : FileSystemItem
    {
        private long _size;

        public long Size
        {
            get => _size;
            set
            {
                if (value < 0) throw new ArgumentException("Размер не может быть отрицательным.");
                _size = value;
                Modified = DateTime.Now;
            }
        }

        public File(string name, long size, bool isSystem = false)
            : base(name, isSystem)
        {
            Size = size;
        }

        public override long GetSize() => _size;

        public override FileSystemItem Clone()
        {
            return new File(Name, _size, IsSystem) { Rights = Rights };
        }
    }

    // ==================== ПАПКА ====================
    public class Folder : FileSystemItem
    {
        private readonly List<FileSystemItem> _children = new List<FileSystemItem>();

        public IReadOnlyList<FileSystemItem> Children => _children;

        public Folder(string name, bool isSystem = false)
            : base(name, isSystem) { }

        public override long GetSize()
        {
            long total = 0;
            foreach (var child in _children)
                total += child.GetSize();
            return total;
        }

        // Проверка циклической ссылки
        private bool ContainsItem(FileSystemItem target)
        {
            if (ReferenceEquals(this, target)) return true;
            foreach (var child in _children)
            {
                if (ReferenceEquals(child, target)) return true;
                if (child is Folder f && f.ContainsItem(target)) return true;
            }
            return false;
        }

        public void Add(FileSystemItem item)
        {
            if (item == null) throw new ArgumentNullException(nameof(item));

            CheckAccess(AccessRights.Write);

            // Проверка цикла: добавляемая папка не должна содержать нас
            if (item is Folder f && f.ContainsItem(this))
                throw new InvalidOperationException(
                    $"Добавление '{item.Name}' в '{Name}' создаст циклическую ссылку.");

            // Проверка на дубликат имени
            if (_children.Any(c => c.Name == item.Name))
                throw new InvalidOperationException(
                    $"Элемент с именем '{item.Name}' уже существует в '{Name}'.");

            _children.Add(item);
            Modified = DateTime.Now;
            Console.WriteLine($"В '{Name}' добавлен '{item.Name}'.");
        }

        public void Remove(FileSystemItem item)
        {
            if (item == null) throw new ArgumentNullException(nameof(item));
            if (!_children.Contains(item))
                throw new InvalidOperationException($"'{item.Name}' не найден в '{Name}'.");

            CheckAccess(AccessRights.Delete);
            item.CheckSystem();

            _children.Remove(item);
            Modified = DateTime.Now;
            Console.WriteLine($"Из '{Name}' удалён '{item.Name}'.");
        }

        // Внутренний метод без проверки системности — для использования в Move
        public void RemoveInternal(FileSystemItem item)
        {
            if (item == null) throw new ArgumentNullException(nameof(item));
            if (!_children.Contains(item))
                throw new InvalidOperationException($"'{item.Name}' не найден в '{Name}'.");

            CheckAccess(AccessRights.Delete);
            _children.Remove(item);
            Modified = DateTime.Now;
        }

        public override FileSystemItem Clone()
        {
            var copy = new Folder(Name, IsSystem) { Rights = Rights };
            foreach (var child in _children)
                copy._children.Add(child.Clone());
            return copy;
        }

        public FileSystemItem Find(string name)
        {
            CheckAccess(AccessRights.Read);

            foreach (var child in _children)
            {
                if (child.Name == name) return child;
                if (child is Folder f)
                {
                    var found = f.Find(name);
                    if (found != null) return found;
                }
            }
            return null;
        }

        public List<FileSystemItem> FindAll(Func<FileSystemItem, bool> predicate)
        {
            CheckAccess(AccessRights.Read);

            var result = new List<FileSystemItem>();
            foreach (var child in _children)
            {
                if (predicate(child)) result.Add(child);
                if (child is Folder f)
                    result.AddRange(f.FindAll(predicate));
            }
            return result;
        }

        public override void PrintInfo(string indent = "")
        {
            base.PrintInfo(indent);
            foreach (var child in _children)
                child.PrintInfo(indent + "    ");
        }
    }

    // ==================== СЕРВИС ОПЕРАЦИЙ ====================
    public static class FileSystemService
    {
        public static FileSystemItem Copy(FileSystemItem source, Folder target)
        {
            if (source == null) throw new ArgumentNullException(nameof(source));
            if (target == null) throw new ArgumentNullException(nameof(target));

            source.CheckAccess(AccessRights.Read);
            target.CheckAccess(AccessRights.Write);

            var copy = source.Clone();
            target.Add(copy);
            Console.WriteLine($"Скопировано: '{source.Name}' -> '{target.Name}'.");
            return copy;
        }

        public static void Move(FileSystemItem source, Folder sourceParent, Folder target)
        {
            if (source == null) throw new ArgumentNullException(nameof(source));
            if (sourceParent == null) throw new ArgumentNullException(nameof(sourceParent));
            if (target == null) throw new ArgumentNullException(nameof(target));

            source.CheckSystem(); // системные не перемещаем
            source.CheckAccess(AccessRights.Write);
            target.CheckAccess(AccessRights.Write);

            sourceParent.RemoveInternal(source);
            target.Add(source);
            Console.WriteLine($"Перемещено: '{source.Name}' из '{sourceParent.Name}' в '{target.Name}'.");
        }

        public static void Delete(FileSystemItem item, Folder parent)
        {
            if (item == null) throw new ArgumentNullException(nameof(item));
            if (parent == null) throw new ArgumentNullException(nameof(parent));

            parent.Remove(item); // внутри уже есть все проверки
        }
    }

    // ==================== MAIN ====================
    class Program
    {
        static void Main()
        {
            Console.WriteLine("=== СОЗДАНИЕ СТРУКТУРЫ ===\n");

            var root = new Folder("C:");
            var windows = new Folder("Windows", isSystem: true);
            var system32 = new Folder("System32", isSystem: true);
            system32.Add(new File("kernel32.dll", 1024000, isSystem: true));
            system32.Add(new File("user32.dll", 512000, isSystem: true));
            windows.Add(system32);

            var users = new Folder("Users");
            var john = new Folder("John");
            john.Add(new File("doc.txt", 2048));
            john.Add(new File("photo.jpg", 524288));
            users.Add(john);

            root.Add(windows);
            root.Add(users);
            root.Add(new File("readme.txt", 128));

            Console.WriteLine("\n=== СТРУКТУРА ===");
            root.PrintInfo();

            Console.WriteLine($"\nОбщий размер C:: {root.GetSize()} байт");

            Console.WriteLine("\n=== ПОИСК ===");
            var found = root.Find("doc.txt");
            Console.WriteLine(found != null
                ? $"Найден: {found.Name} ({found.GetSize()} байт)"
                : "Не найден");

            var allTxt = root.FindAll(i => i.Name.EndsWith(".txt"));
            Console.WriteLine($"Найдено .txt файлов: {allTxt.Count}");

            Console.WriteLine("\n=== КОПИРОВАНИЕ ===");
            var doc = root.Find("doc.txt");
            FileSystemService.Copy(doc, users);

            Console.WriteLine("\n=== ПЕРЕМЕЩЕНИЕ ===");
            var readme = root.Find("readme.txt");
            FileSystemService.Move(readme, root, john);

            Console.WriteLine("\n=== УДАЛЕНИЕ ===");
            var photo = root.Find("photo.jpg");
            try
            {
                FileSystemService.Delete(photo, john);
            }
            catch (Exception ex)
            {
                Console.WriteLine($"Ошибка: {ex.Message}");
            }

            Console.WriteLine("\n=== ЗАЩИТА СИСТЕМНЫХ ФАЙЛОВ ===");
            var dll = root.Find("kernel32.dll");
            try
            {
                FileSystemService.Delete(dll, system32);
            }
            catch (Exception ex)
            {
                Console.WriteLine($"Ошибка: {ex.Message}");
            }

            Console.WriteLine("\n=== ЗАЩИТА ОТ ЦИКЛОВ ===");
            try
            {
                john.Add(root); // попытка добавить корень внутрь его же подпапки
            }
            catch (Exception ex)
            {
                Console.WriteLine($"Ошибка: {ex.Message}");
            }

            Console.WriteLine("\n=== ПРОВЕРКА ПРАВ ДОСТУПА ===");
            var secret = new Folder("Secret");
            secret.Rights = AccessRights.Read; // только чтение
            try
            {
                secret.Add(new File("hack.txt", 10));
            }
            catch (Exception ex)
            {
                Console.WriteLine($"Ошибка: {ex.Message}");
            }

            Console.WriteLine("\n=== ИТОГОВАЯ СТРУКТУРА ===");
            root.PrintInfo();
        }
    }
}