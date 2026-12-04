using System;
using System.Collections.Concurrent;

internal class Program
    {

    public class Order
    {
        private static int orderID;
        private string customerName;
        private int amount;

        public Order()
        {
            orderID++;
            this.customerName = "Неизвестно";
            this.amount = 0;
        }

        public Order(string customerName) : this()
        {
            this.customerName = customerName;
        }
        public Order(string customerName, int amount) : this(customerName)
        {
            this.amount = amount;
        }

        public void Print()
        {
            Console.WriteLine($"orderID = {orderID}");
            Console.WriteLine($"customerName = {customerName}");
            Console.WriteLine($"amount = {amount}");
        }
    }
        static void Main(string[] args)
        {
        Order order1 = new Order();
        order1.Print();
        Console.WriteLine();

        Order order2 = new Order("Bob");
        order2.Print();
        Console.WriteLine();

        Order order3 = new Order("Alex", 200);
        order3.Print();
        
        }
    }

