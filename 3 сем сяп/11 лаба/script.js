// Лабораторная работа № 11. Формы
// Несколько плейлистов (Map), избранное (Set), сохранение и восстановление (localStorage + JSON).

// ---------- Классы ----------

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

// ---------- Каталог (неизменяемый исходный массив) ----------

const catalog = [
    new Track(1, "Царица", 205, "Анна Асти", "Царица", "Поп", "../image/queen.jpg"),
    new Track(2, "Высшие силы", 198, "Анна Асти", "Феникс", "Поп", "../image/vyshiesily.jpg"),
    new Track(3, "Плачу на техно", 242, "Анна Асти", "Феникс", "Техно", "../image/plachynatechno.jpg"),
    new Track(4, "Феникс", 176, "Анна Асти", "Феникс", "Поп", "../image/feniks.jpg"),
    new Track(5, "Полярная", 233, "IOWA", "Полярная", "Поп", null),
    new Track(6, "Электрика", 260, "Сплин", "Резонанс", "Рок", "../image/feniks.jpg"),
];

// ---------- Класс Playlist с восстановлением из JSON ----------

class Playlist {
    #items = [];

    constructor(id, title, description, access) {
        this.id = id;
        this.title = title;
        this.description = description || "";
        this.access = access || "personal"; // personal | public
    }

    addItem(item) {
        if (!(item instanceof MediaContent)) return false;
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

    // Сохранение в строку (только идентификаторы композиций)
    toJSON() {
        return {
            id: this.id,
            title: this.title,
            description: this.description,
            access: this.access,
            trackIds: this.#items.map((item) => item.id),
        };
    }

    // Восстановление из обычного объекта JSON + каталог
    static fromJSON(data, catalog) {
        const playlist = new Playlist(data.id, data.title, data.description, data.access);
        const ids = Array.isArray(data.trackIds) ? data.trackIds : [];
        ids.forEach((id) => {
            const track = catalog.find((t) => t.id === id) || null;
            if (track) playlist.addItem(track); // отсутствующий id пропускаем
        });
        return playlist;
    }
}

// ---------- Проигрыватель (как в ЛР №10) ----------

class Player {
    #items = [];
    #currentIndex = -1;
    #volume = 50;
    #status = "stopped";
    #position = 0;
    #timer = null;

    onUpdate = null;

