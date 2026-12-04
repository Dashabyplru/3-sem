class MediaContent {
    static #createdCount = 0;

    constructor(id, title, duration, audioPath, isAvailable = true) {
        if (typeof title !== "string" || title.trim() === "") {
            throw new Error("Название не должно быть пустым");
        }
        if (typeof duration !== "number" || duration <= 0) {
            throw new Error("Продолжительность должна быть положительным числом");
        }

        this.id = id;
        this.title = title.trim();
        this.duration = duration;
        this.audioPath = audioPath;
        this._isAvailable = Boolean(isAvailable);

        MediaContent.#createdCount++;
    }

    get formattedDuration() {
        const minutes = Math.floor(this.duration / 60);
        const seconds = this.duration % 60;
        return `${String(minutes).padStart(2, "0")}:${String(seconds).padStart(2, "0")}`;
    }

    get isAvailable() {
        return this._isAvailable;
    }

    set isAvailable(value) {
        this._isAvailable = Boolean(value);
    }

    getInfo() {
        return `Медиаконтент: ${this.title}, ${this.formattedDuration}`;
    }

    static getCreatedCount() {
        return MediaContent.#createdCount;
    }
}

class Track extends MediaContent {
    constructor(id, title, duration, audioPath, isAvailable, artist, album, genre) {
        super(id, title, duration, audioPath, isAvailable);
        this.artist = artist;
        this.album = album;
        this.genre = genre;
    }

    getInfo() {
        return `Композиция: ${this.title} — ${this.artist}, ${this.formattedDuration}`;
    }
}

class PodcastEpisode extends MediaContent {
    constructor(id, title, duration, audioPath, isAvailable, author, podcastName, episodeNumber) {
        super(id, title, duration, audioPath, isAvailable);
        this.author = author;
        this.podcastName = podcastName;
        this.episodeNumber = episodeNumber;
    }

    getInfo() {
        return `Подкаст: ${this.podcastName}, выпуск ${this.episodeNumber} — ${this.title}`;
    }
}

class Playlist {
    #items = [];

    constructor(id, title) {
        this.id = id;
        this.title = title;
    }

    addItem(item) {
        if (!(item instanceof MediaContent)) {
            console.log(`Ошибка: в плейлист можно добавлять только объекты MediaContent.`);
            return false;
        }
        if (this.hasItem(item.id)) {
            console.log(`Элемент с id=${item.id} уже есть в плейлисте "${this.title}".`);
            return false;
        }
        this.#items.push(item);
        console.log(`Добавлено в плейлист "${this.title}": ${item.getInfo()}`);
        return true;
    }

    removeItem(id) {
        const index = this.#items.findIndex((item) => item.id === id);
        if (index === -1) {
            console.log(`Элемент с id=${id} не найден в плейлисте "${this.title}".`);
            return false;
        }
        const [removed] = this.#items.splice(index, 1);
        console.log(`Удалено из плейлиста "${this.title}": ${removed.getInfo()}`);
        return true;
    }

    findItem(id) {
        return this.#items.find((item) => item.id === id) || null;
    }

    hasItem(id) {
        return this.#items.some((item) => item.id === id);
    }

    clear() {
        this.#items = [];
        console.log(`Плейлист "${this.title}" очищен.`);
    }

    getTotalDuration() {
        return this.#items.reduce((sum, item) => sum + item.duration, 0);
    }

    get items() {
        return [...this.#items];
    }

    get itemsCount() {
        return this.#items.length;
    }
}

class Player {
    #items = [];
    #currentIndex = -1;
    #volume = 50;
    #status = "stopped";

    get currentItem() {
        if (this.#currentIndex < 0 || this.#currentIndex >= this.#items.length) {
            return null;
        }
        return this.#items[this.#currentIndex];
    }

    get status() {
        return this.#status;
    }

    get volume() {
        return this.#volume;
    }

    set volume(value) {
        if (!Number.isInteger(value) || value < 0 || value > 100) {
            console.log("Громкость должна быть целым числом от 0 до 100.");
            return;
        }
        this.#volume = value;
        console.log(`Громкость установлена: ${this.#volume}`);
    }

    loadPlaylist(playlist) {
        this.#items = playlist.items;
        this.#currentIndex = this.#items.length > 0 ? 0 : -1;
        this.#status = "stopped";
        console.log(
            `Загружен плейлист "${playlist.title}". Элементов: ${this.#items.length}`
        );
    }

    play() {
        if (!this.currentItem) {
            console.log("Нет загруженного контента для воспроизведения.");
            return;
        }
        if (!this.currentItem.isAvailable) {
            console.log(`Контент недоступен: ${this.currentItem.getInfo()}`);
            this.#status = "stopped";
            return;
        }
        this.#status = "playing";
        console.log(`Воспроизведение: ${this.currentItem.getInfo()}`);
    }

    pause() {
        if (this.#status !== "playing") {
            console.log("Нечего ставить на паузу.");
            return;
        }
        this.#status = "paused";
        console.log(`Пауза: ${this.currentItem.getInfo()}`);
    }

