// Лабораторная работа № 10. События
// Интерактивный каталог и проигрыватель. Воспроизведение имитируется таймером.

// ---------- Классы (из ЛР №8, расширены для ЛР №10) ----------

class MediaContent {
    constructor(id, title, duration, cover) {
        this.id = id;
        this.title = title;
        this.duration = duration;
        this.cover = cover || null;
    }

    get formattedDuration() {
        const m = Math.floor(this.duration / 60);
        const s = this.duration % 60;
        return `${String(m).padStart(2, "0")}:${String(s).padStart(2, "0")}`;
    }
}

class Track extends MediaContent {
    constructor(id, title, duration, artist, album, genre, cover) {
        super(id, title, duration, cover);
        this.artist = artist;
        this.album = album;
        this.genre = genre;
    }
}

// ---------- Данные каталога (исходный массив менять нельзя) ----------

const catalog = [
    new Track(1, "Царица", 205, "Анна Асти", "Царица", "Поп", "../image/queen.jpg"),
    new Track(2, "Высшие силы", 198, "Анна Асти", "Феникс", "Поп", "../image/vyshiesily.jpg"),
    new Track(3, "Плачу на техно", 242, "Анна Асти", "Феникс", "Техно", "../image/plachynatechno.jpg"),
    new Track(4, "Феникс", 176, "Анна Асти", "Феникс", "Поп", "../image/feniks.jpg"),
    new Track(5, "Полярная", 233, "IOWA", "Полярная", "Поп", null),
    new Track(6, "Электрика", 260, "Сплин", "Резонанс", "Рок", "../image/feniks.jpg"),
];

// ---------- Плейлист ----------

class Playlist {
    #items = [];

    constructor(id, title) {
        this.id = id;
        this.title = title;
    }

    addItem(item) {
        if (this.hasItem(item.id)) return false;
        this.#items.push(item);
        return true;
    }

    removeItem(id) {
        const index = this.#items.findIndex((item) => item.id === id);
        if (index === -1) return false;
        this.#items.splice(index, 1);
        return true;
    }

    hasItem(id) {
        return this.#items.some((item) => item.id === id);
    }

    get items() {
        return [...this.#items];
    }

    get itemsCount() {
        return this.#items.length;
    }

    getTotalDuration() {
        return this.#items.reduce((sum, item) => sum + item.duration, 0);
    }
}

const playlist = new Playlist(1, "Мой плейлист");

// ---------- Проигрыватель с имитацией воспроизведения ----------

class Player {
    #items = [];
    #currentIndex = -1;
    #volume = 50;
    #status = "stopped"; // stopped | playing | paused
    #position = 0;       // текущая позиция в секундах
    #timer = null;       // идентификатор единственного таймера

    // Колбэк обновления интерфейса (задаётся извне)
    onUpdate = null;

    get currentItem() {
        if (this.#currentIndex < 0 || this.#currentIndex >= this.#items.length) {
            return null;
        }
        return this.#items[this.#currentIndex];
    }

    get status() {
        return this.#status;
    }

    get position() {
        return this.#position;
    }

    get volume() {
        return this.#volume;
    }

    set volume(value) {
        if (!Number.isInteger(value) || value < 0 || value > 100) {
            return; // некорректное значение игнорируется
        }
        this.#volume = value;
        if (this.onUpdate) this.onUpdate();
    }

    // Загрузка списка композиций (например, всего каталога)
    loadTracks(items) {
        this.#stopTimer();
        this.#items = items;
        this.#currentIndex = items.length > 0 ? 0 : -1;
        this.#position = 0;
        this.#status = "stopped";
        if (this.onUpdate) this.onUpdate();
    }

    // Воспроизведение конкретной композиции по идентификатору
    playById(id) {
        const index = this.#items.findIndex((item) => item.id === id);
        if (index === -1) return;
        this.#currentIndex = index;
        this.#position = 0;
        this.play();
    }

    play() {
        if (!this.currentItem) return;
        this.#status = "playing";
        this.#startTimer();
        if (this.onUpdate) this.onUpdate();
    }

