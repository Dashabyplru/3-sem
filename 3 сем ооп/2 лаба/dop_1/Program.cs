using System;

class SmartArray
{
    private int[] data;

    public SmartArray(int size)
    {
        data = new int[size];
    }

    // Индексатор с 1-based индексацией
    public int this[int index]
    {
        get
        {
            if (index < 1 || index > data.Length)
                throw new IndexOutOfRangeException("Индекс вне диапазона (1.." + data.Length + ")");
            return data[index - 1];
        }
        set
        {
            if (index < 1 || index > data.Length)
                throw new IndexOutOfRangeException("Индекс вне диапазона (1.." + data.Length + ")");
            data[index - 1] = value;
        }
    }

    public int Length => data.Length;

    // Перегрузка + : увеличение каждого элемента на число
    public static SmartArray operator +(SmartArray arr, int value)
    {
        SmartArray result = new SmartArray(arr.Length);
        for (int i = 0; i < arr.Length; i++)
            result.data[i] = arr.data[i] + value;
        return result;
    }

    // Перегрузка - : уменьшение каждого элемента на число
    public static SmartArray operator -(SmartArray arr, int value)
    {
        SmartArray result = new SmartArray(arr.Length);
        for (int i = 0; i < arr.Length; i++)
            result.data[i] = arr.data[i] - value;
        return result;
    }

    public override string ToString()
    {
        return "[" + string.Join(", ", data) + "]";
    }
}

static class SmartArrayExtensions
{
    private static Random rnd = new Random();

    // Метод расширения Shuffle
    public static void Shuffle(this SmartArray arr)
    {
        int n = arr.Length;
        for (int i = 0; i < n; i++)
        {
            int j = rnd.Next(n);
            int temp = arr[i + 1];
            arr[i + 1] = arr[j + 1];
            arr[j + 1] = temp;
        }
    }
}

class Program
{
    static void Main()
    {
        SmartArray arr = new SmartArray(5);
        arr[1] = 10; arr[2] = 20; arr[3] = 30; arr[4] = 40; arr[5] = 50;

        Console.WriteLine("Исходный: " + arr);
        Console.WriteLine("arr + 3: " + (arr + 3));
        Console.WriteLine("arr - 2: " + (arr - 2));

        arr.Shuffle();
        Console.WriteLine("После Shuffle: " + arr);
    }
}
