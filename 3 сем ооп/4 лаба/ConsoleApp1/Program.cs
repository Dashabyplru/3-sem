using System;
public interface i1
{
    void methodI1();
}
public interface i2
{
    void methodI2();
}

public class MyClass : i1, i2
{
    public virtual void methodI1()
    {
        Console.WriteLine("вызван метод из i1 внутри MyClass");
    }
    public virtual void methodI2()
    {
        Console.WriteLine("вызван метод из i2 внутри MyClass");
    }
}

public class NaslednikClass : MyClass
{
    public override void methodI1()
    {
        Console.WriteLine("вызван метод из i1 внутри NaslednikClass");
    }
    public override void methodI2()
    {
        Console.WriteLine("вызван метод из i2 внутри NaslednikClass");
    }
}

class Program
{
    static void Main()
    {
        Console.WriteLine("--- Работа с MyClass ---");
        MyClass baseObj = new MyClass();
        baseObj.methodI1();
        baseObj.methodI2();

        Console.WriteLine("\n--- Работа с NaslednikClass ---");
        NaslednikClass derivedObj = new NaslednikClass();
        derivedObj.methodI1();
        derivedObj.methodI2();

        Console.WriteLine("\n--- Вызов через интерфейсные ссылки ---");
        i1 interface1 = derivedObj;
        interface1.methodI1();
    }
}