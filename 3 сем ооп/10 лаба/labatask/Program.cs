using System;
using System.Collections.Generic;
using System.Linq;

//Select() SelectMany()
var groups = new List<Group>
{
    new Group { Name = "ИС-21", Students = new List<string> { "Иван", "Анна" } },
    new Group { Name = "ПИ-22", Students = new List<string> { "Петр", "Мария", "Олег" } }
};

// 1. Select: получаем коллекцию коллекций
var selectResult = groups.Select(g => g.Students);

Console.WriteLine("Результат Select");
foreach (var list in selectResult)
{
    Console.WriteLine("Список группы: " + string.Join(", ", list));
}

// 2. SelectMany: всё в один общий список
var selectManyResult = groups.SelectMany(g => g.Students);

Console.WriteLine("\nРезультат SelectMany");
Console.WriteLine("Все студенты одним списком: " + string.Join(", ", selectManyResult));


// Distinct, Union, Intersect, Except

int[] listA = { 1, 2, 2, 3, 4 };
int[] listB = { 3, 4, 4, 5, 6 };

// 1. Distinct — убираем дубли из списка
var distinct = listA.Distinct(); // 1, 2, 3, 4

// 2. Union — склеиваем оба списка без повторов
var union = listA.Union(listB); // 1, 2, 3, 4, 5, 6

// 3. Intersect — ищем общие элементы
var intersect = listA.Intersect(listB); // 3, 4

// 4. Except — берем из listA то, чего нет в listB
var except = listA.Except(listB); // 1, 2

Console.WriteLine("\nМетоды множеств");
Console.WriteLine("Исходный A: " + string.Join(", ", listA));
Console.WriteLine("Исходный B: " + string.Join(", ", listB));
Console.WriteLine("Distinct (уникальные из A): " + string.Join(", ", distinct));
Console.WriteLine("Union (A + B без дублей): " + string.Join(", ", union));
Console.WriteLine("Intersect (общие для A и B): " + string.Join(", ", intersect));
Console.WriteLine("Except (есть в A, но нет в B): " + string.Join(", ", except));


// Вспомогательный класс для первой части
class Group
{
    public required string Name { get; set; }
    public required List<string> Students { get; set; }
}

