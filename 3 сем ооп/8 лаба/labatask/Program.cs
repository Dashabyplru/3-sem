//using System;
//using System.Linq;
//struct MyStructure
//{
//    public int[] Numbers;
//}

//class Program
//{
//    static void Main()
//    {
//        MyStructure firstStruct;
//        firstStruct.Numbers = new int[] { 1, 2, 3, 4, 5, 6 };

//        MyStructure secondStruct;

//        secondStruct.Numbers = firstStruct.Numbers
//            .Where(x => x % 2 == 0)
//            .ToArray();

//        Console.WriteLine("Содержимое второй структуры после переноса:");
//        foreach (int number in secondStruct.Numbers)
//        {
//            Console.WriteLine(number);
//        }
//    }
//}


using System;
using System.Collections.Generic;
class Program
{
    static void Main()
    {
        List<int> sourceList = new List<int> { 10, 20, 30, 40, 50, 60, 70 };

        int newSize = (sourceList.Count + 1) / 2;
        int[] resultArray = new int[newSize];

        for (int i = 0; i < newSize; i++)
        {
            int firstIndex = i;                      
            int lastIndex = sourceList.Count - 1 - i;

            if (firstIndex == lastIndex)
            {
                resultArray[i] = sourceList[firstIndex];
            }
            else
            {
                resultArray[i] = sourceList[firstIndex] + sourceList[lastIndex];
            }
        }
        Console.WriteLine("Результат в новом массиве:");
        Console.WriteLine(string.Join(", ", resultArray));
    }
}
