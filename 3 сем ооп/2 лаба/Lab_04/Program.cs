using System;
using System.Collections.Generic;
using System.Text.RegularExpressions;

class Point3D
{
    public double X { get; set; }
    public double Y { get; set; }
    public double Z { get; set; }

    public Point3D(double x, double y, double z)
    {
        X = x; Y = y; Z = z;
    }

    // + : сложение точек
    public static Point3D operator +(Point3D a, Point3D b)
        => new Point3D(a.X + b.X, a.Y + b.Y, a.Z + b.Z);

    // - : вычитание точек
    public static Point3D operator -(Point3D a, Point3D b)
        => new Point3D(a.X - b.X, a.Y - b.Y, a.Z - b.Z);

    // * : умножение на число
    public static Point3D operator *(Point3D p, double value)
        => new Point3D(p.X * value, p.Y * value, p.Z * value);

    // == и != : сравнение
    public static bool operator ==(Point3D a, Point3D b)
    {
        if (ReferenceEquals(a, b)) return true;
        if (a is null || b is null) return false;
        return a.X == b.X && a.Y == b.Y && a.Z == b.Z;
    }

    public static bool operator !=(Point3D a, Point3D b) => !(a == b);

    // true/false : проверка, является ли точка началом координат
    public static bool operator true(Point3D p)
        => p.X == 0 && p.Y == 0 && p.Z == 0;

    public static bool operator false(Point3D p)
        => !(p.X == 0 && p.Y == 0 && p.Z == 0);

    public override bool Equals(object obj) => obj is Point3D p && this == p;

    public override int GetHashCode() => HashCode.Combine(X, Y, Z);

    public override string ToString() => $"({X}, {Y}, {Z})";
}

static class StringExtensions
{
    // Проверка email
    public static bool IsValidEmail(this string str)
    {
        if (string.IsNullOrWhiteSpace(str)) return false;
        // Простая регулярка для email
        return Regex.IsMatch(str, @"^[^@\s]+@[^@\s]+\.[^@\s]+$");
    }

    // Извлечение чисел из строки
    public static List<double> ExtractNumbers(this string str)
    {
        List<double> numbers = new List<double>();
        if (string.IsNullOrEmpty(str)) return numbers;

        MatchCollection matches = Regex.Matches(str, @"-?\d+(\.\d+)?");
        foreach (Match m in matches)
        {
            if (double.TryParse(m.Value, out double num))
                numbers.Add(num);
        }
        return numbers;
    }
}

class Program
{
    static void Main()
    {
        // Тестирование Point3D
        Point3D p1 = new Point3D(1, 2, 3);
        Point3D p2 = new Point3D(4, 5, 6);

        Console.WriteLine($"p1 = {p1}");
        Console.WriteLine($"p2 = {p2}");
        Console.WriteLine($"p1 + p2 = {p1 + p2}");
        Console.WriteLine($"p2 - p1 = {p2 - p1}");
        Console.WriteLine($"p1 * 2 = {p1 * 2}");
        Console.WriteLine($"p1 == p2: {p1 == p2}");
        Console.WriteLine($"p1 != p2: {p1 != p2}");

        Point3D origin = new Point3D(0, 0, 0);
        Console.WriteLine($"origin является началом координат: {(origin ? "да" : "нет")}");

        Console.WriteLine();

        // Тестирование методов расширения
        string email1 = "user@example.com";
        string email2 = "invalid-email";
        Console.WriteLine($"{email1} — валидный email? {email1.IsValidEmail()}");
        Console.WriteLine($"{email2} — валидный email? {email2.IsValidEmail()}");

        string text = "Цена 100.5 рублей, скидка -20, итого 80.5";
        var nums = text.ExtractNumbers();
        Console.WriteLine($"Числа из строки: {string.Join(", ", nums)}");
    }
}