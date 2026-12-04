using System;

namespace CyclicArrayApp
{
    internal class Program
    {
        private static void Main(string[] args)
        {
            Console.WriteLine("=== Демонстрация работы CyclicArray ===\n");

            // 1. Создаем массив из 5 элементов: [10, 20, 30, 40, 50]
            int[] initialData = { 10, 20, 30, 40, 50 };
            CyclicArray arr = new CyclicArray(initialData);

            Console.Write("Исходный массив: ");
            arr.Print(); // Выведет: 10, 20, 30, 40, 50

            // 2. Проверка работы индексатора с любыми индексами
            Console.WriteLine("\n--- Тест зацикленного индексатора ---");
            Console.WriteLine($"arr[0]   (первый):          {arr[0]}");   // 10
            Console.WriteLine($"arr[4]   (последний):       {arr[4]}");   // 50
            Console.WriteLine($"arr[-1]  (шаг назад):       {arr[-1]}");  // 50 (последний)
            Console.WriteLine($"arr[-2]  (два шага назад):  {arr[-2]}");  // 40
            Console.WriteLine($"arr[5]   (круг вперед):     {arr[5]}");   // 10 (снова первый)
            Console.WriteLine($"arr[12]  (два круга + 2):   {arr[12]}");  // 30

         
            Console.WriteLine("\n--- Тест оператора ++ (сдвиг вправо) ---");
            arr++;
            Console.Write("После arr++: ");
            arr.Print();

            arr++;
            Console.Write("После еще одного arr++: ");
            arr.Print(); 

         
            Console.WriteLine("\n--- Тест оператора -- (сдвиг влево) ---");
            arr--;
            Console.Write("После arr--: ");
            arr.Print();
        }
    }

    // Класс циклического массива
    public class CyclicArray
    {
        private readonly int[] _array;

       
        public CyclicArray(int[] initialArray)
        {
            _array = initialArray ?? throw new ArgumentNullException(nameof(initialArray));
            if (_array.Length == 0)
            {
                throw new ArgumentException("Массив не может быть пустым.", nameof(initialArray));
            }
        }

       
        public int this[int index]
        {
            get
            {
                int actualIndex = GetCyclicIndex(index);
                return _array[actualIndex];
            }
            set
            {
                int actualIndex = GetCyclicIndex(index);
                _array[actualIndex] = value;
            }
        }

       
        private int GetCyclicIndex(int index)
        {
            int length = _array.Length;

           
            int modulo = index % length;
            return modulo < 0 ? modulo + length : modulo;
        }

       
        public static CyclicArray operator ++(CyclicArray current)
        {
            if (current == null) throw new ArgumentNullException(nameof(current));

            int length = current._array.Length;
            int[] shiftedArray = new int[length];

    
            shiftedArray[0] = current._array[length - 1];

       
            Array.Copy(current._array, 0, shiftedArray, 1, length - 1);

            return new CyclicArray(shiftedArray);
        }

  
        public static CyclicArray operator --(CyclicArray current)
        {
            if (current == null) throw new ArgumentNullException(nameof(current));

            int length = current._array.Length;
            int[] shiftedArray = new int[length];

       
            shiftedArray[length - 1] = current._array[0];

       
            Array.Copy(current._array, 1, shiftedArray, 0, length - 1);

            return new CyclicArray(shiftedArray);
        }

 
        public void Print()
        {
            Console.WriteLine($"[{string.Join(", ", _array)}]");
        }
    }
}
