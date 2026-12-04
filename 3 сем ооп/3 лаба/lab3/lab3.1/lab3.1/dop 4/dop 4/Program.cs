using System;

internal class Program
{
    
    public class A
    {
        public int ValueA { get; protected set; }

        public A(int valueA)
        {
            
            if (valueA < 1 || valueA > 100)
            {
                throw new ArgumentOutOfRangeException(nameof(valueA), "ValueA должно быть в диапазоне от 1 до 100.");
            }

            ValueA = valueA;
        }

        public virtual void DisplayInfo()
        {
            Console.WriteLine($"Класс A: ValueA = {ValueA}");
        }
    }

   
    public class B : A
    {
        public int ValueB { get; protected set; }

       
        public B(int valueA, int valueB) : base(valueA)
        {
            
            if (valueB <= ValueA)
            {
                throw new ArgumentException($"ValueB ({valueB}) должно быть строго больше, чем ValueA ({ValueA}).");
            }

            ValueB = valueB;
        }

        public override void DisplayInfo()
        {
            base.DisplayInfo();
            Console.WriteLine($"Класс B: ValueB = {ValueB}");
        }
    }

 
    public class C : B
    {
        public int ValueC { get; private set; }

       
        public C(int valueA, int valueB, int valueC) : base(valueA, valueB)
        {
            int sum = ValueA + ValueB;
            int diff = Math.Abs(ValueA - ValueB); 

          
            if (valueC >= sum || valueC <= diff)
            {
                throw new ArgumentException($"ValueC ({valueC}) должно быть меньше суммы ({sum}) и больше разности ({diff}) полей A и B.");
            }

            ValueC = valueC;
        }

        public override void DisplayInfo()
        {
            base.DisplayInfo();
            Console.WriteLine($"Класс C: ValueC = {ValueC}");
        }
    }

   
    static void Main(string[] args)
    {
        Console.WriteLine("=== 1. Попытка создать объект с некорректным ValueA ===");
        try
        {
            A objA = new A(150);
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Ошибка: {ex.Message}");
        }

        Console.WriteLine("\n=== 2. Попытка создать объект с некорректным ValueB ===");
        try
        {
            B objB = new B(50, 40);
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Ошибка: {ex.Message}");
        }

        Console.WriteLine("\n=== 3. Попытка создать объект с некорректным ValueC ===");
        try
        {
            
            C objC_Bad = new C(10, 30, 15); 
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Ошибка: {ex.Message}");
        }

        Console.WriteLine("\n=== 4. Создание полностью корректного объекта C ===");
        try
        {
            
            C objC_Good = new C(10, 30, 25);
            objC_Good.DisplayInfo();
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Неожиданная ошибка: {ex.Message}");
        }
    }
}
