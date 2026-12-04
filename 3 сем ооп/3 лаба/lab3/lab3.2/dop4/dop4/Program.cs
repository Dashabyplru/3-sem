using System;

namespace RPGCharacters
{
    // ==================== БАЗОВЫЙ КЛАСС ====================
    public abstract class Character
    {
        private string _name;
        private int _level;
        private int _health;
        private int _maxHealth;
        private int _strength;
        private int _agility;
        private int _intelligence;
        private int _experience;
        private int _expToNext;

        public string Name => _name;
        public int Level => _level;
        public int Health => _health;
        public int MaxHealth => _maxHealth;
        public int Strength => _strength;
        public int Agility => _agility;
        public int Intelligence => _intelligence;
        public int Experience => _experience;
        public int ExpToNext => _expToNext;
        public bool IsAlive => _health > 0;

        protected Character(string name, int level, int hp, int str, int agi, int intel)
        {
            _name = name;
            _level = level < 1 ? 1 : level;
            _maxHealth = hp < 1 ? 1 : hp;
            _health = _maxHealth;
            _strength = str < 0 ? 0 : str;
            _agility = agi < 0 ? 0 : agi;
            _intelligence = intel < 0 ? 0 : intel;
            _experience = 0;
            _expToNext = 100 * _level;
        }

        // Инкапсуляция здоровья: не ниже 0 и не выше максимума
        protected void SetHealth(int value)
        {
            if (value < 0) value = 0;
            else if (value > _maxHealth) value = _maxHealth;
            _health = value;
        }

        protected void ChangeMaxHealth(int delta)
        {
            _maxHealth += delta;
            if (_maxHealth < 1) _maxHealth = 1;
            if (_health > _maxHealth) _health = _maxHealth;
        }

        protected void ChangeStrength(int delta)
        {
            _strength += delta;
            if (_strength < 0) _strength = 0;
        }

        protected void ChangeAgility(int delta)
        {
            _agility += delta;
            if (_agility < 0) _agility = 0;
        }

        protected void ChangeIntelligence(int delta)
        {
            _intelligence += delta;
            if (_intelligence < 0) _intelligence = 0;
        }

        public abstract int Attack();
        public abstract void TakeDamage(int damage);
        protected abstract void ApplyLevelUpBonuses();

        public void GainExperience(int amount)
        {
            if (amount <= 0) return;
            _experience += amount;
            Console.WriteLine($"{Name} получает {amount} опыта. ({_experience}/{_expToNext})");

            while (_experience >= _expToNext)
            {
                _experience -= _expToNext;
                LevelUp();
            }
        }

        private void LevelUp()
        {
            _level++;
            _expToNext = 100 * _level;
            ApplyLevelUpBonuses();
            SetHealth(_maxHealth); // полное восстановление
            Console.WriteLine($"*** {Name} повысил уровень до {Level}! ***");
            PrintStats();
        }

        public virtual void PrintStats()
        {
            Console.WriteLine($"--- {GetType().Name}: {Name} ---");
            Console.WriteLine($"Уровень: {Level}, HP: {Health}/{MaxHealth}");
            Console.WriteLine($"СИЛ: {Strength}, ЛОВ: {Agility}, ИНТ: {Intelligence}");
        }
    }

    // ==================== ВОИН ====================
    public class Warrior : Character
    {
        private int _rage;
        private int _maxRage;
        private int _blockChance;
        private bool _isBlocking;
        private static readonly Random _rng = new Random();

        public int Rage => _rage;

        public Warrior(string name, int level = 1)
            : base(name, level,
                   hp: 150 + (level - 1) * 20,
                   str: 15 + (level - 1) * 3,
                   agi: 5 + (level - 1) * 1,
                   intel: 3 + (level - 1) * 1)
        {
            _rage = 0;
            _maxRage = 100 + (level - 1) * 5;
            _blockChance = 10 + (level - 1) * 2;
        }

