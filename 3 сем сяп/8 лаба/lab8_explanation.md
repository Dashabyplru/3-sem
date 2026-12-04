# Лабораторная работа № 8. ООП — пошаговое описание решения

Этот файл объясняет, что написано в `script.js`, как работает каждый класс и почему реализовано именно так.

---

## Класс MediaContent (базовый)

### Что требуется
Базовый класс медиаконтента: идентификатор, название, длительность, путь к аудиофайлу, доступность; геттер `formattedDuration`, геттер/сеттер `isAvailable`, метод `getInfo()`, статический счётчик и `getCreatedCount()`.

### Код (ключевая часть)
```javascript
class MediaContent {
  static #createdCount = 0;

  constructor(id, title, duration, audioPath, isAvailable = true) {
    if (typeof title !== "string" || title.trim() === "") throw new Error("Название не должно быть пустым");
    if (typeof duration !== "number" || duration <= 0) throw new Error("Продолжительность должна быть положительным числом");
    this.id = id; this.title = title.trim(); this.duration = duration;
    this.audioPath = audioPath; this._isAvailable = Boolean(isAvailable);
    MediaContent.#createdCount++;
  }

  get formattedDuration() { /* mm:ss */ }
  get isAvailable() { return this._isAvailable; }
  set isAvailable(value) { this._isAvailable = Boolean(value); }
  getInfo() { return `Медиаконтент: ${this.title}, ${this.formattedDuration}`; }
  static getCreatedCount() { return MediaContent.#createdCount; }
}
```

### Пошагово как работает
1. `static #createdCount` — приватное статическое поле, общий счётчик для всех объектов.
2. Конструктор валидирует `title` и `duration` (выбрасывает `Error` при ошибке) и увеличивает счётчик.
3. `formattedDuration` — геттер, форматирует секунды в `мм:сс`.
4. `isAvailable` — пара геттер/сеттер над приватным `_isAvailable`.

### Почему именно так
- **Проверка в конструкторе** гарантирует корректность объекта с момента создания (видно в блоке 8: пустое имя и отрицательная длительность дают ошибку).
- **Приватное статическое поле `#createdCount`** недоступно извне, меняется только внутри класса.
- **Геттер/сеттер** контролируют доступ к доступности.

---

## Классы Track и PodcastEpisode (наследование)

### Что требуется
Два класса, наследующих `MediaContent`, с дополнительными полями и переопределённым `getInfo()`.

### Код (ключевая часть)
```javascript
class Track extends MediaContent {
  constructor(id, title, duration, audioPath, isAvailable, artist, album, genre) {
    super(id, title, duration, audioPath, isAvailable);
    this.artist = artist; this.album = album; this.genre = genre;
  }
  getInfo() { return `Композиция: ${this.title} — ${this.artist}, ${this.formattedDuration}`; }
}

class PodcastEpisode extends MediaContent {
  constructor(...) { super(...); this.author = ...; this.podcastName = ...; this.episodeNumber = ...; }
  getInfo() { return `Подкаст: ${this.podcastName}, выпуск ${this.episodeNumber} — ${this.title}`; }
}
```

### Пошагово как работает
1. `extends` подключает родителя; `super(...)` вызывает его конструктор (обязательно до `this`).
2. Дочерний конструктор добавляет свои поля.
3. `getInfo()` переопределён в каждом классе — своя строка.

### Почему именно так
- **`super()`** инициализирует унаследованные поля и проверки.
- **Переопределение `getInfo()`** даёт разный результат для разных типов.
- Наследование убирает дублирование общей логики.

---

## Класс Playlist

### Что требуется
Плейлист с приватным массивом, методами `addItem`, `removeItem`, `findItem`, `hasItem`, `clear`, `getTotalDuration`, геттерами `items` (копия) и `itemsCount`.

### Код (ключевая часть)
```javascript
class Playlist {
  #items = [];
  addItem(item) {
    if (!(item instanceof MediaContent)) { console.log("Ошибка..."); return false; }
    if (this.hasItem(item.id)) { console.log("...уже есть..."); return false; }
    this.#items.push(item); return true;
  }
  get items() { return [...this.#items]; }
}
```

### Пошагово как работает
1. `#items` — приватный массив, недоступный снаружи.
2. `addItem` проверяет `instanceof MediaContent` и отсутствие дубликата по `id`.
3. `get items` возвращает **копию** `[...this.#items]`, поэтому внешний код не может изменить внутренний массив (демонстрация в блоке 5: `copy.pop()` не влияет на оригинал).

### Почему именно так
- **`instanceof`** — проверка типа (требование задания).
- **Копия в `items`** защищает инкапсуляцию.
- **Запрет дубликатов** через `hasItem`.

---

## Класс Player

### Что требуется
Проигрыватель с приватными списком, индексом, громкостью, статусом; геттеры `currentItem`, `status`, геттер/сеттер `volume`, методы `loadPlaylist`, `play`, `pause`, `next`, `previous`.

### Код (ключевая часть)
```javascript
class Player {
  #items = []; #currentIndex = -1; #volume = 50; #status = "stopped";
  set volume(value) {
    if (!Number.isInteger(value) || value < 0 || value > 100) { console.log("..."); return; }
    this.#volume = value;
  }
  next() { if (this.#currentIndex < this.#items.length - 1) { this.#currentIndex++; this.#status = "stopped"; } }
}
```

### Пошагово как работает
1. Все поля приватные (`#`), меняются только через методы.
2. `volume` сеттер принимает только целое `0..100` (в выводе `120` и `25.5` отклоняются).
3. `next`/`previous` меняют индекс в пределах массива; `play`/`pause` меняют статус.

### Почему именно так
- **Приватные поля** — полная инкапсуляция состояния.
- **Валидация громкости** в сеттере — требование задания.
- Методы только меняют состояние и пишут в консоль (аудио пока не воспроизводится).

---

## Проверка полиморфизма

### Код
```javascript
const mixedContent = [track1, ..., podcast1, podcast2];
mixedContent.forEach((item) => console.log(item.getInfo()));
```

### Почему именно так
Общий массив содержит объекты разных классов; вызов `getInfo()` без проверки типа выполняет «свою» реализацию каждого класса — это и есть полиморфизм.

---

## Как запустить и проверить

### Способ 1. Через Node.js (консоль)
1. Проверьте Node.js: `node -v`.
2. Перейдите в папку: `cd "G:\2 курс\3 сем сяп\8 лаба"`.
3. Запустите: `node script.js`.
4. Ожидаемый вывод (фрагменты):
   ```
   === 1. Создание объектов через new ===
   Создано объектов MediaContent (статический счётчик): 7
   === 2. ... ===
   Царица: 03:25
   === 3. ... ===
   Композиция: Царица — Анна Асти, 03:25
   Подкаст: Web Inside, выпуск 12 — Как работает браузер
   ...
   === 8. Демонстрация проверки данных ===
   Ошибка при создании: Название не должно быть пустым
   Ошибка при создании: Продолжительность должна быть положительным числом
   ```

### Способ 2. Через браузер (HTML)
Все классы работают в Node.js и не требуют DOM. При желании откройте `index.html`, подключающий `script.js`, — вывод появится в консоли браузера (F12 → Console).