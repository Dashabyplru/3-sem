using System;

    internal class Program
    {
    public class Logger
    {
        static private int InstanceCount = 0;


        public Logger()
        {
            InstanceCount++;
        }

        static public int GetInstanceCount()
        {
            return InstanceCount;
        }
    } 
        static void Main(string[] args)
        {

        Logger logger1 = new Logger();
        Console.WriteLine(Logger.GetInstanceCount());
        Console.WriteLine();

        Logger logger2 = new Logger();
        Console.WriteLine(Logger.GetInstanceCount());
        Console.WriteLine();

        Logger logger3 = new Logger();
        Console.WriteLine(Logger.GetInstanceCount());
        Console.WriteLine();
    }
    }

