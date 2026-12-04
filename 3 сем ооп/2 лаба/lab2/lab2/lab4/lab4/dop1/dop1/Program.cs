using System;

namespace SmartArrayApp
{
    internal class Program
    {
        private static void Main(string[] args)
        {
            Console.WriteLine("=== Демонстрация работы SmartArray ===\n");

            // 1. Создание массива и заполнение (индексация начинается с 1)
            SmartArray arr = new SmartArray(5);
            arr[1] = 10;
            arr[2] = 20;
            arr[3] = 30;
            arr[4] = 40;
            arr[5] = 50;

            Console.Write("Исходный массив (индексы 1..5): ");
            arr.Print(); // Выведет: 10, 20, 30, 40, 50

            // Попытка обратиться к индексу 0 вызовет исключение
            try
            {
                Console.WriteLine(arr[0]);
            }
            catch (IndexOutOfRangeException ex)
            {
                Console.WriteLine($"\n[Ожидаемая ошибка]: {ex.Message}");
            }

            // 2. Проверка работы оператора + (возвращает новый массив)
            SmartArray arrPlus = arr + 3;
            Console.Write("\nРезультат arr + 3: ");
            arrPlus.Print(); // Выведет: 13, 23, 33, 43, 53

            // 3. Проверка работы оператора - (возвращает новый массив)
            SmartArray arrMinus = arr - 2;
            Console.Write("Результат arr - 2: ");
            arrMinus.Print(); // Выведет: 8, 18, 28, 38, 48

            // 4. Проверка метода расширения Shuffle() 
            // Используется алгоритм Фишера-Йетса, гарантирующий случайность при каждом вызове
            Console.WriteLine("\n=== Несколько последовательных перемешиваний оригинального массива ===");
            for (int i = 1; i <= 3; i++)
            {
                arr.Shuffle();
                Console.Write($"Перемешивание #{i}: ");
                arr.Print();
            }
        }
    }

  
    public class SmartArray
    {
        private readonly int[] _array;

        // Свойство для получения длины массива
        public int Length => _array.Length;

      
        public SmartArray(int size)
        {
            if (size < 0)
                throw new ArgumentException("Размер массива не может быть отрицательным.");

            _array = new int[size];
        }

      
        public SmartArray(int[] initialArray)
        {
            _array = initialArray ?? throw new ArgumentNullException(nameof(initialArray));
        }

       
        public int this[int index]
        {
            get
            {
                ValidateIndex(index);
                return _array[index - 1]; // Сдвиг индекса для работы с внутренним массивом
            }
            set
            {
                ValidateIndex(index);
                _array[index - 1] = value;
            }
        }

        // Вспомогательный метод для проверки границ массива
        private void ValidateIndex(int index)
        {
            if (index < 1 || index > _array.Length)
            {
                throw new IndexOutOfRangeException($"Индекс {index} вне диапазона. Допустимые индексы: от 1 до {_array.Length}.");
            }
        }

        
        public static SmartArray operator +(SmartArray arr, int value)
        {
            if (arr == null) throw new ArgumentNullException(nameof(arr));

            int[] result = new int[arr.Length];
            for (int i = 0; i < arr.Length; i++)
            {
                result[i] = arr._array[i] + value;
            }
            return new SmartArray(result);
        }

        
        public static SmartArray operator -(SmartArray arr, int value)
        {
            if (arr == null) throw new ArgumentNullException(nameof(arr));

            int[] result = new int[arr.Length];
            for (int i = 0; i < arr.Length; i++)
            {
                result[i] = arr._array[i] - value;
            }
            return new SmartArray(result);
        }

      
        public void Print()
        {
            Console.WriteLine(string.Join(", ", _array));
        }

    
        internal int[] GetInternalArray() => _array;
    }

    
    public static class SmartArrayExtensions
    {
     
        private static readonly Random _random = new Random();

       
        public static void Shuffle(this SmartArray smartArray)
        {
            if (smartArray == null) throw new ArgumentNullException(nameof(smartArray));

            int[] array = smartArray.GetInternalArray();
            int n = array.Length;

            for (int i = n - 1; i > 0; i--)
            {
              
                int j = _random.Next(i + 1);

               
                (array[i], array[j]) = (array[j], array[i]);
            }
        }
    }
}
