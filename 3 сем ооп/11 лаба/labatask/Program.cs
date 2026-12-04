using System;
using System.Reflection;
//Создайте класс SecretAgent:
//Свойства CodeName(string) и MissionCount(int).
//Приватное поле _realName (string).
//Приватный метод GetSecretMessage(string prefix), возвращающий строку с префиксом и _realName.
//Через System.Reflection у экземпляра класса:
//Выведите имя типа и все публичные свойства с их значениями.
//Измените приватное поле _realName.
//Вызовите приватный метод GetSecretMessage и выведите результат.
public class SecretAgent
{
    public string CodeName { get; set; } = ""; 
    public int MissionCount { get; set; }
    private string _realName = "Иван Иванов";

    private string GetSecretMessage(string prefix)
    {
        return $"{prefix}: доступ разрешен для {_realName}";
    }
}

class Program
{
    static void Main()
    {
        var agent = new SecretAgent { CodeName = "Ястреб", MissionCount = 5 };

        Type type = agent.GetType();
        Console.WriteLine($"Исследуемый класс: {type.Name}\n");

        Console.WriteLine("Публичные свойства:");
        PropertyInfo[] properties = type.GetProperties();
        foreach (PropertyInfo prop in properties)
        {
            object? value = prop.GetValue(agent);
            Console.WriteLine($"- {prop.Name} = {value}");
        }

        FieldInfo? privateField = type.GetField("_realName", BindingFlags.NonPublic | BindingFlags.Instance); 
        if (privateField != null)
        {
            privateField.SetValue(agent, "Алексей Смирнов");
            Console.WriteLine("\nПриватное поле _realName успешно изменено.");
        }

        MethodInfo? privateMethod = type.GetMethod("GetSecretMessage", BindingFlags.NonPublic | BindingFlags.Instance); 
        if (privateMethod != null)
        {
            object? result = privateMethod.Invoke(agent, new object[] { "ВНИМАНИЕ" });
            Console.WriteLine($"Результат метода: {result}");
        }
    }
}
