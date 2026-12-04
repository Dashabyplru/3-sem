using real = System.Double; //псевдоним типа

class Program
{
    static void Main()
    {
        real Markhel = 3.14;
        real another = 2.5;

        Console.WriteLine(Markhel + another);
    }
}*

/*public struct Real
{
    public double Value;

    public Real(double value) => Value = value;

    public static implicit operator Real(double v) => new Real(v);
    public static implicit operator double(Real r) => r.Value;

    public override string ToString() => Value.ToString();
}*/

/*public class Real
{
    public double Value;
    public Real(double value) => Value = value;

    public static implicit operator Real(double v) => new(v);
    public static implicit operator double(Real r) => r.Value;

    public override string ToString() => Value.ToString();
}

class Program
{
    static void Main()
    {
        Real Markhel = 3.14;
        Console.WriteLine(Markhel); // 3.14
    }
}*/