        public void ActivateBlock()
        {
            if (_rage >= 20)
            {
                _rage -= 20;
                _isBlocking = true;
                Console.WriteLine($"{Name} встаёт в блок! (Ярость: {_rage})");
            }
            else Console.WriteLine($"{Name}: недостаточно ярости для блока.");
        }

        public override int Attack()
        {
            int damage = Strength * 2;

            if (_rage >= 50)
            {
                damage = (int)(damage * 1.5);
                _rage -= 50;
                Console.WriteLine($"{Name} совершает ЯРОСТНЫЙ УДАР! (Ярость: {_rage})");
            }
            else
            {
                _rage += 15;
                if (_rage > _maxRage) _rage = _maxRage;
                Console.WriteLine($"{Name} атакует мечом. (Ярость: {_rage})");
            }
            return damage;
        }

        public override void TakeDamage(int damage)
        {
            if (damage <= 0) return;

            if (_isBlocking)
            {
                damage /= 2;
                _isBlocking = false;
                Console.WriteLine($"{Name} блокирует половину урона!");
            }
            else if (_rng.Next(100) < _blockChance)
            {
                damage /= 2;
                Console.WriteLine($"{Name} случайно блокирует половину урона!");
            }

            SetHealth(Health - damage);
            _rage += 10;
            if (_rage > _maxRage) _rage = _maxRage;
            Console.WriteLine($"{Name} получает {damage} урона. HP: {Health}/{MaxHealth}");
        }

        protected override void ApplyLevelUpBonuses()
        {
            ChangeMaxHealth(20);
            ChangeStrength(3);
            ChangeAgility(1);
            ChangeIntelligence(1);
            _blockChance += 2;
            if (_blockChance > 75) _blockChance = 75;
            _maxRage += 5;
        }

        public override void PrintStats()
        {
            base.PrintStats();
            Console.WriteLine($"Ярость: {_rage}/{_maxRage}, Шанс блока: {_blockChance}%");
        }
    }

    // ==================== МАГ ====================
    public class Mage : Character
    {
        private int _mana;
        private int _maxMana;
        private int _spellPower;

        public int Mana => _mana;
        public int MaxMana => _maxMana;

        public Mage(string name, int level = 1)
            : base(name, level,
                   hp: 80 + (level - 1) * 10,
                   str: 3 + (level - 1) * 1,
                   agi: 5 + (level - 1) * 1,
                   intel: 18 + (level - 1) * 4)
        {
            _maxMana = 100 + (level - 1) * 20;
            _mana = _maxMana;
            _spellPower = 10 + (level - 1) * 2;
        }

        public override int Attack()
        {
            if (_mana >= 25)
            {
                _mana -= 25;
                Console.WriteLine($"{Name} бросает ОГНЕННЫЙ ШАР! (Мана: {_mana})");
                return Intelligence * 2 + _spellPower;
            }
            if (_mana >= 15)
            {
                _mana -= 15;
                Console.WriteLine($"{Name} выпускает ЛЕДЯНУЮ СТРЕЛУ! (Мана: {_mana})");
                return (int)(Intelligence * 1.3) + _spellPower;
            }
            Console.WriteLine($"{Name} применяет ВОЛШЕБНУЮ СТРЕЛУ (без маны).");
            return Intelligence / 2 + _spellPower;
        }

        public override void TakeDamage(int damage)
        {
            if (damage <= 0) return;

            // Магический щит поглощает часть урона маной
            int absorbed = damage / 4;
            if (absorbed > _mana) absorbed = _mana;
            _mana -= absorbed;
            damage -= absorbed;

            SetHealth(Health - damage);
            Console.WriteLine($"{Name} получает {damage} урона (щит: {absorbed}). " +
                              $"HP: {Health}/{MaxHealth}, Мана: {_mana}/{_maxMana}");
        }

        protected override void ApplyLevelUpBonuses()
        {
            ChangeMaxHealth(10);
            ChangeStrength(1);
            ChangeAgility(1);
            ChangeIntelligence(4);
            _maxMana += 20;
            _mana = _maxMana;
            _spellPower += 2;
        }

