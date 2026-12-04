using System;

internal class Program
{
    public class Shape
    {
        protected string Color;
        protected double Area;
        protected double Perimeter;

        public Shape(string color = "Белый", double area = 0, double perimeter = 0)
        {
            Color = color;
            Area = area;
            Perimeter = perimeter;
        }

        public virtual double GetArea() => Area;
        public virtual double GetPerimeter() => Perimeter;

        public virtual bool CanContain(Shape other)
        {
            return this.Perimeter >= other.GetPerimeter();
        }
    }

    public class Circle : Shape
    {
        private double Radius;


        public Circle(string Color, double Area, double Perimeter) : base(Color, Area, Perimeter)
        {
            Radius = Math.Sqrt(Area / Math.PI);
        }

        public override bool CanContain(Shape other)
        {
            if (other is Circle)
            {
                return Radius > Math.Sqrt(other.GetArea() / Math.PI);
            }
            return false;
        }
    }

    public class Rectangle : Shape
    {
        public double Width { get; set; }
        public double Height { get; set; }

   
        public Rectangle(string Color, double Area, double Perimeter, double height = 0, double width = 0)
            : base(Color, Area, Perimeter)
        {
            this.Height = height;
            this.Width = width;
        }

        public override bool CanContain(Shape other)
        {
            // ИСПРАВЛЕНО: используем паттерн-матчинг 'is Rectangle otherRect'
            if (other is Rectangle otherRect)
            {
                // Вариант 1: Прямоугольники сонаправлены
                bool fitsNormal = this.Width > otherRect.Width && this.Height > otherRect.Height;

                // Вариант 2: Второй прямоугольник перевернут на 90 градусов
                bool fitsRotated = this.Width > otherRect.Height && this.Height > otherRect.Width;

                return fitsNormal || fitsRotated;
            }

            return false;
        }
    }

    static void Main(string[] args)
    {
        // Создаем прямоугольник 10х5 (Площадь 50, Периметр 30)
        Rectangle mainBox = new Rectangle("Красный", 50, 30, 5, 10);

        // Создаем прямоугольник 4х8 (Площадь 32, Периметр 24) — должен влезть боком!
        Rectangle smallBox = new Rectangle("Синий", 32, 24, 8, 4);

        Console.WriteLine($"Ширина главного: {mainBox.Width}, Высота: {mainBox.Height}");
        Console.WriteLine($"Ширина коробки: {smallBox.Width}, Высота: {smallBox.Height}");

        if (mainBox.CanContain(smallBox))
        {
            Console.WriteLine("Успех: Прямоугольник поместился!");
        }
        else
        {
            Console.WriteLine("Увы: Прямоугольник не влезает по габаритам.");
        }
    }
}
