using System;

internal class Program
{
    public class Employee
    {
        protected string Name { get; set; }
        protected double Salary { get; set; }
        protected int HireDate { get; set; }

        public int num1 = 0;
        private int num2;

        public int Num2
        {
            get {  return num2; }
            set { num2 = value; }
        }
        public Employee(string Name = "Неизвестно", double Salary = 0.0, int HireDate = 0)
        {
            this.Name = Name;
            this.Salary = Salary;
            this.HireDate = HireDate;

            this.num2 = 1;
        }

        protected virtual double CalculateBonus()
        {
            return Salary * HireDate / 100;
        }

        public virtual void DisplayInfo()
        {
            Console.WriteLine($"Сотрудник: {Name}, бонус: {CalculateBonus()} руб, всего: {CalculateSalary()} руб");
        }


        protected double CalculateSalary()
        {
            return Salary + CalculateBonus();
        }

        protected virtual int GetExperience()
        {
            return HireDate;
        }

        static public double GetTotalSalary(Employee[] employees)
        {
            double total = 0;
            foreach (Employee employee in employees)
            {
                total += employee.CalculateSalary();
            }
            return total;
        }

        static public Employee FindHighestPaid(Employee[] employees)
        {
            Employee buf = employees[0];

            foreach (Employee employee in employees)
            {
                if (employee.CalculateSalary() > buf.CalculateSalary())
                {
                    buf = employee;
                }
            }

            return buf;
        }
    }

    public class Manager : Employee
    {
        private double bonus;

        public Manager(string Name, double Salary, int HireDate, double bonus = 20) :
            base(Name, Salary, HireDate)
        {
            this.bonus = bonus;
        }

        protected override double CalculateBonus()
        {

            return (bonus + GetExperience()) * Salary / 100;
        }

        public override void DisplayInfo()
        {
            Console.WriteLine($"Менеджер: {Name}, стаж работы: {GetExperience()}, бонус: {CalculateBonus()} руб, всего: {CalculateSalary()} руб");
        }
    }

    public class Developer : Employee
    {
        private double bonus;
        private int projects;

        public Developer(string Name, double Salary, int HireDate, double bonus = 10, int projects = 0) :
            base(Name, Salary, HireDate)
        {
            this.bonus = bonus;
            this.projects = projects;
        }

        protected override double CalculateBonus()
        {
            return (bonus + GetExperience()) * Salary / 100 + projects * 500;
        }

        public override void DisplayInfo()
        {
            Console.WriteLine($"Разработчик: {Name}, стаж работы: {GetExperience()}, проекты: {projects}, бонус: {CalculateBonus()} руб, всего: {CalculateSalary()} руб");
        }
    }


    public class SalesPerson : Employee
    {
        private double bonus;
        private double SalesCount;
        public SalesPerson(string Name, double Salary, int HireDate, double SalesCount = 0, double bonus = 5) : base(Name, Salary, HireDate)
        {
            this.SalesCount = SalesCount;
            this.bonus = bonus;
        }

        protected override double CalculateBonus()
        {
            return (bonus + GetExperience()) * Salary / 100 + bonus * SalesCount / 100;
        }

        public override void DisplayInfo()
        {

            Console.WriteLine($"Менеджер по продажам: {Name}, стаж работы: {GetExperience()}, объем продаж: {SalesCount}, бонус от продаж: {bonus * SalesCount / 100},бонус: {CalculateBonus()} руб, всего: {CalculateSalary()} руб");
        }
    }
    static void Main(string[] args)
    {
        Employee[] employees = new Employee[]
        {
             new Employee("Bob", 1000, 1),
             new Manager("Alex", 3600, 3, 20),
             new Developer("Vladimir", 4000, 5, 10, 2)
    };

        foreach (Employee employee in employees)
        {
            employee.DisplayInfo();
        }


        Console.WriteLine($"Суммарная заработная плата сотрудников: {Employee.GetTotalSalary(employees)}");
        Employee firs_place = Employee.FindHighestPaid(employees);

        Console.WriteLine("Самая большая заработная плата:");
        firs_place.DisplayInfo();


        Console.WriteLine(firs_place.num1);
        Console.WriteLine(firs_place.Num2);
    }
}
