//using System;
//using System.Linq;

//class Program
//{
//    static void Main(string[] args)
//    {
//        // Входной пароль для проверки
//        string pw = "123";
//        Console.WriteLine($"Проверяем исходный пароль: {pw}\n");

//        // Флаг, который покажет, прошел ли пароль ВСЕ проверки
//        bool isPasswordValid = false;

//        try
//        {
//            //Проверка длины (ровно 8 символов)
//            if (pw.Length != 8)
//            {
//                throw new Exception("Пароль должен содержать ровно 8 символов.");
//            }
//            Console.WriteLine("[Шаг 1]: Успешно. Длина пароля — 8 символов.");

//            try
//            {
//                //Проверка состава (4 буквы и 4 цифры)
//                int letterCount = pw.Count(char.IsLetter);
//                int digitCount = pw.Count(char.IsDigit);

//                if (letterCount != 4 || digitCount != 4)
//                {
//                    throw new Exception($"Пароль должен содержать ровно 4 буквы и 4 цифры. (Сейчас букв: {letterCount}, цифр: {digitCount})");
//                }
//                Console.WriteLine("[Шаг 2]: Успешно. В пароле ровно 4 буквы и 4 цифры.");

//                try
//                {
//                    //Проверка регистра букв (все буквы заглавные)
//                    bool allLettersUpper = pw.Where(char.IsLetter).All(char.IsUpper);

//                    if (!allLettersUpper)
//                    {
//                        throw new Exception("Все буквы в пароле должны быть заглавными.");
//                    }
//                    Console.WriteLine("[Шаг 3]: Успешно. Все буквы заглавные.");

//                    // Если дошли сюда — исходный пароль идеален
//                    isPasswordValid = true;
//                    Console.WriteLine("\n Итог: Исходный пароль успешно прошёл все проверки!");
//                }
//                catch (Exception ex)
//                {
//                    Console.WriteLine($"\n Ошибка на Шаге 3: {ex.Message}");
//                }
//            }
//            catch (Exception ex)
//            {
//                Console.WriteLine($"\n Ошибка на Шаге 2: {ex.Message}");
//            }
//        }
//        catch (Exception ex)
//        {
//            Console.WriteLine($"\n Ошибка на Шаге 1: {ex.Message}");
//        }

//        // БЛОК ГЕНЕРАЦИИ ПАРОЛЯ
//        if (!isPasswordValid)
//        {
//            Console.WriteLine("\n--------------------------------------------------");
//            Console.WriteLine(" Исходный пароль не подошел. Генерируем новый...");

//            Random rand = new Random();

//            // Наборы доступных символов
//            string letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
//            string digits = "0123456789";

//            // Генерируем 4 случайные заглавные буквы и 4 случайные цифры
//            char[] generatedChars = new char[8];
//            for (int i = 0; i < 4; i++)
//            {
//                generatedChars[i] = letters[rand.Next(letters.Length)];
//                generatedChars[i + 4] = digits[rand.Next(digits.Length)];
//            }

//            // Перемешиваем символы случайным образом, чтобы буквы и цифры не шли строго друг за другом
//            string generatedPassword = new string(generatedChars.OrderBy(x => rand.Next()).ToArray());

//            Console.WriteLine($"Сгенерирован идеальный пароль: {generatedPassword}");
//        }

//        Console.ReadLine();
//    }
//}

using System;

class Program
{
    public struct MonthlyData<TMonth, TValue>
    {
        public TMonth MonthNumber;
        public TValue AvgTemperature;

        public MonthlyData(TMonth monthNumber, TValue avgTemperature)
        {
            MonthNumber = monthNumber;
            AvgTemperature = avgTemperature;
        }
    }

    static double CalculateAverage<TMonth, TValue>(MonthlyData<TMonth, TValue>[] data)
        where TValue : IConvertible
    {
        double sum = 0;
        for (int i = 0; i < data.Length; i++)
        {
            sum += Convert.ToDouble(data[i].AvgTemperature);
        }
        return sum / data.Length;
    }

    static MonthlyData<TMonth, TValue> FindMinTemperature<TMonth, TValue>(MonthlyData<TMonth, TValue>[] data)
        where TValue : IConvertible
    {
        MonthlyData<TMonth, TValue> minElement = data[0];
        double minTemp = Convert.ToDouble(data[0].AvgTemperature);

        for (int i = 1; i < data.Length; i++)
        {
            double currentTemp = Convert.ToDouble(data[i].AvgTemperature);
            if (currentTemp < minTemp)
            {
                minTemp = currentTemp;
                minElement = data[i];
            }
        }
        return minElement;
    }

    static MonthlyData<TMonth, TValue> FindMaxTemperature<TMonth, TValue>(MonthlyData<TMonth, TValue>[] data)
        where TValue : IConvertible
    {
        MonthlyData<TMonth, TValue> maxElement = data[0];
        double maxTemp = Convert.ToDouble(data[0].AvgTemperature);

        for (int i = 1; i < data.Length; i++)
        {
            double currentTemp = Convert.ToDouble(data[i].AvgTemperature);
            if (currentTemp > maxTemp)
            {
                maxTemp = currentTemp;
                maxElement = data[i];
            }
        }
        return maxElement;
    }

    static void Main()
    {
        MonthlyData<int, float>[] yearData = new MonthlyData<int, float>[]
        {
            new MonthlyData<int, float>(7, 21.8f),  // Июль
            new MonthlyData<int, float>(1, -6.5f),  // Январь
            new MonthlyData<int, float>(11, 1.2f),  // Ноябрь
            new MonthlyData<int, float>(4, 8.2f),   // Апрель
            new MonthlyData<int, float>(12, -3.8f), // Декабрь
            new MonthlyData<int, float>(2, -5.0f),  // Февраль
            new MonthlyData<int, float>(8, 20.1f),  // Август
            new MonthlyData<int, float>(5, 15.0f),  // Май
            new MonthlyData<int, float>(3, 0.5f),   // Март
            new MonthlyData<int, float>(10, 7.5f),  // Октябрь
            new MonthlyData<int, float>(6, 19.4f),  // Июнь
            new MonthlyData<int, float>(9, 14.3f)   // Сентябрь
        };

        double averageAnnualTemp = CalculateAverage(yearData);
        MonthlyData<int, float> coldestMonth = FindMinTemperature(yearData);
        MonthlyData<int, float> hottestMonth = FindMaxTemperature(yearData);

        Console.WriteLine($"Среднегодовая температура: {averageAnnualTemp:F2}°C");
        Console.WriteLine($"Самый холодный месяц: №{coldestMonth.MonthNumber} (Температура: {coldestMonth.AvgTemperature}°C)");
        Console.WriteLine($"Самый теплый месяц:   №{hottestMonth.MonthNumber} (Температура: {hottestMonth.AvgTemperature}°C)");

        Console.ReadLine();
    }
}
