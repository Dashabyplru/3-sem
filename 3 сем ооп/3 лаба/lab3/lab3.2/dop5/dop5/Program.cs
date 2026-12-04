using System;
using System.Collections.Generic;
using System.Linq;

namespace LibrarySystem
{
    // ==================== СТАТУС ====================
    public enum ItemStatus
    {
        Available,   // в наличии
        Loaned       // выдана
    }

    // ==================== ЗАПИСЬ ИСТОРИИ ВЫДАЧИ ====================
    public class LoanRecord
    {
        public string ReaderName { get; }
        public DateTime LoanDate { get; }
        public DateTime DueDate { get; }
        public DateTime? ReturnDate { get; private set; }

        public LoanRecord(string readerName, DateTime loanDate, DateTime dueDate)
        {
            ReaderName = readerName;
            LoanDate = loanDate;
            DueDate = dueDate;
        }

        public void MarkReturned(DateTime returnDate) => ReturnDate = returnDate;

        public bool IsReturned => ReturnDate.HasValue;

        public bool IsOverdue(DateTime now) =>
            !IsReturned && now > DueDate;

        public override string ToString()
        {
            string ret = ReturnDate.HasValue
                ? ReturnDate.Value.ToString("yyyy-MM-dd")
                : "не возвращено";
            return $"[{LoanDate:yyyy-MM-dd}] {ReaderName} -> срок {DueDate:yyyy-MM-dd}, " +
                   $"возврат: {ret}";
        }
    }

    // ==================== БАЗОВЫЙ КЛАСС ====================
    public abstract class LibraryItem
    {
        private string _inventoryNumber;
        private string _title;
        private int _year;
        private ItemStatus _status;
        private DateTime? _dueDate;
        private string _currentReader;

        private readonly List<LoanRecord> _history = new List<LoanRecord>();

        public string InventoryNumber
        {
            get => _inventoryNumber;
            protected set
            {
                if (string.IsNullOrWhiteSpace(value))
                    throw new ArgumentException("Инвентарный номер не может быть пустым.");
                _inventoryNumber = value;
            }
        }

        public string Title
        {
            get => _title;
            protected set
            {
                if (string.IsNullOrWhiteSpace(value))
                    throw new ArgumentException("Название не может быть пустым.");
                _title = value;
            }
        }

        public int Year
        {
            get => _year;
            protected set
            {
                if (value < 0 || value > DateTime.Now.Year + 1)
                    throw new ArgumentException("Некорректный год издания.");
                _year = value;
            }
        }

        // Инкапсулированный статус — снаружи только get
        public ItemStatus Status => _status;
        public DateTime? DueDate => _dueDate;
        public string CurrentReader => _currentReader;
        public bool IsAvailable => _status == ItemStatus.Available;

        public IReadOnlyList<LoanRecord> History => _history;

        protected LibraryItem(string inventoryNumber, string title, int year)
        {
            InventoryNumber = inventoryNumber;
            Title = title;
            Year = year;
            _status = ItemStatus.Available;
            _dueDate = null;
            _currentReader = null;
        }

        // Абстрактный метод — срок выдачи в днях, зависит от типа
        public abstract int GetLoanPeriod();

        // Абстрактный метод — размер штрафа за 1 день просрочки
        public abstract decimal GetDailyFine();

        // Абстрактное описание — используется в поиске и выводе
        public abstract string GetDescription();

        // ==================== ВЫДАЧА ====================
        public LoanRecord Loan(string readerName, DateTime loanDate)
        {
            if (string.IsNullOrWhiteSpace(readerName))
                throw new ArgumentException("Имя читателя обязательно.");

            // Инкапсуляция: нельзя выдать уже выданный предмет
            if (_status == ItemStatus.Loaned)
                throw new InvalidOperationException(
                    $"'{Title}' уже выдана читателю '{_currentReader}' " +
                    $"до {_dueDate:yyyy-MM-dd}.");

            _status = ItemStatus.Loaned;
            _currentReader = readerName;
            _dueDate = loanDate.AddDays(GetLoanPeriod());

            var record = new LoanRecord(readerName, loanDate, _dueDate.Value);
            _history.Add(record);

            Console.WriteLine($"Выдано: '{Title}' читателю {readerName}, " +
                              $"срок возврата: {_dueDate:yyyy-MM-dd} ({GetLoanPeriod()} дн.)");
            return record;
        }