    get currentItem() {
        if (this.#currentIndex < 0 || this.#currentIndex >= this.#items.length) return null;
        return this.#items[this.#currentIndex];
    }

    get status() { return this.#status; }
    get position() { return this.#position; }
    get volume() { return this.#volume; }

    set volume(value) {
        if (!Number.isInteger(value) || value < 0 || value > 100) return;
        this.#volume = value;
        if (this.onUpdate) this.onUpdate();
    }

    loadTracks(items) {
        this.#stopTimer();
        this.#items = items;
        this.#currentIndex = items.length > 0 ? 0 : -1;
        this.#position = 0;
        this.#status = "stopped";
        if (this.onUpdate) this.onUpdate();
    }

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

    next() {
        if (this.#items.length === 0) return;
        this.#currentIndex = (this.#currentIndex + 1) % this.#items.length;
        this.#position = 0;
        if (this.#status === "playing") this.#startTimer();
        if (this.onUpdate) this.onUpdate();
    }

    previous() {
        if (this.#items.length === 0) return;
        this.#currentIndex = (this.#currentIndex - 1 + this.#items.length) % this.#items.length;
        this.#position = 0;
        if (this.#status === "playing") this.#startTimer();
        if (this.onUpdate) this.onUpdate();
    }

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

    #tick() {
        const track = this.currentItem;
        if (!track) { this.#stopTimer(); return; }
        this.#position++;
        if (this.#position >= track.duration) {
            this.#position = 0;
            this.#currentIndex = (this.#currentIndex + 1) % this.#items.length;
        }
        if (this.onUpdate) this.onUpdate();
    }
}

// ---------- Глобальное состояние ----------

const STORAGE_KEY = "biblyk-music-state";

const playlists = new Map();      // id -> Playlist
const favoriteTrackIds = new Set(); // id избранных композиций
let activePlaylistId = null;
let sortBy = "none";              // none | title | duration
let favoritesOnly = false;

const player = new Player();
player.loadTracks(catalog);

let nextPlaylistId = 1;

// ---------- Вспомогательные функции ----------

function formatDuration(sec) {
    const m = Math.floor(sec / 60);
    const s = sec % 60;
    return `${String(m).padStart(2, "0")}:${String(s).padStart(2, "0")}`;
}

function getActivePlaylist() {
    return playlists.get(activePlaylistId) || null;
}

function showFormMessage(text, isOk) {
    const el = document.getElementById("formMessage");
    el.textContent = text;
    el.className = "form-message" + (isOk ? " ok" : "");
}

// ---------- Сохранение состояния ----------

function saveState() {
    const data = {
        playlists: [...playlists.values()].map((pl) => pl.toJSON()),
        favoriteTrackIds: [...favoriteTrackIds],
        activePlaylistId: activePlaylistId,
        volume: player.volume,
        sortBy: sortBy,
        nextPlaylistId: nextPlaylistId,
    };
    // localStorage хранит только строки — преобразуем объект в JSON
    localStorage.setItem(STORAGE_KEY, JSON.stringify(data));
}

// ---------- Восстановление состояния ----------

function restoreState() {
    const raw = localStorage.getItem(STORAGE_KEY);
    if (!raw) {
        // сохранённых данных нет — создаём пустой плейлист
        createDefaultPlaylist();
        return;
    }

    let data;
    try {
        data = JSON.parse(raw);
    } catch (e) {
        createDefaultPlaylist();
        return;
    }

    playlists.clear();
    favoriteTrackIds.clear();

    const list = Array.isArray(data.playlists) ? data.playlists : [];
    list.forEach((item) => {
        const playlist = Playlist.fromJSON(item, catalog); // методы снова работают
        playlists.set(playlist.id, playlist);
        if (playlist.id >= nextPlaylistId) nextPlaylistId = playlist.id + 1;
    });

    (Array.isArray(data.favoriteTrackIds) ? data.favoriteTrackIds : []).forEach((id) => {
        if (catalog.some((t) => t.id === id)) favoriteTrackIds.add(id);
    });

    activePlaylistId = data.activePlaylistId !== undefined ? data.activePlaylistId : null;
    if (!playlists.has(activePlaylistId)) {
        activePlaylistId = playlists.size > 0 ? playlists.keys().next().value : null;
    }

    if (Number.isInteger(data.volume)) player.volume = data.volume;
    if (["none", "title", "duration"].indexOf(data.sortBy) !== -1) sortBy = data.sortBy;
    if (typeof data.nextPlaylistId === "number") nextPlaylistId = data.nextPlaylistId;

    if (playlists.size === 0) createDefaultPlaylist();
}

function createDefaultPlaylist() {
    const playlist = new Playlist(nextPlaylistId++, "Мой плейлист", "", "personal");
    playlists.set(playlist.id, playlist);
    activePlaylistId = playlist.id;
}

// ---------- Рендер плейлистов ----------

function renderPlaylists() {
    const container = document.getElementById("playlists");
    container.textContent = "";

    if (playlists.size === 0) {
        const empty = document.createElement("p");
        empty.className = "empty";
        empty.textContent = "Плейлистов пока нет";
        container.appendChild(empty);
        return;
    }

    playlists.forEach((playlist) => {
        const row = document.createElement("div");
        row.className = "playlist-row" + (playlist.id === activePlaylistId ? " active" : "");
        row.dataset.playlistId = playlist.id;

        const title = document.createElement("div");
        title.className = "pl-title";
        title.textContent = playlist.title;

        const badge = document.createElement("span");
        badge.className = "badge";
        badge.textContent = `· ${playlist.itemsCount} · ${playlist.access === "public" ? "публичный" : "личный"}`;
        title.appendChild(badge);
        row.appendChild(title);

        const activate = document.createElement("button");
        activate.className = "activate" + (playlist.id === activePlaylistId ? " active" : "");
        activate.textContent = playlist.id === activePlaylistId ? "Активен" : "Выбрать";
        activate.dataset.action = "activate";
        row.appendChild(activate);

        const rename = document.createElement("button");
        rename.textContent = "Переименовать";
        rename.dataset.action = "rename";
        row.appendChild(rename);

        const del = document.createElement("button");
        del.textContent = "Удалить";
        del.dataset.action = "delete";
        row.appendChild(del);

        container.appendChild(row);
    });
}

// ---------- Рендер каталога ----------

function getVisibleTracks() {
    let result = catalog.filter((track) => !favoritesOnly || favoriteTrackIds.has(track.id));
    if (sortBy === "title") result = result.sort((a, b) => a.title.localeCompare(b.title, "ru"));
    else if (sortBy === "duration") result = result.sort((a, b) => a.duration - b.duration);
    return result;
}

function createTrackCard(track) {
    const card = document.createElement("div");
    card.className = "track-card";
    card.dataset.trackId = track.id;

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

    const favBtn = document.createElement("button");
    const isFav = favoriteTrackIds.has(track.id);
    favBtn.className = "ghost" + (isFav ? " active" : "");
    favBtn.textContent = isFav ? "★ В избранном" : "☆ В избранное";
    favBtn.dataset.action = "favorite";
    actions.appendChild(favBtn);

    const addBtn = document.createElement("button");
    const inActive = getActivePlaylist() && getActivePlaylist().hasItem(track.id);
    addBtn.className = "ghost" + (inActive ? " active" : "");
    addBtn.textContent = inActive ? "В плейлисте" : "Добавить";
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
        empty.textContent = favoritesOnly ? "Нет избранных композиций" : "Каталог пуст";
        container.appendChild(empty);
        document.getElementById("catalogCount").textContent = "Композиций: 0";
        return;
    }

    const fragment = document.createDocumentFragment();
    tracks.forEach((track) => fragment.appendChild(createTrackCard(track)));
    container.appendChild(fragment);
    document.getElementById("catalogCount").textContent = `Композиций: ${tracks.length}`;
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
    meta.textContent = track ? `${track.artist} · ${track.formattedDuration} · ${statusText}` : statusText;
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
    renderPlaylists();
    renderCatalog();
    renderPlayer();

    const toggle = document.getElementById("favoritesToggle");
    toggle.textContent = favoritesOnly ? "Показать все композиции" : "Показать только избранное";
    toggle.className = favoritesOnly ? "active" : "";

    const sortSelect = document.getElementById("sortSelect");
    sortSelect.value = sortBy;
}

// ---------- Форма создания плейлиста ----------

document.getElementById("createForm").addEventListener("submit", (event) => {
    event.preventDefault(); // отменяем стандартную отправку

    const nameInput = document.getElementById("playlistName");
    const descInput = document.getElementById("playlistDescription");
    const accessInput = document.getElementById("playlistAccess");

    const name = nameInput.value.trim();
    const description = descInput.value.trim();
    const access = accessInput.value;

    // Проверка: название не пустое и 2..40 символов
    if (name.length < 2 || name.length > 40) {
        showFormMessage("Название должно содержать от 2 до 40 символов.", false);
        return;
    }

    // Проверка: плейлист с таким названием уже существует
    let duplicate = false;
    playlists.forEach((pl) => {
        if (pl.title.toLowerCase() === name.toLowerCase()) duplicate = true;
    });
    if (duplicate) {
        showFormMessage("Плейлист с таким названием уже существует.", false);
        return;
    }

    const playlist = new Playlist(nextPlaylistId++, name, description, access);
    playlists.set(playlist.id, playlist);
    activePlaylistId = playlist.id;

    // Очистка формы и обновление интерфейса
    event.target.reset();
    showFormMessage(`Плейлист "${name}" создан.`, true);
    saveState();
    renderAll();
});

// ---------- Управление плейлистами (делегирование) ----------

document.getElementById("playlists").addEventListener("click", (event) => {
    const button = event.target.closest("button[data-action]");
    if (!button) return;

    const row = button.closest(".playlist-row");
    const id = Number(row.dataset.playlistId);
    const playlist = playlists.get(id);
    if (!playlist) return;

    const action = button.dataset.action;

    if (action === "activate") {
        activePlaylistId = id;
        saveState();
        renderAll();
    } else if (action === "rename") {
        const newName = window.prompt("Новое название плейлиста:", playlist.title);
        if (newName === null) return; // отмена
        const trimmed = newName.trim();
        if (trimmed.length < 2 || trimmed.length > 40) {
            showFormMessage("Название должно содержать от 2 до 40 символов.", false);
            return;
        }
        let duplicate = false;
        playlists.forEach((pl) => {
            if (pl.id !== id && pl.title.toLowerCase() === trimmed.toLowerCase()) duplicate = true;
        });
        if (duplicate) {
            showFormMessage("Плейлист с таким названием уже существует.", false);
            return;
        }
        playlist.title = trimmed;
        saveState();
        renderAll();
    } else if (action === "delete") {
        playlists.delete(id);
        // если удалён последний плейлист — создаём новый пустой
        if (playlists.size === 0) {
            createDefaultPlaylist();
        } else if (activePlaylistId === id) {
            activePlaylistId = playlists.keys().next().value;
        }
        saveState();
        renderAll();
    }
});

// ---------- Действия в каталоге (делегирование) ----------

document.getElementById("catalog").addEventListener("click", (event) => {
    const button = event.target.closest("button[data-action]");
    if (!button) return;

    const card = button.closest(".track-card");
    const id = Number(card.dataset.trackId);
    const track = catalog.find((t) => t.id === id);
    if (!track) return;

    const action = button.dataset.action;

    if (action === "play") {
        player.playById(id);
    } else if (action === "favorite") {
        if (favoriteTrackIds.has(id)) favoriteTrackIds.delete(id);
        else favoriteTrackIds.add(id); // Set не создаёт дубликат
        saveState();
        renderCatalog();
    } else if (action === "add") {
        const active = getActivePlaylist();
        if (!active) {
            showFormMessage("Сначала создайте плейлист.", false);
            return;
        }
        if (!active.addItem(track)) {
            showFormMessage(`Композиция "${track.title}" уже в плейлисте "${active.title}".`, false);
            return;
        }
        showFormMessage(`Композиция "${track.title}" добавлена в "${active.title}".`, true);
        saveState();
        renderAll();
    }
});

// ---------- Сортировка и избранное ----------

document.getElementById("sortSelect").addEventListener("change", (event) => {
    sortBy = event.target.value;
    saveState();
    renderCatalog();
});

document.getElementById("favoritesToggle").addEventListener("click", () => {
    favoritesOnly = !favoritesOnly;
    renderCatalog();
    renderAll();
});

// ---------- Проигрыватель ----------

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

document.getElementById("player").addEventListener("input", (event) => {
    if (event.target.id === "volumeSlider") {
        player.volume = Number(event.target.value);
        const label = document.getElementById("volumeValue");
        if (label) label.textContent = String(player.volume);
        saveState();
    }
});

player.onUpdate = renderPlayer;

// ---------- Инициализация ----------

restoreState();
renderAll();
// при первой загрузке без сохранений тоже сохраняем начальное состояние
saveState();