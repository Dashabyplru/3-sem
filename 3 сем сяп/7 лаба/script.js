// Лабораторная работа №7. Методы объектов и контекст вызова

// Задача 1. Создание товаров
function Product(id, title, price, category) {
  this.id = id;
  this.title = title;
  this.price = price;
  this.category = category;
  this.isAvailable = true;

  this.getInfo = function () {
    return (
      "Товар: " +
      this.title +
      " (id: " +
      this.id +
      "), категория: " +
      this.category +
      ", цена: " +
      this.price +
      " BYN, доступен: " +
      (this.isAvailable ? "да" : "нет")
    );
  };

  this.changePrice = function (newPrice) {
    if (typeof newPrice === "number" && newPrice > 0 && !isNaN(newPrice)) {
      this.price = newPrice;
    }
  };

  this.applyDiscount = function (percent) {
    if (
      typeof percent === "number" &&
      percent >= 0 &&
      percent <= 100 &&
      !isNaN(percent)
    ) {
      this.price = this.price - (this.price * percent) / 100;
    }
  };

  this.disable = function () {
    this.isAvailable = false;
  };

  this.enable = function () {
    this.isAvailable = true;
  };
}

// Проверка задачи 1
let product1 = new Product(1, "Ноутбук", 2500, "Электроника");
let product2 = new Product(2, "Мышь", 60, "Аксессуары");

console.log("=== Задача 1 ===");
console.log(product1.getInfo());
product1.applyDiscount(10);
console.log("После скидки 10%:", product1.getInfo());
product1.changePrice(2300);
console.log("После смены цены:", product1.getInfo());
product1.disable();
console.log("После disable:", product1.getInfo());
product1.changePrice(-100); // некорректно, цена не изменится
console.log("После некорректной цены:", product1.getInfo());
console.log("Товар 2 не изменился:", product2.getInfo());

// Задача 2. Корзины покупателей
function ShoppingCart(customerName) {
  this.customerName = customerName;
  this.currency = "BYN";
  this.items = [];
  this.discount = 0;

  this.addItem = function (product, quantity) {
    if (!product.isAvailable) {
      return;
    }
    if (typeof quantity !== "number" || quantity <= 0 || !Number.isInteger(quantity)) {
      return;
    }

    let existingItem = this.items.find(function (item) {
      return item.product.id === product.id;
    });

    if (existingItem) {
      existingItem.quantity += quantity;
    } else {
      this.items.push({
        product: {
          id: product.id,
          title: product.title,
          price: product.price,
          category: product.category,
          isAvailable: product.isAvailable,
        },
        quantity: quantity,
      });
    }
  };

  this.removeItem = function (productId) {
    this.items = this.items.filter(function (item) {
      return item.product.id !== productId;
    });
  };

  this.changeQuantity = function (productId, quantity) {
    if (typeof quantity !== "number" || quantity <= 0 || !Number.isInteger(quantity)) {
      return;
    }

    let existingItem = this.items.find(function (item) {
      return item.product.id === productId;
    });

    if (existingItem) {
      existingItem.quantity = quantity;
    }
  };

  this.setDiscount = function (percent) {
    if (
      typeof percent === "number" &&
      percent >= 0 &&
      percent <= 100 &&
      !isNaN(percent)
    ) {
      this.discount = percent;
    }
  };

  this.getTotalBeforeDiscount = function () {
    return this.items.reduce(function (sum, item) {
      return sum + item.product.price * item.quantity;
    }, 0);
  };

  this.getTotal = function () {
    let total = this.getTotalBeforeDiscount();
    return total - (total * this.discount) / 100;
  };

  this.getSummary = function () {
    return this.items.map(function (item) {
      return (
        item.product.title +
        " x " +
        item.quantity +
        " = " +
        item.product.price * item.quantity +
        " BYN"
      );
    });
  };
}

// Проверка задачи 2
let phone = new Product(3, "Смартфон", 1200, "Электроника");
let headphones = new Product(4, "Наушники", 150, "Аксессуары");
let oldPhone = new Product(5, "Старый телефон", 300, "Электроника");
oldPhone.disable();

let cart1 = new ShoppingCart("Анна");
let cart2 = new ShoppingCart("Иван");

cart1.addItem(phone, 1);
cart1.addItem(headphones, 2);
cart1.addItem(headphones, 1); // увеличит количество
cart1.addItem(oldPhone, 1); // недоступный, не добавится
cart1.setDiscount(10);

cart2.addItem(phone, 2);

console.log("\n=== Задача 2 ===");
console.log("Корзина Анны:", cart1.getSummary());
console.log("Сумма без скидки:", cart1.getTotalBeforeDiscount());
console.log("Сумма со скидкой:", cart1.getTotal());
console.log("Корзина Ивана (независима):", cart2.getSummary());
cart1.changeQuantity(4, 5);
console.log("После изменения количества:", cart1.getSummary());
cart1.removeItem(3);
console.log("После удаления смартфона:", cart1.getSummary());

