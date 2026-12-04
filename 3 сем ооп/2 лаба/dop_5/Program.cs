using System;

class FloatingPoint
{
    public double Value { get; set; }
    private const double Epsilon = 1e-9;

    public FloatingPoint(double value) { Value = value; }

    public static bool operator ==(FloatingPoint a, FloatingPoint b)
    {
        if (ReferenceEquals(a, b)) return true;
        if (a is null || b is null) return false;
        return Math.Abs(a.Value - b.Value) < Epsilon;
    }

    public static bool operator !=(FloatingPoint a, FloatingPoint b) => !(a == b);

    public override bool Equals(object obj) => obj is FloatingPoint fp && this == fp;
    public override int GetHashCode() => Value.GetHashCode();
    public override string ToString() => Value.ToString();
}

class Program
{
    static void Main()
    {
        FloatingPoint a = new FloatingPoint(0.1 + 0.2);
        FloatingPoint b = new FloatingPoint(0.3);

        Console.WriteLine($"a = {a}, b = {b}");
        Console.WriteLine($"a == b: {a == b}"); // True благодаря точности
        Console.WriteLine($"a != b: {a != b}"); // False
    }
}