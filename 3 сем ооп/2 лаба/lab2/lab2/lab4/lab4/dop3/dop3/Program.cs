using System;

namespace AlternatingArrayApp
{
    internal class Program
    {
        private static void Main(string[] args)
        {
            Console.WriteLine("=== Демонстрация работы AlternatingArray ===\n");

            // 1. Создаем два массива разной длины
            AlternatingArray arr1 = new AlternatingArray(new int[] { 1, 2, 3 });
            AlternatingArray arr2 = new AlternatingArray(new int[] { 4, 5, 6, 7, 8 });

            Console.Write("Массив 1: ");
            arr1.Print(); // [1, 2, 3]
            Console.Write("Массив 2: ");
            arr2.Print(); // [4, 5, 6, 7, 8]

            // 2. Тест оператора + (чередование элементов)
            AlternatingArray resultPlus = arr1 + arr2;
            Console.Write("\nРезультат arr1 + arr2 (чередование): ");
            resultPlus.Print(); // Ожидается: [1, 4, 2, 5, 3, 6, 7, 8]

            // 3. Тест оператора * (размножение массива)
            AlternatingArray resultMultiply = arr1 * 3;
            Console.Write("\nРезультат arr1 * 3 (размножение): ");
            resultMultiply.Print(); // Ожидается: [1, 2, 3, 1, 2, 3, 1, 2, 3]

            // Проверка защиты от отрицательного множителя
            try
            {
                var broken = arr1 * -1;
            }
            catch (ArgumentException ex)
            {
                Console.WriteLine($"\n[Ожидаемая ошибка]: {ex.Message}");
            }
        }
    }

    // Класс переменного/чередующегося массива
    public class AlternatingArray
    {
        private readonly int[] _array;

        // Свойство для получения длины
        public int Length => _array.Length;

        // Конструктор
        public AlternatingArray(int[] initialArray)
        {
            _array = initialArray ?? throw new ArgumentNullException(nameof(initialArray));
        }

        // Перегрузка оператора + для чередования элементов двух массивов
        public static AlternatingArray operator +(AlternatingArray left, AlternatingArray right)
        {
            if (left == null) throw new ArgumentNullException(nameof(left));
            if (right == null) throw new ArgumentNullException(nameof(right));

            int leftLength = left.Length;
            int rightLength = right.Length;

            // Размер результирующего массива равен сумме длин обоих массивов
            int[] result = new int[leftLength + rightLength];

            int i = 0, j = 0, k = 0;

            // Чередуем элементы, пока оба массива не закончатся
            while (i < leftLength && j < rightLength)
            {
                result[k++] = left._array[i++];
                result[k++] = right._array[j++];
            }

            // Дописываем оставшиеся элементы из левого массива (если он длиннее)
            while (i < leftLength)
            {
                result[k++] = left._array[i++];
            }

            // Дописываем оставшиеся элементы из правого массива (если он длиннее)
            while (j < rightLength)
            {
                result[k++] = right._array[j++];
            }

            return new AlternatingArray(result);
        }

        // Перегрузка оператора * для "размножения" массива n раз
        public static AlternatingArray operator *(AlternatingArray arr, int times)
        {
            if (arr == null) throw new ArgumentNullException(nameof(arr));
            if (times < 0) throw new ArgumentException("Множитель не может быть отрицательным.", nameof(times));

            // Если множитель 0, возвращаем пустой массив
            if (times == 0) return new AlternatingArray(Array.Empty<int>());

            int originalLength = arr.Length;
            int[] result = new int[originalLength * times];

            // Заполняем результирующий массив копиями оригинального
            for (int i = 0; i < times; i++)
            {
                // Начиная с позиции (i * originalLength) копируем весь исходный массив
                Array.Copy(arr._array, 0, result, i * originalLength, originalLength);
            }

            return new AlternatingArray(result);
        }

        // Метод для красивого вывода в консоль
        public void Print()
        {
            Console.WriteLine($"[{string.Join(", ", _array)}]");
        }
    }
}
