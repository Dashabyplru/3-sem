using System;
using System.CodeDom;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Runtime.Remoting;


public static class Shuffle_add
{
    private static readonly Random _rng = new Random();

    public static List<int> Shuffle(this List<int> l)
    {
       
        List<int> l_n = l.OrderBy(x => _rng.Next()).ToList();
        return l_n;
    }
}

public static class Average_add
{
    public static int Average(this List<int> l)
    {
        int sum = 0;

        foreach(int x in l)
        {
            sum += x;
        }

        return sum / l.Count;
    }
}


public static class GetUnique_add
{
    public static void GetUnique(this List <int> l)
    {
        Console.WriteLine($"Мн-во уникальных эл-ов: ");
        foreach (int x in l)
        {
            Console.Write($"{x} ");
        }
      
    }
}

internal class Program
{

    public class IntSet {

      public  List<int> l = new List<int>();
        static int id = 0;

       public IntSet()
        {
            id++;
        }

        public void addEl(int x)
        {
            if (!l.Contains(x))
            {
                l.Add(x);
            }
            else
            {
                Console.WriteLine("Элемент уже был в этом мн-ве");
            }
        }

        public static IntSet operator +(IntSet a, IntSet b)
        {
            IntSet c = new IntSet();

            foreach (int x in a.l)
            {
                if (!c.l.Contains(x))
                {
                    c.l.Add(x);
                }
            }

            foreach (int x in b.l)
            {
                if (!c.l.Contains(x))
                {
                    c.l.Add(x);
                }
            }
            return c;
        }

        public static IntSet operator *(IntSet a, IntSet b)
        {
            IntSet c = new IntSet();
     
            foreach (int x in a.l)
            {
                if(!c.l.Contains(x) && b.l.Contains(x))
                {
                    c.l.Add(x);
                }
            }
            return c;
        }

     
        public static IntSet operator -(IntSet a, IntSet b)
        {
            IntSet c = new IntSet();

            foreach(int x in a.l)
            {
                if (!c.l.Contains(x) && !b.l.Contains(x))
                {
                    c.l.Add(x);
                }
            }

            return c;
        }

        public static bool operator <(IntSet a, IntSet b)
        {
         
            bool flag = a.l.All(item => b.l.Contains(item));
            return flag;
        }

        public static bool operator >(IntSet a, IntSet b)
        {
            bool flag = b.l.All(item => a.l.Contains(item));
            return flag;
        }

        public void Print()
        {
            Console.WriteLine($"Множество: {id}");
            foreach (int x in l)
            {
                Console.Write($"{x} ");
            }
            Console.WriteLine();
            Console.WriteLine();
        }
 }

        static void Main(string[] args)
        {
        IntSet a1 = new IntSet();
        a1.addEl(1);
        a1.addEl(2);
        a1.addEl(3);
        a1.addEl(4);
        a1.addEl(5);
        a1.Print();


        IntSet a2 = new IntSet();
        a2.addEl(5);
        a2.addEl(6);
        a2.addEl(7);
        a2.addEl(8);
        a2.addEl(9);
        a2.addEl(10);
        a2.Print();

        IntSet a3 = a1 + a2;
        a3.Print();

        IntSet a4 = a3 - a1;
        a4.Print();

        IntSet a5 = a1 * a2;
        a5.Print();

        if (a3 > a4)
        {
            Console.WriteLine("a3 -> надмножество мн-ва а4");
        }
        else {
            Console.WriteLine("a3 не является надмножеством мн-ва a4");
        }


        a3.l =  a3.l.Shuffle();
        a3.Print();

        Console.WriteLine(a1.l.Average());

        a1.l.GetUnique();
    }
    }

