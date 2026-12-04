# Лабораторная работа № 11. Формы — пошаговое описание решения

Этот файл объясняет, что написано в `index.html`, `style.css` и `script.js`, как работает каждая часть и почему реализовано именно так.

---

## Общая идея

Добавлены: форма создания плейлистов, управление несколькими плейлистами (коллекция `Map`), избранные композиции (коллекция `Set`), сохранение состояния в `localStorage` и его восстановление после перезагрузки. Проигрыватель из ЛР №10 сохранён.

---

## Структура страницы (`index.html`)

```html
<form id="createForm" novalidate>
  <input id="playlistName" name="name" minlength="2" maxlength="40">
  <input id="playlistDescription" name="description">
  <select id="playlistAccess" name="access">
    <option value="personal">Личный</option><option value="public">Публичный</option>
  </select>
  <button type="submit">Создать</button>
  <p id="formMessage" class="form-message"></p>
</form>
```
`novalidate` отключает встроенную подсказки браузера, чтобы проверка и сообщения были на JavaScript (требование задания).

---

## Класс Playlist (с восстановлением)

### Ключевая часть
```javascript
class Playlist {
  #items = [];
  constructor(id, title, description, access) {...}
  addItem(item) { if (!(item instanceof MediaContent)) return false; if (this.hasItem(item.id)) return false; this.#items.push(item); return true; }
  removeItem(id) {...} hasItem(id) {...}
  get items() { return [...this.#items]; }
  getTotalDuration() { return this.#items.reduce((s, t) => s + t.duration, 0); }

  toJSON() { return { id, title, description, access, trackIds: this.#items.map(t => t.id) }; }
  static fromJSON(data, catalog) {
    const p = new Playlist(data.id, data.title, data.description, data.access);
    (data.trackIds || []).forEach(id => { const t = catalog.find(x => x.id === id); if (t) p.addItem(t); });
    return p;
  }
}
```

### Почему именно так
- **`toJSON`** сохраняет только `trackIds` (DOM/объекты Track в localStorage хранить нельзя).
- **`fromJSON(data, catalog)`** заново создаёт **экземпляр** Playlist, поэтому после восстановления работают `addItem/removeItem/hasItem/getTotalDuration` (требование задания).
- Отсутствующий в каталоге `id` просто пропускается (`if (t)`) — обработка ситуации «идентификатор отсутствует в каталоге».

---

## Состояние и коллекции Map / Set

```javascript
const playlists = new Map();        // id -> Playlist
const favoriteTrackIds = new Set(); // id избранных
let activePlaylistId = null;
let sortBy = "none";
```

### Почему именно так
- **`Map`** хранит плейлисты по идентификатору (требование задания).
- **`Set`** хранит идентификаторы избранного и не допускает дубликатов (требование задания).

---

## Сохранение состояния (`saveState`)

```javascript
function saveState() {
  const data = {
    playlists: [...playlists.values()].map(pl => pl.toJSON()),
    favoriteTrackIds: [...favoriteTrackIds],
    activePlaylistId, volume: player.volume, sortBy, nextPlaylistId,
  };
  localStorage.setItem(STORAGE_KEY, JSON.stringify(data)); // только строка
}
```

### Почему именно так
- `localStorage` хранит **только строки**, поэтому объект преобразуется через `JSON.stringify` (требование задания).
- `Map` и `Set` превращаются в массивы (`[...map.values()]`, `[...set]`) перед сериализацией.
- Сохраняются все требуемые данные: плейлисты, id композиций, избранное, активный плейлист, громкость, сортировка.
- `saveState()` вызывается после каждого изменения (создание/переименование/удаление плейлиста, добавление/удаление композиции, избранное, громкость, сортировка).

---

## Восстановление состояния (`restoreState`)

```javascript
function restoreState() {
  const raw = localStorage.getItem(STORAGE_KEY);
  if (!raw) { createDefaultPlaylist(); return; }   // нет данных
  let data;
  try { data = JSON.parse(raw); } catch (e) { createDefaultPlaylist(); return; }

  playlists.clear(); favoriteTrackIds.clear();
  (data.playlists || []).forEach(item => {
    const pl = Playlist.fromJSON(item, catalog);
    playlists.set(pl.id, pl);
  });
  (data.favoriteTrackIds || []).forEach(id => { if (catalog.some(t => t.id === id)) favoriteTrackIds.add(id); });
  // восстановление activePlaylistId, volume, sortBy, nextPlaylistId ...
}
```