        // ==================== ВОЗВРАТ ====================
        public decimal Return(DateTime returnDate)
        {
            if (_status != ItemStatus.Loaned)
                throw new InvalidOperationException($"'{Title}' не была выдана.");

            var lastLoan = _history.LastOrDefault(r => !r.IsReturned);
            if (lastLoan == null)
                throw new InvalidOperationException("Не найдена активная запись выдачи.");

            lastLoan.MarkReturned(returnDate);

            // Расчёт штрафа за просрочку
            decimal fine = 0;
            if (returnDate > lastLoan.DueDate)
            {
                int overdueDays = (returnDate - lastLoan.DueDate).Days;
                fine = overdueDays * GetDailyFine();
                Console.WriteLine($"'{Title}' возвращена с просрочкой на {overdueDays} дн. " +
                                  $"Штраф: {fine:F2} руб. ({GetDailyFine():F2}/день)");
            }
            else
            {
                Console.WriteLine($"'{Title}' возвращена вовремя.");
            }

            _status = ItemStatus.Available;
            _currentReader = null;
            _dueDate = null;
            return fine;
        }

        // ==================== ИСТОРИЯ ====================
        public void PrintHistory()
        {
            Console.WriteLine($"--- История выдачи: {Title} ---");
            if (_history.Count == 0)
            {
                Console.WriteLine("  История пуста.");
                return;
            }
            foreach (var r in _history)
                Console.WriteLine($"  {r}");
        }

        public override string ToString() =>
            $"[{InventoryNumber}] {Title} ({Year}) — " +
            $"{(_status == ItemStatus.Available ? "в наличии" : $"выдана до {_dueDate:yyyy-MM-dd}")}";
    }

    // ==================== КНИГА ====================
    public class Book : LibraryItem
    {
        public string Author { get; }
        public int Pages { get; }

        public Book(string inv, string title, int year, string author, int pages)
            : base(inv, title, year)
        {
            Author = author;
            if (pages <= 0) throw new ArgumentException("Страниц должно быть > 0.");
            Pages = pages;
        }

        public override int GetLoanPeriod() => 30;           // книги — 30 дней
        public override decimal GetDailyFine() => 5m;         // 5 руб./день
        public override string GetDescription() =>
            $"Книга: {Title} — {Author}, {Year}, {Pages} стр.";
    }

    // ==================== ЖУРНАЛ ====================
    public class Magazine : LibraryItem
    {
        public int IssueNumber { get; }
        public string Topic { get; }

        public Magazine(string inv, string title, int year, int issue, string topic)
            : base(inv, title, year)
        {
            IssueNumber = issue;
            Topic = topic;
        }

        public override int GetLoanPeriod() => 7;            // журналы — 7 дней
        public override decimal GetDailyFine() => 10m;        // 10 руб./день
        public override string GetDescription() =>
            $"Журнал: {Title} №{IssueNumber}, тема: {Topic}, {Year}";
    }

    // ==================== DVD ====================
    public class DVD : LibraryItem
    {
        public string Director { get; }
        public int DurationMinutes { get; }

        public DVD(string inv, string title, int year, string director, int minutes)
            : base(inv, title, year)
        {
            Director = director;
            if (minutes <= 0) throw new ArgumentException("Длительность должна быть > 0.");
            DurationMinutes = minutes;
        }

        public override int GetLoanPeriod() => 3;            // DVD — 3 дня
        public override decimal GetDailyFine() => 20m;        // 20 руб./день
        public override string GetDescription() =>
            $"DVD: {Title} — реж. {Director}, {DurationMinutes} мин., {Year}";
    }

    // ==================== БИБЛИОТЕКА ====================
    public class Library
    {
        private readonly List<LibraryItem> _items = new List<LibraryItem>();
        private readonly Dictionary<string, LibraryItem> _byInventory
            = new Dictionary<string, LibraryItem>();

        public IReadOnlyList<LibraryItem> Items => _items;

        public void Add(LibraryItem item)
        {
            if (item == null) throw new ArgumentNullException(nameof(item));
            if (_byInventory.ContainsKey(item.InventoryNumber))
                throw new InvalidOperationException(
                    $"Инвентарный номер {item.InventoryNumber} уже занят.");
            _items.Add(item);
            _byInventory[item.InventoryNumber] = item;
            Console.WriteLine($"Добавлено в фонд: {item}");
        }

        public LibraryItem GetByInventory(string inv)
        {
            return _byInventory.TryGetValue(inv, out var item) ? item : null;
        }

        // ==================== ПОИСК ====================
        // По названию (частичное совпадение, без учёта регистра)
        public List<LibraryItem> FindByTitle(string part)
        {
            if (string.IsNullOrWhiteSpace(part)) return new List<LibraryItem>();
            return _items.Where(i =>
                i.Title.IndexOf(part, StringComparison.OrdinalIgnoreCase) >= 0).ToList();
        }