        public override void PrintStats()
        {
            base.PrintStats();
            Console.WriteLine($"Мана: {_mana}/{_maxMana}, Сила заклинаний: {_spellPower}");
        }
    }

    // ==================== ЛУЧНИК ====================
    public class Archer : Character
    {
        private int _accuracy;
        private int _critChance;
        private double _critMult;
        private static readonly Random _rng = new Random();

        public Archer(string name, int level = 1)
            : base(name, level,
                   hp: 100 + (level - 1) * 12,
                   str: 8 + (level - 1) * 2,
                   agi: 16 + (level - 1) * 3,
                   intel: 5 + (level - 1) * 1)
        {
            _accuracy = 75 + (level - 1) * 2;
            if (_accuracy > 100) _accuracy = 100;
            _critChance = 10 + (level - 1) * 2;
            _critMult = 2.0;
        }

        public override int Attack()
        {
            // Проверка на попадание
            if (_rng.Next(100) >= _accuracy)
            {
                Console.WriteLine($"{Name} промахивается! (Меткость: {_accuracy}%)");
                return 0;
            }

            int damage = Agility * 2;

            // Проверка на критический удар
            if (_rng.Next(100) < _critChance)
            {
                damage = (int)(damage * _critMult);
                Console.WriteLine($"{Name} наносит КРИТ! (x{_critMult:F1})");
            }
            else Console.WriteLine($"{Name} стреляет из лука.");

            return damage;
        }

        public override void TakeDamage(int damage)
        {
            if (damage <= 0) return;

            // Уклонение за счёт ловкости
            int dodgeChance = Agility / 2;
            if (dodgeChance > 50) dodgeChance = 50;
            if (_rng.Next(100) < dodgeChance)
            {
                Console.WriteLine($"{Name} уклоняется!");
                return;
            }

            SetHealth(Health - damage);
            Console.WriteLine($"{Name} получает {damage} урона. HP: {Health}/{MaxHealth}");
        }

        protected override void ApplyLevelUpBonuses()
        {
            ChangeMaxHealth(12);
            ChangeStrength(2);
            ChangeAgility(3);
            ChangeIntelligence(1);
            _accuracy += 2;
            if (_accuracy > 100) _accuracy = 100;
            _critChance += 2;
            if (_critChance > 75) _critChance = 75;
            if (Level % 5 == 0)
            {
                _critMult += 0.1;
                Console.WriteLine($"{Name} усиливает крит до x{_critMult:F1}!");
            }
        }

        public override void PrintStats()
        {
            base.PrintStats();
            Console.WriteLine($"Меткость: {_accuracy}%, Крит: {_critChance}% (x{_critMult:F1})");
        }
    }

    // ==================== MAIN ====================
    class Program
    {
        static void Main()
        {
            Character[] party =
            {
                new Warrior("Гром"),
                new Mage("Мерлин"),
                new Archer("Леголас")
            };

            foreach (var c in party) { c.PrintStats(); Console.WriteLine(); }

            Console.WriteLine("=== БИТВА ===\n");

            // Воин атакует мага
            int dmg = party[0].Attack();
            party[1].TakeDamage(dmg);
            Console.WriteLine();

            // Маг атакует лучника
            dmg = party[1].Attack();
            party[2].TakeDamage(dmg);
            Console.WriteLine();

            // Воин блокирует, лучник стреляет
            ((Warrior)party[0]).ActivateBlock();
            dmg = party[2].Attack();
            party[0].TakeDamage(dmg);
            Console.WriteLine();

            Console.WriteLine("=== ОПЫТ И УРОВНИ ===\n");
            foreach (var c in party) { c.GainExperience(350); Console.WriteLine(); }

            Console.WriteLine("=== ИНКАПСУЛЯЦИЯ HP ===");
            party[1].TakeDamage(99999);
            Console.WriteLine($"{party[1].Name}.Health = {party[1].Health} (не может быть < 0)");

            Console.WriteLine("\n=== ФИНАЛЬНЫЕ ХАРАКТЕРИСТИКИ ===");
            foreach (var c in party) { Console.WriteLine(); c.PrintStats(); }
        }
    }
}