### Почему именно так
- `JSON.parse` даёт обычные объекты — `Playlist.fromJSON` собирает полноценные экземпляры (методы работают).
- `Map`/`Set` восстанавливаются из массивов.
- Если сохранённых данных нет (или JSON битый) — создаётся пустой плейлист (требование «корректная работа при отсутствии данных»).

---

## Форма создания плейлиста

```javascript
document.getElementById("createForm").addEventListener("submit", (event) => {
  event.preventDefault();                 // отмена стандартной отправки
  const name = document.getElementById("playlistName").value.trim();
  ...
  if (name.length < 2 || name.length > 40) { showFormMessage("...", false); return; }
  // проверка дубликата названия ...
  const playlist = new Playlist(nextPlaylistId++, name, description, access);
  playlists.set(playlist.id, playlist);
  activePlaylistId = playlist.id;
  event.target.reset();                   // очистка формы
  saveState(); renderAll();               // обновление интерфейса
});
```

### Пошагово как работает
1. `preventDefault()` отменяет перезагрузку.
2. `trim()` убирает пробелы; проверяется длина 2–40.
3. Проверяется уникальность названия.
4. Создаётся `Playlist`, добавляется в `Map`, становится активным.
5. Форма очищается, интерфейс обновляется, состояние сохраняется.

### Почему именно так
- **`trim()`** — чтобы название из пробелов не считалось валидным.
- **Сообщение у формы** (`#formMessage`) — требование выводить ошибку рядом с формой.
- Проверки: пустое/короткое название и дубликат — обязательные ситуации из задания.

---

## Управление плейлистами (делегирование)

```javascript
document.getElementById("playlists").addEventListener("click", (event) => {
  const button = event.target.closest("button[data-action]");
  ...
  if (action === "activate") { activePlaylistId = id; saveState(); renderAll(); }
  else if (action === "rename") { /* prompt + проверки + playlist.title = ... */ }
  else if (action === "delete") {
    playlists.delete(id);
    if (playlists.size === 0) createDefaultPlaylist();   // последний удалён
    else if (activePlaylistId === id) activePlaylistId = playlists.keys().next().value;
    saveState(); renderAll();
  }
});
```

### Почему именно так
- Один обработчик на контейнере обрабатывает выбор/переименование/удаление.
- **При удалении последнего плейлиста** автоматически создаётся новый пустой (требование задания).

---

## Избранное и добавление композиций

```javascript
// в каталоге
if (action === "favorite") {
  if (favoriteTrackIds.has(id)) favoriteTrackIds.delete(id);
  else favoriteTrackIds.add(id);          // Set не создаёт дубликат
  saveState(); renderCatalog();
}
if (action === "add") {
  const active = getActivePlaylist();
  if (!active.addItem(track)) { showFormMessage("Композиция уже в плейлисте", false); return; }
  saveState(); renderAll();
}
```
Режим «только избранное» фильтрует каталог: `catalog.filter(t => !favoritesOnly || favoriteTrackIds.has(t.id))`.

### Почему именно так
- **`Set`** исключает дубликаты избранного.
- Повторное добавление композиции в плейлист перехватывается через `addItem` → `false` и выводит сообщение.

---

## Проигрыватель

Класс `Player` и логика таймера/громкости — как в ЛР №10. Громкость сохраняется в `localStorage` и восстанавливается.

---

## Как запустить и проверить

1. Откройте `index.html` в браузере.
2. Проверьте:
   - **Создание плейлиста**: пустое/короткое название и дубликат → сообщение у формы; корректное → новый плейлист, форма очищается.
   - **Управление**: выбор активного, переименование, удаление; при удалении последнего создаётся новый.
   - **Добавление/удаление композиций** в активный плейлист; повторное добавление → сообщение.
   - **Избранное**: переключение «★/☆», режим «только избранное».
   - **Сохранение**: после изменений данные пишутся в `localStorage`.
   - **Восстановление**: перезагрузите страницу (F5) — плейлисты, избранное, активный плейлист, громкость и сортировка восстановлены, методы плейлистов работают.
3. Проверьте отсутствие ошибок при первом запуске без сохранений (создаётся пустой плейлист).

> Запуск через Node.js невозможен: код использует DOM и `localStorage` — нужен браузер. Логика классов (`Playlist.fromJSON`, `Map`, `Set`) проверена отдельным тестом в Node.