// Задача 3. Тарифы доставки
function DeliveryTariff(title, basePrice, pricePerKilogram, maxWeight) {
  this.title = title;
  this.basePrice = basePrice;
  this.pricePerKilogram = pricePerKilogram;
  this.maxWeight = maxWeight;

  this.canDeliver = function (weight) {
    if (typeof weight !== "number" || weight <= 0 || isNaN(weight)) {
      return false;
    }
    return weight <= this.maxWeight;
  };

  this.calculate = function (weight) {
    if (!this.canDeliver(weight)) {
      return null;
    }

    let cost = this.basePrice + this.pricePerKilogram * weight;
    if (cost < 0) {
      return null;
    }
    return cost;
  };

  this.getInfo = function (weight) {
    let cost = this.calculate(weight);
    if (cost === null) {
      return (
        "Тариф \"" +
        this.title +
        "\": доставка невозможна (вес " +
        weight +
        " кг)"
      );
    }
    return (
      "Тариф \"" +
      this.title +
      "\": вес " +
      weight +
      " кг, стоимость " +
      cost +
      " BYN"
    );
  };
}

// Проверка задачи 3
let courier = new DeliveryTariff("Курьер", 10, 2, 20);
let pickup = new DeliveryTariff("Самовывоз", 0, 0, 100);
let express = new DeliveryTariff("Экспресс", 15, 5, 5);

console.log("\n=== Задача 3 ===");
console.log(courier.getInfo(3));
console.log(courier.getInfo(25));
console.log(pickup.getInfo(10));
console.log(express.getInfo(4));
console.log("Расчёт при неверном весе:", express.calculate(-2));

// Задача 4. Настройки интерфейса
const interfaceSettings = {
  _theme: "light",
  _fontSize: 16,
  _language: "ru",

  get theme() {
    return this._theme;
  },
  set theme(value) {
    let allowed = ["light", "dark"];
    if (allowed.indexOf(value) !== -1) {
      this._theme = value;
    }
  },

  get fontSize() {
    return this._fontSize;
  },
  set fontSize(value) {
    if (typeof value === "number" && value >= 10 && value <= 30 && Number.isInteger(value)) {
      this._fontSize = value;
    }
  },

  get language() {
    return this._language;
  },
  set language(value) {
    let allowed = ["ru", "en", "by"];
    if (allowed.indexOf(value) !== -1) {
      this._language = value;
    }
  },

  get cssClasses() {
    return "theme-" + this._theme + " font-" + this._fontSize + " lang-" + this._language;
  },

  get summary() {
    return (
      "Тема: " +
      this._theme +
      ", размер шрифта: " +
      this._fontSize +
      ", язык: " +
      this._language
    );
  },

  reset: function () {
    this.theme = "light";
    this.fontSize = 16;
    this.language = "ru";
  },
};

// Проверка задачи 4
console.log("\n=== Задача 4 ===");
console.log(interfaceSettings.summary);
interfaceSettings.theme = "dark";
interfaceSettings.fontSize = 18;
interfaceSettings.language = "en";
console.log("После изменений:", interfaceSettings.summary);
console.log("CSS классы:", interfaceSettings.cssClasses);
interfaceSettings.theme = "blue"; // некорректно
interfaceSettings.fontSize = 100; // некорректно
console.log("После некорректных значений:", interfaceSettings.summary);
interfaceSettings.reset();
console.log("После reset:", interfaceSettings.summary);

// Задача 5. Музыкальный проигрыватель
const player = {
  tracks: [
    {
      id: 1,
      title: "Midnight City",
      artist: "M83",
    },
    {
      id: 2,
      title: "Instant Crush",
      artist: "Daft Punk",
    },
    {
      id: 3,
      title: "Intro",
      artist: "The xx",
    },
  ],
  _currentTrackIndex: 0,
  _volume: 50,
  isPlaying: false,

  get currentTrack() {
    return this.tracks[this._currentTrackIndex];
  },

  get volume() {
    return this._volume;
  },
  set volume(value) {
    if (typeof value === "number" && Number.isInteger(value) && value >= 0 && value <= 100) {
      this._volume = value;
    }
  },

  get status() {
    let track = this.currentTrack;
    let state = this.isPlaying ? "Играет" : "Пауза";
    return (
      state +
      ": " +
      track.title +
      " - " +
      track.artist +
      ", громкость: " +
      this._volume
    );
  },

  play: function () {
    this.isPlaying = true;
  },

  pause: function () {
    this.isPlaying = false;
  },

  next: function () {
    if (this._currentTrackIndex === this.tracks.length - 1) {
      this._currentTrackIndex = 0;
    } else {
      this._currentTrackIndex++;
    }
  },

  previous: function () {
    if (this._currentTrackIndex === 0) {
      this._currentTrackIndex = this.tracks.length - 1;
    } else {
      this._currentTrackIndex--;
    }
  },
};

// Проверка задачи 5
console.log("\n=== Задача 5 ===");
console.log(player.status);
player.play();
player.volume = 75;
console.log(player.status);
player.next();
console.log("Следующий трек:", player.status);
player.next();
console.log("Следующий трек:", player.status);
player.next(); // должен вернуться к первой
console.log("После перехода с последней на первую:", player.status);
player.previous(); // должен перейти к последней
console.log("После перехода с первой на последнюю:", player.status);
player.volume = 150; // некорректно
console.log("После некорректной громкости:", player.status);
player.pause();
console.log(player.status);
