class MediaContent {
    constructor(id, title, duration) {
        this.id = id;
        this.title = title;
        this.duration = duration;
    }
    get formattedDuration() {
        const m = Math.floor(this.duration / 60);
        const s = this.duration % 60;
        return `${String(m).padStart(2, "0")}:${String(s).padStart(2, "0")}`;
    }
}

class Track extends MediaContent {
    constructor(id, title, duration, artist, album, genre, cover) {
        super(id, title, duration);
        this.artist = artist;
        this.album = album;
        this.genre = genre;
        this.cover = cover;
    }
}

const tracks = [
    new Track(1, "Царица", 205, "Анна Асти", "Царица", "Поп", "image/queen.jpg"),
    new Track(2, "Высшие силы", 198, "Анна Асти", "Феникс", "Поп", "image/vyshiesily.jpg"),
    new Track(3, "Плачу на техно", 242, "Анна Асти", "Феникс", "Техно", "image/plachynatechno.jpg"),
    new Track(4, "Феникс", 176, "Анна Асти", "Феникс", "Поп", "image/feniks.jpg"),
];

class Playlist {
    #items = [];
    constructor(id, title) { this.id = id; this.title = title; }
    addItem(item) {
        if (this.#items.some((x) => x.id === item.id)) return false;
        this.#items.push(item);
        return true;
    }
    removeItem(id) {
        const i = this.#items.findIndex((x) => x.id === id);
        if (i === -1) return false;
        this.#items.splice(i, 1);
        return true;
    }
    get items() { return [...this.#items]; }
    get itemsCount() { return this.#items.length; }
    getTotalDuration() { return this.#items.reduce((s, t) => s + t.duration, 0); }
}

const playlist = new Playlist(1, "Мой плейлист");
playlist.addItem(tracks[0]);
playlist.addItem(tracks[3]);

function formatDuration(sec) {
    const m = Math.floor(sec / 60);
    const s = sec % 60;
    return `${String(m).padStart(2, "0")}:${String(s).padStart(2, "0")}`;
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

    const title = document.createElement("h3");
    title.textContent = track.title;
    card.appendChild(title);

    const artist = document.createElement("p");
    artist.textContent = `Исполнитель: ${track.artist}`;
    card.appendChild(artist);

    const album = document.createElement("p");
    album.textContent = `Альбом: ${track.album ? track.album : "не указан"}`;
    card.appendChild(album);

    const genre = document.createElement("p");
    genre.textContent = `Жанр: ${track.genre}`;
    card.appendChild(genre);

    const dur = document.createElement("p");
    dur.textContent = `Длительность: ${track.formattedDuration}`;
    card.appendChild(dur);

    const playBtn = document.createElement("button");
    playBtn.textContent = "Воспроизвести";
    card.appendChild(playBtn);

    const addBtn = document.createElement("button");
    addBtn.textContent = "Добавить в плейлист";
    addBtn.addEventListener("click", () => {
        playlist.addItem(track);
        renderPlaylist(playlist);
    });
    card.appendChild(addBtn);

    return card;
}

function renderCatalog(tracks) {
    const catalog = document.getElementById("catalog");
    catalog.textContent = "";
    if (!tracks || tracks.length === 0) {
        const empty = document.createElement("p");
        empty.className = "empty";
        empty.textContent = "Каталог пуст";
        catalog.appendChild(empty);
        document.getElementById("catalogCount").textContent = "Композиций: 0";
        return;
    }
    const fragment = document.createDocumentFragment();
    tracks.forEach((t) => fragment.appendChild(createTrackCard(t)));
    catalog.appendChild(fragment);
    document.getElementById("catalogCount").textContent = `Композиций: ${tracks.length}`;
}

function renderPlaylist(playlist) {
    const container = document.getElementById("playlist");
    container.textContent = "";
    const items = playlist.items || [];
    if (items.length === 0) {
        const empty = document.createElement("p");
        empty.className = "empty";
        empty.textContent = "В плейлисте пока нет композиций";
        container.appendChild(empty);
        document.getElementById("playlistInfo").textContent = "Элементов: 0, общая длительность: 00:00";
        return;
    }
    items.forEach((t, i) => {
        const item = document.createElement("div");
        item.className = "playlist-item";
        item.dataset.trackId = t.id;

        const num = document.createElement("span");
        num.textContent = `${i + 1}. `;
        item.appendChild(num);

        const title = document.createElement("span");
        title.textContent = `${t.title} — `;
        item.appendChild(title);

        const artist = document.createElement("span");
        artist.textContent = `${t.artist} `;
        item.appendChild(artist);

        const dur = document.createElement("span");
        dur.textContent = `(${t.formattedDuration}) `;
        item.appendChild(dur);

        const del = document.createElement("button");
        del.textContent = "Удалить";
        del.addEventListener("click", () => {
            playlist.removeItem(t.id);
            renderPlaylist(playlist);
        });
        item.appendChild(del);

        container.appendChild(item);
    });
    document.getElementById("playlistInfo").textContent = `Элементов: ${items.length}, общая длительность: ${formatDuration(playlist.getTotalDuration())}`;
}

renderCatalog(tracks);
renderPlaylist(playlist);