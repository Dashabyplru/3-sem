using System;

internal class Program
{
    public abstract class Dish
    {
        protected string _name;
        protected double _caloric;
        protected string _time;

        public Dish(string name, double caloric, string time)
        {
            this.Name = name;
            this.Caloric = caloric;
            this.Time = time;
        }

        public string Name
        {
            get { return _name; }
            set
            {
                if (string.IsNullOrWhiteSpace(value))
                {
                    throw new ArgumentException("Имя блюда не может быть пустым.");
                }
                _name = value;
            }
        }

        public double Caloric
        {
            get { return _caloric; }
            set
            {
                if (value < 0)
                {
                    throw new ArgumentException("Калорийность не может быть отрицательной.");
                }
                _caloric = value;
            }
        }

        public string Time
        {
            get { return _time; }
            set
            {
                if (string.IsNullOrWhiteSpace(value))
                {
                    throw new ArgumentException("Время приготовления должно быть указано.");
                }
                _time = value;
            }
        }

        public abstract void Cook();
    }

    public class Soup : Dish
    {
        private double _water;
        private double _potatoes;
        private double _meat; 

        public Soup(double water, string name, double caloric, string time, double potatoes, double meat)
            : base(name, caloric, time)
        {
            this.Water = water;
            this.Potatoes = potatoes;
            this.Meat = meat;
        }

        
        public double Water
        {
            get { return _water; }
            set
            {
                if (value <= 0) throw new ArgumentException("Объем воды в супе должен быть больше нуля.");
                _water = value;
            }
        }

        public double Potatoes
        {
            get { return _potatoes; }
            set
            {
                if (value < 0) throw new ArgumentException("Количество картофеля не может быть отрицательным.");
                _potatoes = value;
            }
        }

        public double Meat
        {
            get { return _meat; }
            set
            {
                if (value < 0) throw new ArgumentException("Количество мяса не может быть отрицательным.");
                _meat = value;
            }
        }

       
        public void BoilBroth()
        {
            Console.WriteLine($"[Процесс]: Варим мясной бульон для блюда «{Name}»...");
        }

        public override void Cook()
        {
            BoilBroth();
            Console.WriteLine($"Готовим: {Name}\nРецепт:");
            Console.WriteLine($"Вода (л.): {Water}");
            Console.WriteLine($"Картофель (г.): {Potatoes}");
            Console.WriteLine($"Мясо (г.): {Meat}");
            Console.WriteLine($"Калорийность (ккал): {Caloric}");
            Console.WriteLine($"Время приготовления: {Time}");
        }
    }

    public class Salad : Dish
    {
        private double _cabbage;
        private double _cucumber;
        private string _dressing; 

        public Salad(double cabbage, string name, double caloric, string time, double cucumber, string dressing)
            : base(name, caloric, time)
        {
            this.Cucumber = cucumber;
            this.Cabbage = cabbage;
            this.Dressing = dressing;
        }

      
        public double Cabbage
        {
            get { return _cabbage; }
            set
            {
                if (value < 0) throw new ArgumentException("Количество капусты не может быть отрицательным.");
                _cabbage = value;
            }
        }

        public double Cucumber
        {
            get { return _cucumber; }
            set
            {
                if (value < 0) throw new ArgumentException("Количество огурцов не может быть отрицательным.");
                _cucumber = value;
            }
        }

        public string Dressing
        {
            get { return _dressing; }
            set
            {
                if (string.IsNullOrWhiteSpace(value)) throw new ArgumentException("Заправка для салата должна быть указана.");
                _dressing = value;
            }
        }

       
        public void MixIngredients()
        {
            Console.WriteLine($"[Процесс]: Нарезаем овощи и заправляем соусом «{Dressing}»...");
        }

        public override void Cook()
        {
            MixIngredients(); 
            Console.WriteLine($"Готовим: {Name}\nРецепт:");
            Console.WriteLine($"Огурец (г.): {Cucumber}");
            Console.WriteLine($"Капуста (г.): {Cabbage}");
            Console.WriteLine($"Заправка: {Dressing}");
            Console.WriteLine($"Калорийность (ккал): {Caloric}");
            Console.WriteLine($"Время приготовления: {Time}");
        }
    }

    public class Desert : Dish
    {
        private double _biscuit;
        private double _iceCream;
        private double _sugar; 

        public Desert(string name, double caloric, string time, double biscuit, double iceCream, double sugar)
            : base(name, caloric, time)
        {
            this.Biscuit = biscuit;
            this.Ice_cream = iceCream;
            this.Sugar = sugar;
        }

        
        public double Biscuit
        {
            get { return _biscuit; }
            set
            {
                if (value < 0) throw new ArgumentException("Количество печенья не может быть отрицательным.");
                _biscuit = value;
            }
        }

        public double Ice_cream
        {
            get { return _iceCream; }
            set
            {
                if (value < 0) throw new ArgumentException("Количество мороженого не может быть отрицательным.");
                _iceCream = value;
            }
        }

        public double Sugar
        {
            get { return _sugar; }
            set
            {
                if (value < 0) throw new ArgumentException("Количество сахара не может быть отрицательным.");
                if (value > 500) throw new ArgumentException("Слишком много сахара, это вредно!");
                _sugar = value;
            }
        }

       
        public void Decorate()
        {
            Console.WriteLine($"[Процесс]: Украшаем десерт «{Name}» посыпкой и кремом...");
        }

        public override void Cook()
        {
            Decorate(); 
            Console.WriteLine($"Готовим: {Name}\nРецепт:");
            Console.WriteLine($"Печенье (г.): {Biscuit}");
            Console.WriteLine($"Мороженое (г.): {Ice_cream}");
            Console.WriteLine($"Сахар (г.): {Sugar}");
            Console.WriteLine($"Калорийность (ккал): {Caloric}");
            Console.WriteLine($"Время приготовления: {Time}");
        }
    }

    static void Main(string[] args)
    {
        try
        {
            
            Dish[] dishes =
            {
                new Soup(1.5, "Борщ", 350, "45 минут", 300, 400),
                new Salad(200, "Цезарь", 210, "15 минут", 150, "Чесночный соус"),
                new Desert("Торт", 450, "30 минут", 250, 100, 50)
            };

            foreach (Dish dis in dishes)
            {
                dis.Cook();
                Console.WriteLine();
            }
        }
        catch (Exception e)
        {
            Console.WriteLine($"\n[Ошибка валидации]: {e.Message}");
        }
    }
}