    pause() {
        if (this.#status !== "playing") return;
        this.#status = "paused";
        this.#stopTimer();
        if (this.onUpdate) this.onUpdate();
    }

    // Переключение на следующую (по кругу)
    next() {
        if (this.#items.length === 0) return;
        this.#currentIndex = (this.#currentIndex + 1) % this.#items.length;
        this.#position = 0;
        // если играло — продолжаем играть с начала новой композиции
        if (this.#status === "playing") {
            this.#startTimer();
        }
        if (this.onUpdate) this.onUpdate();
    }

    // Переключение на предыдущую (по кругу)
    previous() {
        if (this.#items.length === 0) return;
        this.#currentIndex = (this.#currentIndex - 1 + this.#items.length) % this.#items.length;
        this.#position = 0;
        if (this.#status === "playing") {
            this.#startTimer();
        }
        if (this.onUpdate) this.onUpdate();
    }

    // Запуск единственного таймера (сначала останавливаем прежний)
    #startTimer() {
        this.#stopTimer();
        this.#timer = setInterval(() => this.#tick(), 1000);
    }

    #stopTimer() {
        if (this.#timer !== null) {
            clearInterval(this.#timer);
            this.#timer = null;
        }
    }

    // Один «тик» таймера — секунда воспроизведения
    #tick() {
        const track = this.currentItem;
        if (!track) {
            this.#stopTimer();
            return;
        }
        this.#position++;
        if (this.#position >= track.duration) {
            // композиция закончилась: следующая, сброс позиции, продолжаем
            this.#position = 0;
            this.#currentIndex = (this.#currentIndex + 1) % this.#items.length;
        }
        if (this.onUpdate) this.onUpdate();
    }
}

// ---------- Состояние фильтрации/поиска/сортировки ----------

const state = {
    searchQuery: "",
    genre: "",
    sortBy: "none", // none | title | duration
};

const player = new Player();
player.loadTracks(catalog);

// ---------- Вспомогательные функции ----------

function formatDuration(sec) {
    const m = Math.floor(sec / 60);
    const s = sec % 60;
    return `${String(m).padStart(2, "0")}:${String(s).padStart(2, "0")}`;
}

// Применение поиска, фильтра и сортировки. Возвращает НОВЫЙ массив,
// исходный catalog не изменяется (sort вызывается на копии, полученной из filter).
function getVisibleTracks() {
    let result = catalog.filter((track) => {
        const bySearch =
            state.searchQuery === "" ||
            track.title.toLowerCase().includes(state.searchQuery) ||
            track.artist.toLowerCase().includes(state.searchQuery);
        const byGenre = state.genre === "" || track.genre === state.genre;
        return bySearch && byGenre;
    });

    if (state.sortBy === "title") {
        result = result.sort((a, b) => a.title.localeCompare(b.title, "ru"));
    } else if (state.sortBy === "duration") {
        result = result.sort((a, b) => a.duration - b.duration);
    }
    return result;
}

// ---------- Рендер каталога ----------

function createTrackCard(track) {
    const card = document.createElement("div");
    card.className = "track-card";
    card.dataset.trackId = track.id;
    card.dataset.action = "track";

    const cover = document.createElement("div");
    cover.className = "cover";
    if (track.cover) {
        const img = document.createElement("img");
        img.src = track.cover;
        img.alt = "Обложка";
        cover.appendChild(img);
    } else {
        cover.textContent = "Нет обложки";
    }
    card.appendChild(cover);

    const info = document.createElement("div");
    info.className = "track-info";

    const title = document.createElement("h3");
    title.textContent = track.title;
    info.appendChild(title);

    const artist = document.createElement("p");
    artist.textContent = `Исполнитель: ${track.artist}`;
    info.appendChild(artist);

    const album = document.createElement("p");
    album.textContent = `Альбом: ${track.album ? track.album : "не указан"}`;
    info.appendChild(album);

    const genre = document.createElement("p");
    genre.textContent = `Жанр: ${track.genre} · ${track.formattedDuration}`;
    info.appendChild(genre);

    card.appendChild(info);

    const actions = document.createElement("div");
    actions.className = "actions";

    const playBtn = document.createElement("button");
    playBtn.textContent = "Воспроизвести";
    playBtn.dataset.action = "play";
    actions.appendChild(playBtn);

    const addBtn = document.createElement("button");
    addBtn.className = "ghost";
    addBtn.textContent = playlist.hasItem(track.id) ? "В плейлисте" : "Добавить";
    addBtn.dataset.action = "add";
    actions.appendChild(addBtn);

    card.appendChild(actions);
    return card;
}

function renderCatalog() {
    const container = document.getElementById("catalog");
    container.textContent = "";

    const tracks = getVisibleTracks();
    if (tracks.length === 0) {
        const empty = document.createElement("p");
        empty.className = "empty";
        empty.textContent = "Ничего не найдено";
        container.appendChild(empty);
        document.getElementById("catalogCount").textContent = "Композиций: 0";
        return;
    }

    const fragment = document.createDocumentFragment();
    tracks.forEach((track) => fragment.appendChild(createTrackCard(track)));
    container.appendChild(fragment);
    document.getElementById("catalogCount").textContent = `Композиций: ${tracks.length}`;
}

// ---------- Рендер плейлиста ----------

function renderPlaylist() {
    const container = document.getElementById("playlist");
    container.textContent = "";

    const items = playlist.items;
    if (items.length === 0) {
        const empty = document.createElement("p");
        empty.className = "empty";
        empty.textContent = "В плейлисте пока нет композиций";
        container.appendChild(empty);
        document.getElementById("playlistInfo").textContent =
            "Элементов: 0, общая длительность: 00:00";
        return;
    }

    items.forEach((track, i) => {
        const row = document.createElement("div");
        row.className = "playlist-item";
        row.dataset.trackId = track.id;

        const num = document.createElement("span");
        num.className = "num";
        num.textContent = `${i + 1}.`;
        row.appendChild(num);

        const title = document.createElement("span");
        title.className = "title";
        title.textContent = track.title;
        row.appendChild(title);

        const meta = document.createElement("span");
        meta.className = "meta";
        meta.textContent = `${track.artist} · ${track.formattedDuration}`;
        row.appendChild(meta);

        const del = document.createElement("button");
        del.textContent = "✕";
        del.title = "Удалить из плейлиста";
        del.dataset.action = "remove";
        del.dataset.trackId = track.id;
        row.appendChild(del);

        container.appendChild(row);
    });

    document.getElementById("playlistInfo").textContent =
        `Элементов: ${items.length}, общая длительность: ${formatDuration(playlist.getTotalDuration())}`;
}

// ---------- Рендер проигрывателя ----------

function renderPlayer() {
    const container = document.getElementById("player");
    container.textContent = "";

    const bar = document.createElement("div");
    bar.className = "player-bar";

    const track = player.currentItem;
    const now = document.createElement("div");
    now.className = "now-playing";
    now.textContent = track ? track.title : "Ничего не выбрано";
    bar.appendChild(now);

    const meta = document.createElement("div");
    meta.className = "player-meta";
    const statusText =
        player.status === "playing" ? "Играет" : player.status === "paused" ? "Пауза" : "Остановлено";
    meta.textContent = track
        ? `${track.artist} · ${track.formattedDuration} · ${statusText}`
        : statusText;
    bar.appendChild(meta);

    const controls = document.createElement("div");
    controls.className = "controls";

    const prevBtn = document.createElement("button");
    prevBtn.textContent = "Предыдущая";
    prevBtn.dataset.action = "prev";
    controls.appendChild(prevBtn);

    const toggleBtn = document.createElement("button");
    toggleBtn.textContent = player.status === "playing" ? "Пауза" : "Воспроизвести";
    toggleBtn.dataset.action = "toggle";
    controls.appendChild(toggleBtn);

    const nextBtn = document.createElement("button");
    nextBtn.textContent = "Следующая";
    nextBtn.dataset.action = "next";
    controls.appendChild(nextBtn);

    const progress = document.createElement("span");
    progress.className = "progress";
    progress.textContent = track
        ? `${formatDuration(player.position)} / ${track.formattedDuration}`
        : "00:00 / 00:00";
    controls.appendChild(progress);

    bar.appendChild(controls);

    const volume = document.createElement("div");
    volume.className = "volume";

    const volLabel = document.createElement("span");
    volLabel.textContent = "Громкость";
    volume.appendChild(volLabel);

    const slider = document.createElement("input");
    slider.type = "range";
    slider.min = "0";
    slider.max = "100";
    slider.value = String(player.volume);
    slider.id = "volumeSlider";
    volume.appendChild(slider);

    const volValue = document.createElement("span");
    volValue.id = "volumeValue";
    volValue.textContent = String(player.volume);
    volume.appendChild(volValue);

    bar.appendChild(volume);
    container.appendChild(bar);
}

function renderAll() {
    renderCatalog();
    renderPlaylist();
    renderPlayer();
}

// ---------- Делегирование событий каталога (один обработчик) ----------

document.getElementById("catalog").addEventListener("click", (event) => {
    const button = event.target.closest("button[data-action]");
    if (!button) return;

    const card = button.closest(".track-card");
    if (!card) return;
    const id = Number(card.dataset.trackId);
    const action = button.dataset.action;

    if (action === "play") {
        player.playById(id);
    } else if (action === "add") {
        const track = catalog.find((t) => t.id === id);
        if (track) {
            playlist.addItem(track);
            renderAll();
        }
    }
});

// ---------- Делегирование событий плейлиста ----------

document.getElementById("playlist").addEventListener("click", (event) => {
    const button = event.target.closest("button[data-action='remove']");
    if (!button) return;
    const id = Number(button.dataset.trackId);
    playlist.removeItem(id);
    renderAll();
});

// ---------- Управление проигрывателем (делегирование) ----------

document.getElementById("player").addEventListener("click", (event) => {
    const button = event.target.closest("button[data-action]");
    if (!button) return;
    const action = button.dataset.action;

    if (action === "prev") player.previous();
    else if (action === "next") player.next();
    else if (action === "toggle") {
        if (player.status === "playing") player.pause();
        else player.play();
    }
});

// ---------- Громкость (делегирование input) ----------

document.getElementById("player").addEventListener("input", (event) => {
    if (event.target.id === "volumeSlider") {
        player.volume = Number(event.target.value); // сеттер проверяет диапазон
        const label = document.getElementById("volumeValue");
        if (label) label.textContent = String(player.volume);
    }
});

// ---------- Поиск с debounce (через замыкание) ----------

function debounce(callback, delay) {
    let timerId = null;
    return function (...args) {
        if (timerId !== null) {
            clearTimeout(timerId);
        }
        timerId = setTimeout(() => {
            callback.apply(this, args);
        }, delay);
    };
}

const applySearch = debounce(() => {
    state.searchQuery = document.getElementById("searchInput").value.trim().toLowerCase();
    renderCatalog();
}, 400);

document.getElementById("searchInput").addEventListener("input", applySearch);

// ---------- Фильтр по жанру ----------

function populateGenres() {
    const select = document.getElementById("filterGenre");
    const genres = [...new Set(catalog.map((t) => t.genre))].sort((a, b) => a.localeCompare(b, "ru"));
    genres.forEach((genre) => {
        const option = document.createElement("option");
        option.value = genre;
        option.textContent = genre;
        select.appendChild(option);
    });
}

document.getElementById("filterGenre").addEventListener("change", (event) => {
    state.genre = event.target.value;
    renderCatalog();
});

// ---------- Сортировка ----------

document.getElementById("sortSelect").addEventListener("change", (event) => {
    state.sortBy = event.target.value;
    renderCatalog();
});

// ---------- Связь проигрывателя с интерфейсом ----------

player.onUpdate = renderPlayer;

// ---------- Первичная инициализация ----------

populateGenres();
renderAll();