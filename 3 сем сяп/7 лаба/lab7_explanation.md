# Лабораторная работа № 7. Методы объектов и контекст вызова — пошаговое описание решения

Этот файл объясняет, что написано в `script.js`, как работает каждая задача и почему реализовано именно так.

---

## Задача 1. Создание товаров

### Что требуется
Создать функцию-конструктор `Product` с полями `id`, `title`, `price`, `category`, `isAvailable` и методами `getInfo`, `changePrice`, `applyDiscount`, `disable`, `enable` с проверкой корректности данных.

### Код (ключевая часть)
```javascript
function Product(id, title, price, category) {
  this.id = id;
  this.title = title;
  this.price = price;
  this.category = category;
  this.isAvailable = true;

  this.getInfo = function () { return "Товар: " + this.title + ...; };
  this.changePrice = function (newPrice) {
    if (typeof newPrice === "number" && newPrice > 0 && !isNaN(newPrice)) {
      this.price = newPrice;
    }
  };
  this.applyDiscount = function (percent) { /* 0..100 */ };
  this.disable = function () { this.isAvailable = false; };
  this.enable  = function () { this.isAvailable = true;  };
}

let product1 = new Product(1, "Ноутбук", 2500, "Электроника");
let product2 = new Product(2, "Мышь", 60, "Аксессуары");
```

### Пошагово как работает
1. `new Product(...)` создаёт объект, в котором `this` — новый экземпляр; конструктор заполняет поля.
2. Каждый метод — это функция-свойство, обращающаяся к данным через `this`.
3. `changePrice` и `applyDiscount` проверяют корректность (число, диапазон) и меняют цену только при успехе.
4. `disable`/`enable` переключают `isAvailable`.

### Почему именно так
- **Функция-конструктор + `new`** даёт независимые объекты с одинаковой структурой (`product2` не меняется при операциях над `product1`).
- **Обращение через `this`** — требование задания и основа контекста вызова.
- **Проверки в методах** защищают от некорректных значений (видно по выводу: цена не меняется при `-100`).

---

## Задача 2. Корзины покупателей

### Что требуется
Создать `ShoppingCart` с собственным массивом `items`, скидкой и методами добавления/удаления/изменения количества, расчёта суммы и формирования описаний.

### Код (ключевая часть)
```javascript
function ShoppingCart(customerName) {
  this.customerName = customerName;
  this.currency = "BYN";
  this.items = [];
  this.discount = 0;

  this.addItem = function (product, quantity) {
    if (!product.isAvailable) return;
    if (typeof quantity !== "number" || quantity <= 0 || !Number.isInteger(quantity)) return;
    let existingItem = this.items.find(function (item) { return item.product.id === product.id; });
    if (existingItem) existingItem.quantity += quantity;
    else this.items.push({ product: {...}, quantity: quantity });
  };
  this.removeItem = function (productId) {
    this.items = this.items.filter(function (item) { return item.product.id !== productId; });
  };
  this.getTotalBeforeDiscount = function () {
    return this.items.reduce(function (sum, item) { return sum + item.product.price * item.quantity; }, 0);
  };
  this.getSummary = function () { return this.items.map(function (item) { ... }); };
}
```

### Пошагово как работает
1. `this.items = []` в конструкторе создаёт **отдельный** массив для каждой корзины.
2. `addItem` не добавляет недоступный товар, проверяет количество, ищет товар через `find`; при наличии увеличивает количество, иначе добавляет копию товара.
3. `removeItem` использует `filter`, `getTotalBeforeDiscount` — `reduce`, `getSummary` — `map` (требования задания).
4. `getTotal` вычитает скидку из суммы.

### Почему именно так
- **Независимость**: каждая корзина имеет свой `items`; `cart2` не зависит от `cart1` (видно в выводе).
- **Копирование товара** при добавлении — исходный объект товара не мутируется.
- **`find/filter/reduce/map`** — явно требуются заданием.

---

## Задача 3. Тарифы доставки

### Что требуется
Создать `DeliveryTariff` с методами `canDeliver`, `calculate` (возвращает `null` при ошибке) и `getInfo`.

### Код (ключевая часть)
```javascript
function DeliveryTariff(title, basePrice, pricePerKilogram, maxWeight) {
  this.title = title; this.basePrice = basePrice;
  this.pricePerKilogram = pricePerKilogram; this.maxWeight = maxWeight;

  this.canDeliver = function (weight) {
    if (typeof weight !== "number" || weight <= 0 || isNaN(weight)) return false;
    return weight <= this.maxWeight;
  };
  this.calculate = function (weight) {
    if (!this.canDeliver(weight)) return null;
    let cost = this.basePrice + this.pricePerKilogram * weight;
    return cost < 0 ? null : cost;
  };
}
```

