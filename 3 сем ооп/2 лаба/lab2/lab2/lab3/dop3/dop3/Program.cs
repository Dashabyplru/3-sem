using System;



    internal class Program
    {
    public class Document
    {
        int id;
        string title;
        static int nextId = 0;
        public Document() { 
            id = nextId;
            nextId++;
            title = "Неизвестно";
        }

        public Document(string title) : this()
        {
            this.title = title;
        }
        
        public static void ReserIdCounter()
        {
            nextId = 0;
        }

        public void printDoc()
        {
            Console.WriteLine($"id = {id}");
            Console.WriteLine($"title = {title}");
        }
    }
        static void Main(string[] args)
        {

        Document doc1 = new Document("information 1");
        doc1.printDoc();
        Console.WriteLine();

        Document doc2 = new Document("information 2");
        doc2.printDoc(); 
        Console.WriteLine();

        Document doc3 = new Document("information 3");
        doc3.printDoc();
        Console.WriteLine();

        Document.ReserIdCounter();

        Document doc4 = new Document("information 4");
        doc4.printDoc();
        }
    }

