using System;

class CyclicArray
{
    private int[] data;

    public CyclicArray(params int[] values)
    {
        data = values;
    }

    public int Length => data.Length;

    // Индексатор с зацикливанием
    public int this[int index]
    {
        get
        {
            int n = data.Length;
            int realIndex = ((index % n) + n) % n;
            return data[realIndex];
        }
        set
        {
            int n = data.Length;
            int realIndex = ((index % n) + n) % n;
            data[realIndex] = value;
        }
    }

    // ++ : сдвиг вправо (последний становится первым)
    public static CyclicArray operator ++(CyclicArray arr)
    {
        int n = arr.Length;
        int[] newData = new int[n];
        for (int i = 0; i < n; i++)
            newData[(i + 1) % n] = arr.data[i];
        return new CyclicArray(newData);
    }

    // -- : сдвиг влево (первый становится последним)
    public static CyclicArray operator --(CyclicArray arr)
    {
        int n = arr.Length;
        int[] newData = new int[n];
        for (int i = 0; i < n; i++)
            newData[(i - 1 + n) % n] = arr.data[i];
        return new CyclicArray(newData);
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
        CyclicArray arr = new CyclicArray(1, 2, 3, 4, 5);
        Console.WriteLine("Исходный: " + arr);

        arr = arr++;
        Console.WriteLine("После ++: " + arr); // [5, 1, 2, 3, 4]

        arr = arr--;
        Console.WriteLine("После --: " + arr); // [1, 2, 3, 4, 5]

        Console.WriteLine("arr[-1] = " + arr[-1]); // 5
        Console.WriteLine("arr[7]  = " + arr[7]);  // 3
    }
}