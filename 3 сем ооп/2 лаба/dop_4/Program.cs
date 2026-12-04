using System;

class SmartArray
{
    private int[] data;
    public SmartArray(int size) { data = new int[size]; }
    public int Length => data.Length;

    public int this[int index]
    {
        get => data[index - 1];
        set => data[index - 1] = value;
    }

    public static SmartArray operator +(SmartArray arr, int value)
    {
        var res = new SmartArray(arr.Length);
        for (int i = 0; i < arr.Length; i++) res.data[i] = arr.data[i] + value;
        return res;
    }

    public static SmartArray operator -(SmartArray arr, int value)
    {
        var res = new SmartArray(arr.Length);
        for (int i = 0; i < arr.Length; i++) res.data[i] = arr.data[i] - value;
        return res;
    }

    public override string ToString() => "[" + string.Join(", ", data) + "]";
}

static class SmartArrayExtensions
{
    private static Random rnd = new Random();
    public static void Shuffle(this SmartArray arr)
    {
        int n = arr.Length;
        for (int i = 0; i < n; i++)
        {
            int j = rnd.Next(n);
            (arr[i + 1], arr[j + 1]) = (arr[j + 1], arr[i + 1]);
        }
    }
}