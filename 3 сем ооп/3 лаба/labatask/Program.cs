using System;

// ==========================================
// 1. АБСТРАКЦИЯ (Abstraction)
// ==========================================
// Мы создаем абстрактный класс, который описывает общее поведение
// для всех банковских счетов, скрывая детали конкретных реализаций.
public abstract class BankAccount
{
    // Инкапсулированное поле: доступно только внутри этого класса и его наследников
    protected decimal balance;

    public string AccountNumber { get; }
    public string Owner { get; }

    // Конструктор базового класса
    protected BankAccount(string accountNumber, string owner, decimal initialBalance)
    {
        AccountNumber = accountNumber;
        Owner = owner;
        balance = initialBalance;
    }

    // Абстрактный метод: у каждого типа счета будет свой алгоритм списания
    public abstract void Withdraw(decimal amount);

    // Обычный метод, общий для всех счетов
    public void Deposit(decimal amount)
    {
        if (amount > 0)
        {
            balance += amount;
            Console.WriteLine($"Пополнение счета {AccountNumber} на {amount:C}. Текущий баланс: {balance:C}");
        }
    }

    // Виртуальный метод: имеет базовую логику, но может быть переопределен
    public virtual void PrintReport()
    {
        Console.WriteLine($"Счет: {AccountNumber} | Владелец: {Owner} | Баланс: {balance:C}");
    }
}

// ==========================================
// 2. НАСЛЕДОВАНИЕ (Inheritance)
// ==========================================
// Класс SavingsAccount (Сберегательный счет) наследует все свойства и методы BankAccount

public class SavingsAccount : BankAccount
{
    // Процентная ставка — уникальное свойство сберегательного счета
    public decimal InterestRate { get; }

    public SavingsAccount(string accountNumber, string owner, decimal initialBalance, decimal interestRate)
        : base(accountNumber, owner, initialBalance) // Вызов конструктора базового класса
    {
        InterestRate = interestRate;
    }

    // Реализация абстрактного метода Withdraw (списание)
    public override void Withdraw(decimal amount)
    {
        if (amount <= 0) return;

        // Бизнес-правило: со сберегательного счета нельзя снимать деньги в минус
        if (balance - amount >= 0)
        {
            balance -= amount;
            Console.WriteLine($"Со счета {AccountNumber} снято {amount:C}. Остаток: {balance:C}");
        }
        else
        {
            Console.WriteLine($"Ошибка! На счете {AccountNumber} недостаточно средств для снятия {amount:C}");
        }
    }

    // Переопределение виртуального метода (дополняем отчет информацией о процентах)
    public override void PrintReport()
    {
        Console.WriteLine($"[Сберегательный] Счет: {AccountNumber} | Владелец: {Owner} | Баланс: {balance:C} | Ставка: {InterestRate}%");
    }
}

// Еще один наследник: Кредитный счет
public class CreditAccount : BankAccount
{
    public decimal CreditLimit { get; }

    public CreditAccount(string accountNumber, string owner, decimal initialBalance, decimal creditLimit)
        : base(accountNumber, owner, initialBalance)
    {
        CreditLimit = creditLimit;
    }

    // Реализация абстрактного метода Withdraw для кредитного счета
    public override void Withdraw(decimal amount)
    {
        if (amount <= 0) return;

        // Бизнес-правило: можно уходить в минус до определенного кредитного лимита
        if (balance - amount >= -CreditLimit)
        {
            balance -= amount;
            Console.WriteLine($"Со счета {AccountNumber} снято {amount:C} (Кредитные средства). Текущий баланс: {balance:C}");
        }
        else
        {
            Console.WriteLine($"Ошибка! Превышен кредитный лимит на счете {AccountNumber}. Снятие {amount:C} невозможно.");
        }
    }
}

// ==========================================
// ТЕСТИРОВАНИЕ ПРОГРАММЫ
// ==========================================
class Program
{
    static void Main()
    {
        // 3. ИНКАПСУЛЯЦИЯ (Encapsulation) на практике:
        // Мы не можем напрямую написать account1.balance = -5000; (будет ошибка компиляции).
        // Доступ к балансу строго контролируется методами Deposit и Withdraw.

        // 4. ПОЛИМОРФИЗМ (Polymorphism) на практике:
        // Создаем массив базового типа BankAccount, но кладем туда разные объекты-наследники.
        BankAccount[] accounts = new BankAccount[]
        {
            new SavingsAccount("SAV-001", "Иван Петров", 1000m, 5.5m),
            new CreditAccount("CRE-002", "Анна Сидорова", 0m, 5000m)
        };

        Console.WriteLine("--- Вызов полиморфных методов --- \n");

        foreach (var account in accounts)
        {
            // Метод Deposit работает одинаково для всех
            account.Deposit(500m);

            // Метод Withdraw сработает ПО-РАЗНОМУ для каждого счета благодаря полиморфизму
            account.Withdraw(1200m);

            // Метод PrintReport вызовет переопределенную версию для сберегательного счета
            // и базовую версию для кредитного счета.
            account.PrintReport();

            Console.WriteLine(new string('-', 50));
        }
    }
}