### Пошагово как работает
1. `canDeliver` проверяет, что вес — положительное число и не превышает `maxWeight`.
2. `calculate` использует `canDeliver` и собственные поля тарифа; при ошибке возвращает `null`.
3. `getInfo` форматирует строку или сообщает о невозможности доставки.

### Почему именно так
- Каждый тариф считает стоимость по **своим** свойствам через `this`.
- **`null` при ошибке** — явное требование; удобно проверять результат.
- В выводе видно: `Курьер` не доставляет 25 кг, `Самовывоз` бесплатен, неверный вес даёт `null`.

---

## Задача 4. Настройки интерфейса

### Что требуется
Объект `interfaceSettings` с геттерами/сеттерами `theme`, `fontSize`, `language`, геттерами `cssClasses`, `summary` и методом `reset()`.

### Код (ключевая часть)
```javascript
const interfaceSettings = {
  _theme: "light", _fontSize: 16, _language: "ru",
  get theme() { return this._theme; },
  set theme(value) {
    let allowed = ["light", "dark"];
    if (allowed.indexOf(value) !== -1) this._theme = value;
  },
  get cssClasses() { return "theme-" + this._theme + ...; },
  reset: function () { this.theme = "light"; this.fontSize = 16; this.language = "ru"; },
};
```

### Пошагово как работает
1. Сеттеры проверяют значение (список допустимых, диапазон, целое число) и меняют только внутреннее поле `_...`.
2. Геттеры возвращают вычисленные значения и вызываются без скобок: `interfaceSettings.summary`.
3. `reset()` устанавливает значения **через сеттеры**, а не напрямую.

### Почему именно так
- **Проверка в сеттерах** — при некорректном значении прежняя настройка сохраняется (видно: `theme = "blue"` не меняет тему).
- **`reset()` через сеттеры** — требование задания, обеспечивает единую валидацию.
- **Геттеры без изменения объекта** — только чтение.

---

## Задача 5. Музыкальный проигрыватель

### Что требуется
Объект `player` с геттером `currentTrack`, геттером/сеттером `volume`, геттером `status` и методами `play`, `pause`, `next`, `previous` с зацикленным переключением.

### Код (ключевая часть)
```javascript
const player = {
  tracks: [ /* 3 трека */ ],
  _currentTrackIndex: 0, _volume: 50, isPlaying: false,
  get currentTrack() { return this.tracks[this._currentTrackIndex]; },
  set volume(value) { if (Number.isInteger(value) && value >= 0 && value <= 100) this._volume = value; },
  next: function () {
    if (this._currentTrackIndex === this.tracks.length - 1) this._currentTrackIndex = 0;
    else this._currentTrackIndex++;
  },
  previous: function () {
    if (this._currentTrackIndex === 0) this._currentTrackIndex = this.tracks.length - 1;
    else this._currentTrackIndex--;
  },
};
```

### Пошагово как работает
1. `currentTrack` — геттер, возвращает трек по текущему индексу.
2. `volume` сеттер принимает только целое `0..100`; иначе игнорирует.
3. `next`/`previous` меняют только индекс, зацикливая переходы; массив `tracks` не меняется.
4. `status` — геттер, собирает строку состояния.

### Почему именно так
- **Зацикливание** реализовано проверкой границ индекса — индекс не выходит за массив.
- **Громкость только через сеттер** — некорректное значение (`150`) не меняет состояние (видно в выводе).
- **`tracks` неизменен** — переключается лишь `_currentTrackIndex`.

---

## Как запустить и проверить

### Способ 1. Через Node.js (консоль)
1. Проверьте Node.js: `node -v`.
2. Перейдите в папку: `cd "G:\2 курс\3 сем сяп\7 лаба"`.
3. Запустите: `node script.js`.
4. Ожидаемый вывод (фрагменты):
   ```
   === Задача 1 ===
   Товар: Ноутбук (id: 1), ... цена: 2500 BYN, доступен: да
   После скидки 10%: ... цена: 2250 BYN ...
   ...
   === Задача 2 ===
   Корзина Анны: [ 'Смартфон x 1 = 1200 BYN', 'Наушники x 3 = 450 BYN' ]
   Сумма без скидки: 1650
   Сумма со скидкой: 1485
   ...
   === Задача 3 ===
   Тариф "Курьер": вес 3 кг, стоимость 16 BYN
   Тариф "Курьер": доставка невозможна (вес 25 кг)
   ...
   === Задача 4 ===
   Тема: light, размер шрифта: 16, язык: ru
   ...
   === Задача 5 ===
   Пауза: Midnight City - M83, громкость: 50
   Играет: Midnight City - M83, громкость: 75
   ...
   ```

### Способ 2. Через браузер (HTML)
Все задачи работают в Node.js и не требуют DOM. При желании откройте `index.html`, подключающий `script.js`, — вывод появится в консоли браузера (F12 → Console).