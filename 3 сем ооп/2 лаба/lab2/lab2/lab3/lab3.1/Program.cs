using System;
using System.Xml.Schema;


internal class Program
    {

   public class Employee
    {
        private string  name;
        private  int position;
        private double salary;
        private static int TotalEmployees = 0;

        public static int GetTotalEmployees()
        {
            return TotalEmployees;
        }
       public  void PrintInfo() {
            Console.WriteLine($"Имя: {name}");
            Console.WriteLine($"Позиция: {position}");
            Console.WriteLine($"Зарплата: {salary}");
          
                }

       public Employee( string name, int position, double salary)
        {   
            TotalEmployees++;
            this.name = name;
            this.position = position;
            this.salary = salary;
        }

       public Employee() {
            TotalEmployees++;
            name = "Данные не внесены";
            this.position = 0;
            salary = 0;
        }

        public void GiveRaise(double percent)
        {
            salary = salary + percent * salary / 100;
        }
 }
        static void Main(string[] args)
        {
        Employee Bob = new Employee("Bob", 1, 432);
        Bob.PrintInfo();
        Console.WriteLine($"Кол-во сотрудников {Employee.GetTotalEmployees()}");
        Console.WriteLine();

        Employee Alex = new Employee();
        Alex.PrintInfo();
        Console.WriteLine($"Кол-во сотрудников {Employee.GetTotalEmployees()}");
        Console.WriteLine();

        Bob.GiveRaise(72);
        Bob.PrintInfo();
        Console.WriteLine($"Кол-во сотрудников {Employee.GetTotalEmployees()}");
        }
    }

