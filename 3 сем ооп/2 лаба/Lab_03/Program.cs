using System;

class TV
{
    // Приватные поля
    private string brand;
    private int channel;
    private int volume;

    // Статическое поле — счётчик созданных телевизоров
    public static int TVCount = 0;

    // Конструктор с параметром (марка)
    public TV(string brand)
    {
        this.brand = brand;
        this.channel = 1;   // канал по умолчанию
        this.volume = 50;   // громкость по умолчанию
        TVCount++;          // увеличиваем счётчик
    }

    // Свойства
    public string Brand
    {
        get { return brand; }
        set { brand = value; }
    }

    public int Channel
    {
        get { return channel; }
        set
        {
            if (value < 1)
                throw new ArgumentException("Канал не может быть меньше 1");
            channel = value;
        }
    }

    public int Volume
    {
        get { return volume; }
        set
        {
            if (value < 0) value = 0;
            if (value > 100) value = 100;
            volume = value;
        }
    }

    // Метод переключения канала
    public void ChangeChannel(int newChannel)
    {
        if (newChannel < 1)
        {
            Console.WriteLine("Ошибка: канал не может быть меньше 1");
            return;
        }
        channel = newChannel;
        Console.WriteLine($"Канал переключён на {channel}");
    }

    // Метод увеличения громкости
    public void VolumeUp()
    {
        if (volume < 100)
        {
            volume++;
            Console.WriteLine($"Громкость: {volume}");
        }
        else
        {
            Console.WriteLine("Громкость уже максимальная (100)");
        }
    }

    // Метод уменьшения громкости
    public void VolumeDown()
    {
        if (volume > 0)
        {
            volume--;
            Console.WriteLine($"Громкость: {volume}");
        }
        else
        {
            Console.WriteLine("Громкость уже минимальная (0)");
        }
    }

    // Метод вывода информации
    public void PrintInfo()
    {
        Console.WriteLine($"Телевизор {brand}: канал {channel}, громкость {volume}");
    }
}

class Program
{
    static void Main()
    {
        Console.WriteLine($"Создано телевизоров: {TV.TVCount}\n");

        TV tv1 = new TV("Samsung");
        tv1.PrintInfo();
        tv1.ChangeChannel(5);
        tv1.VolumeUp();
        tv1.VolumeUp();
        tv1.VolumeDown();
        tv1.PrintInfo();

        Console.WriteLine();

        TV tv2 = new TV("LG");
        tv2.PrintInfo();

        Console.WriteLine($"\nВсего создано телевизоров: {TV.TVCount}");
    }
}