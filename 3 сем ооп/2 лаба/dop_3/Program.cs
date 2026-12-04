using System;
using System.Collections.Generic;

class AlternatingArray
{
    private int[] data;

    public AlternatingArray(params int[] values)
    {
        data = values;
    }

    public int Length => data.Length;

    // + : чередование элементов
    public static AlternatingArray operator +(AlternatingArray a, AlternatingArray b)
    {
        List<int> result = new List<int>();
        int maxLen = Math.Max(a.Length, b.Length);
        for (int i = 0; i < maxLen; i++)
        {
            if (i < a.Length) result.Add(a.data[i]);
            if (i < b.Length) result.Add(b.data[i]);
        }
        return new AlternatingArray(result.ToArray());
    }

    // * : размножение
    public static AlternatingArray operator *(AlternatingArray a, int times)
    {
        if (times < 0) throw new ArgumentException("Множитель не может быть отрицательным");
        List<int> result = new List<int>();
        for (int t = 0; t < times; t++)
            result.AddRange(a.data);
        return new AlternatingArray(result.ToArray());
    }

    public override string ToString()
    {
        return "[" + string.Join(", ", data) + "]";
    }
}

class Program
{
    static void Main()
    {
        AlternatingArray a = new AlternatingArray(1, 2, 3);
        AlternatingArray b = new AlternatingArray(4, 5, 6, 7, 8);

        Console.WriteLine("a + b = " + (a + b)); // [1, 4, 2, 5, 3, 6, 7, 8]
        Console.WriteLine("a * 3 = " + (a * 3)); // [1, 2, 3, 1, 2, 3, 1, 2, 3]
    }
}