    next() {
        if (this.#items.length === 0) {
            console.log("Плейлист пуст.");
            return;
        }
        if (this.#currentIndex < this.#items.length - 1) {
            this.#currentIndex++;
            this.#status = "stopped";
            console.log(`Переключение на следующий: ${this.currentItem.getInfo()}`);
        } else {
            console.log("Это последний элемент в списке.");
        }
    }

    previous() {
        if (this.#items.length === 0) {
            console.log("Плейлист пуст.");
            return;
        }
        if (this.#currentIndex > 0) {
            this.#currentIndex--;
            this.#status = "stopped";
            console.log(`Переключение на предыдущий: ${this.currentItem.getInfo()}`);
        } else {
            console.log("Это первый элемент в списке.");
        }
    }
}

console.log("=== 1. Создание объектов через new ===");
const track1 = new Track(1, "Царица", 205, "/audio/tsaritsa.mp3", true, "Анна Асти", "Царица", "Поп");
const track2 = new Track(2, "Высшие силы", 198, "/audio/vyshie.mp3", true, "Анна Асти", "Феникс", "Поп");
const track3 = new Track(3, "Плачу на техно", 242, "/audio/plachu.mp3", true, "Анна Асти", "Феникс", "Техно");
const track4 = new Track(4, "Феникс", 176, "/audio/feniks.mp3", true, "Анна Асти", "Феникс", "Поп");
const track5 = new Track(5, "Царица (ремикс)", 221, "/audio/tsaritsa-remix.mp3", true, "Анна Асти", "Царица", "Поп");

const podcast1 = new PodcastEpisode(101, "Как работает браузер", 1834, "/audio/web-inside-12.mp3", true, "Илья Петров", "Web Inside", 12);
const podcast2 = new PodcastEpisode(102, "Что такое замыкания в JS", 2140, "/audio/js-talk-7.mp3", true, "Анна Смирнова", "JS Talk", 7);

console.log(`Создано объектов MediaContent (статический счётчик): ${MediaContent.getCreatedCount()}`);

console.log("\n=== 2. Геттер formattedDuration и проверка доступности ===");
console.log(`${track1.title}: ${track1.formattedDuration}`);
console.log(`${track1.title} доступен: ${track1.isAvailable}`);
track1.isAvailable = false;
console.log(`После изменения доступности: ${track1.isAvailable}`);
track1.isAvailable = true;

console.log("\n=== 3. Переопределение методов getInfo() ===");
console.log(track1.getInfo());
console.log(podcast1.getInfo());

console.log("\n=== 4. Проверка полиморфизма (общий массив Track и PodcastEpisode) ===");
const mixedContent = [track1, track2, track3, track4, track5, podcast1, podcast2];
mixedContent.forEach((item) => {
    console.log(item.getInfo());
});

console.log("\n=== 5. Работа с плейлистами ===");
const playlist1 = new Playlist(1, "Мой микс");
const playlist2 = new Playlist(2, "Подкасты и электроника");
const player = new Player();

playlist1.addItem(track1);
playlist1.addItem(track2);
playlist1.addItem(track3);
playlist1.addItem(podcast1);
playlist1.addItem(track1);

playlist2.addItem(track4);
playlist2.addItem(track5);
playlist2.addItem(podcast2);
playlist2.addItem("не медиаконтент");

console.log(`\nПлейлист "${playlist1.title}", элементов: ${playlist1.itemsCount}`);
console.log(`Общая длительность: ${playlist1.getTotalDuration()} сек.`);

const found = playlist1.findItem(3);
console.log(`Поиск id=3: ${found ? found.getInfo() : "не найден"}`);
console.log(`Есть ли id=999: ${playlist1.hasItem(999)}`);

playlist1.removeItem(2);
console.log(`После удаления элементов: ${playlist1.itemsCount}`);

console.log("\nПроверка геттера items (возвращает копию массива):");
const copy = playlist1.items;
copy.pop();
console.log(`Длина копии после pop(): ${copy.length}`);
console.log(`Длина оригинала в плейлисте: ${playlist1.itemsCount}`);

console.log("\n=== 6. Работа проигрывателя ===");
player.loadPlaylist(playlist2);
console.log(`Статус: ${player.status}`);
console.log(`Текущий элемент: ${player.currentItem ? player.currentItem.getInfo() : "нет"}`);

player.volume = 75;
player.volume = 120;
player.volume = 25.5;
console.log(`Текущая громкость: ${player.volume}`);

player.play();
player.pause();
player.play();
player.next();
player.play();
player.next();
player.play();
player.previous();
player.play();

console.log("\n=== 7. Очистка плейлиста ===");
playlist1.clear();
console.log(`Элементов после очистки: ${playlist1.itemsCount}`);

console.log("\n=== 8. Демонстрация проверки данных ===");
try {
    new Track(99, "   ", 100, "/bad.mp3", true, "Test", "Test", "Test");
} catch (error) {
    console.log(`Ошибка при создании: ${error.message}`);
}

try {
    new Track(100, "Bad Duration", -5, "/bad.mp3", true, "Test", "Test", "Test");
} catch (error) {
    console.log(`Ошибка при создании: ${error.message}`);
}
