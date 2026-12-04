using System;
using System.Collections.Generic;

class HistoryList
{
    private List<int> items = new List<int>();
    private Stack<List<int>> undoStack = new Stack<List<int>>();
    private Stack<List<int>> redoStack = new Stack<List<int>>();
    private const int MaxHistory = 10;

    public int Count => items.Count;

    public int this[int index]
    {
        get => items[index];
        set => items[index] = value;
    }

    private void SaveState()
    {
        undoStack.Push(new List<int>(items));
        if (undoStack.Count > MaxHistory)
        {
            // Удаляем самый старый элемент (дно стека)
            var temp = new Stack<List<int>>();
            while (undoStack.Count > 1) temp.Push(undoStack.Pop());
            undoStack.Pop(); // удаляем старый
            while (temp.Count > 0) undoStack.Push(temp.Pop());
        }
        redoStack.Clear(); // при новом действии redo сбрасывается
    }

    public static HistoryList operator +(HistoryList list, int value)
    {
        list.SaveState();
        list.items.Add(value);
        return list;
    }

    public static HistoryList operator -(HistoryList list)
    {
        if (list.items.Count == 0) return list;
        list.SaveState();
        list.items.RemoveAt(list.items.Count - 1);
        return list;
    }

    public void Undo()
    {
        if (undoStack.Count == 0)
        {
            Console.WriteLine("Нет действий для отмены");
            return;
        }
        redoStack.Push(new List<int>(items));
        items = undoStack.Pop();
    }

    public void Redo()
    {
        if (redoStack.Count == 0)
        {
            Console.WriteLine("Нет действий для повтора");
            return;
        }
        undoStack.Push(new List<int>(items));
        items = redoStack.Pop();
    }

    public override string ToString() => "[" + string.Join(", ", items) + "]";
}

class Program
{
    static void Main()
    {
        HistoryList list = new HistoryList();
        list = list + 1;
        list = list + 2;
        list = list + 3;
        Console.WriteLine("После добавлений: " + list); // [1, 2, 3]

        list = -list; // удалить последний
        Console.WriteLine("После удаления: " + list); // [1, 2]

        list.Undo();
        Console.WriteLine("После Undo: " + list); // [1, 2, 3]

        list.Undo();
        Console.WriteLine("После второго Undo: " + list); // [1, 2]

        list.Redo();
        Console.WriteLine("После Redo: " + list); // [1, 2, 3]
    }
}