        // По автору — работает для Book; для остальных можно искать в описании
        public List<LibraryItem> FindByAuthor(string author)
        {
            if (string.IsNullOrWhiteSpace(author)) return new List<LibraryItem>();
            return _items.Where(i =>
            {
                if (i is Book b)
                    return b.Author.IndexOf(author, StringComparison.OrdinalIgnoreCase) >= 0;
                return false;
            }).ToList();
        }

        // По году издания
        public List<LibraryItem> FindByYear(int year)
        {
            return _items.Where(i => i.Year == year).ToList();
        }

        // Универсальный поиск по произвольному условию
        public List<LibraryItem> Find(Func<LibraryItem, bool> predicate)
        {
            if (predicate == null) throw new ArgumentNullException(nameof(predicate));
            return _items.Where(predicate).ToList();
        }

        // ==================== ОПЕРАЦИИ ====================
        public void LoanItem(string inv, string reader, DateTime loanDate)
        {
            var item = GetByInventory(inv);
            if (item == null) throw new InvalidOperationException($"Предмет {inv} не найден.");
            item.Loan(reader, loanDate);
        }

        public decimal ReturnItem(string inv, DateTime returnDate)
        {
            var item = GetByInventory(inv);
            if (item == null) throw new InvalidOperationException($"Предмет {inv} не найден.");
            return item.Return(returnDate);
        }

        public void PrintCatalog()
        {
            Console.WriteLine("=== КАТАЛОГ ===");
            foreach (var item in _items)
                Console.WriteLine("  " + item);
        }
    }

    // ==================== MAIN ====================
    class Program
    {
        static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            var lib = new Library();

            var book1 = new Book("B-001", "Война и мир", 1869, "Лев Толстой", 1225);
            var book2 = new Book("B-002", "Преступление и наказание", 1866,
                                 "Фёдор Достоевский", 671);
            var mag1 = new Magazine("M-001", "Наука и жизнь", 2023, 5, "Наука");
            var dvd1 = new DVD("D-001", "Матрица", 1999, "Вачовски", 136);
            var dvd2 = new DVD("D-002", "Начало", 2010, "Кристофер Нолан", 148);

            lib.Add(book1);
            lib.Add(book2);
            lib.Add(mag1);
            lib.Add(dvd1);
            lib.Add(dvd2);

            Console.WriteLine();
            lib.PrintCatalog();

            Console.WriteLine("\n=== ПОИСК ===");

            Console.WriteLine("По названию \"война\":");
            foreach (var i in lib.FindByTitle("война"))
                Console.WriteLine("  " + i.GetDescription());

            Console.WriteLine("По автору \"Толстой\":");
            foreach (var i in lib.FindByAuthor("Толстой"))
                Console.WriteLine("  " + i.GetDescription());

            Console.WriteLine("По году 1999:");
            foreach (var i in lib.FindByYear(1999))
                Console.WriteLine("  " + i.GetDescription());

            Console.WriteLine("\n=== ВЫДАЧА ===");
            var now = DateTime.Now;
            lib.LoanItem("B-001", "Иванов", now);
            lib.LoanItem("D-001", "Петров", now);

            Console.WriteLine("\n=== ПОПЫТКА ВЫДАТЬ УЖЕ ВЫДАННУЮ КНИГУ ===");
            try
            {
                lib.LoanItem("B-001", "Сидоров", now);
            }
            catch (Exception ex)
            {
                Console.WriteLine($"Ошибка: {ex.Message}");
            }

            Console.WriteLine("\n=== ВОЗВРАТ ВОВРЕМЯ ===");
            // Книга выдана на 30 дней — вернём через 20
            decimal fine1 = lib.ReturnItem("B-001", now.AddDays(20));
            Console.WriteLine($"Итоговый штраф: {fine1:F2} руб.");

            Console.WriteLine("\n=== ВОЗВРАТ С ПРОСРОЧКОЙ ===");
            // DVD выдан на 3 дня — вернём через 10 (просрочка 7 дней)
            decimal fine2 = lib.ReturnItem("D-001", now.AddDays(10));
            Console.WriteLine($"Итоговый штраф: {fine2:F2} руб. " +
                              $"(DVD: 20 руб./день * 7)");

            Console.WriteLine("\n=== ИСТОРИЯ ВЫДАЧИ ===");
            book1.PrintHistory();
            Console.WriteLine();
            dvd1.PrintHistory();
            Console.WriteLine();

            Console.WriteLine("=== ЕЩЁ РАЗ ВЫДАТЬ ТУ ЖЕ КНИГУ ===");
            lib.LoanItem("B-001", "Сидоров", now.AddDays(21));

            Console.WriteLine("\n=== ИСТОРИЯ ПОСЛЕ ПОВТОРНОЙ ВЫДАЧИ ===");
            book1.PrintHistory();
        }
    }
}