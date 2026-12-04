# Лабораторная работа № 9. Клиентский JS — пошаговое описание решения

Этот файл объясняет, что написано в `index.html`, `style.css` и `script.js`, как работает каждая функция и почему реализовано именно так.

---

## Структура страницы (`index.html`)

### Что требуется
Создать HTML-страницу музыкального сервиса: название, панель поиска/фильтрации, разделы «Каталог», «Мой плейлист», область проигрывателя.

### Код
```html
<header><h1>Библик мьюзикс</h1></header>
<section class="search-panel">
  <input type="text" id="searchInput" placeholder="Поиск...">
  <select id="filterGenre"><option value="">Все жанры</option></select>
</section>
<section id="catalog-section"><h2>Каталог</h2><div id="catalog"></div><p id="catalogCount"></p></section>
<section id="playlist-section"><h2>Мой плейлист</h2><div id="playlist"></div><p id="playlistInfo"></p></section>
<section id="player-section"><h2>Проигрыватель</h2><div id="player"></div></section>
```

### Почему именно так
- Карточки композиций **не создаются** в HTML (требование задания) — их формирует JavaScript.
- У контейнеров есть `id`, чтобы JS мог их находить и заполнять.

---

## Классы MediaContent / Track и данные (`script.js`)

### Код (ключевая часть)
```javascript
class MediaContent { constructor(id, title, duration) {...} get formattedDuration() {...} }
class Track extends MediaContent { constructor(id, title, duration, artist, album, genre, cover) {...} }

const tracks = [
  new Track(1, "Царица", 205, "Анна Асти", "Царица", "Поп", "image/queen.jpg"),
  ...
];
```

### Почему именно так
Используются классы из ЛР №8 (требование задания). У каждого трека есть путь к обложке `cover` для карточки.

---

## Класс Playlist

### Код (ключевая часть)
```javascript
class Playlist {
  #items = [];
  addItem(item) { if (this.#items.some(x => x.id === item.id)) return false; this.#items.push(item); return true; }
  removeItem(id) { ... }
  get items() { return [...this.#items]; }
  getTotalDuration() { return this.#items.reduce((s, t) => s + t.duration, 0); }
}
const playlist = new Playlist(1, "Мой плейлист");
playlist.addItem(tracks[0]);
playlist.addItem(tracks[3]);
```

### Почему именно так
Приватный массив `#items`, геттер `items` отдаёт копию — исходные данные не затрагиваются изменением DOM.

---

## Карточка композиции `createTrackCard(track)`

### Код (ключевая часть)
```javascript
function createTrackCard(track) {
  const card = document.createElement("div");
  card.className = "track-card";
  card.dataset.trackId = track.id;

  const cover = document.createElement("div");
  cover.className = "cover";
  if (track.cover) { const img = document.createElement("img"); img.src = track.cover; ... }
  else { cover.textContent = "Нет обложки"; }

  // title, artist, album, genre, duration через textContent
  // кнопки "Воспроизвести" и "Добавить в плейлист"
  return card;
}
```

### Пошагово как работает
1. Создаётся `div.track-card`, в `dataset.trackId` пишется id композиции (требование задания).
2. Обложка: если `track.cover` есть — создаётся `img`, иначе выводится заглушка «Нет обложки» (состояние «обложка отсутствует»).
3. Альбом: если не указан — «не указан» (состояние «альбом не указан»).
4. Все текстовые значения выводятся через `textContent` (требование безопасности).

### Почему именно так
- **`dataset.trackId`** хранит идентификатор в `data-track-id`.
- **`textContent`** исключает интерпретацию HTML.
- Обработчик кнопки «Добавить» добавляет трек в плейлист и перерисовывает его.

---

## Вывод каталога `renderCatalog(tracks)`

### Код (ключевая часть)
```javascript
function renderCatalog(tracks) {
  const catalog = document.getElementById("catalog");
  catalog.textContent = "";                       // очистка
  if (!tracks || tracks.length === 0) { /* "Каталог пуст", Композиций: 0 */ return; }
  const fragment = document.createDocumentFragment(); // DocumentFragment
  tracks.forEach(t => fragment.appendChild(createTrackCard(t)));
  catalog.appendChild(fragment);
  document.getElementById("catalogCount").textContent = `Композиций: ${tracks.length}`;
}
```

### Пошагово как работает
1. `catalog.textContent = ""` очищает прежнее содержимое — повторный вызов не дублирует карточки.
2. Если массив пуст — выводится сообщение «Каталог пуст».
3. Карточки собираются в `DocumentFragment` и добавляются одним `appendChild` (требование задания).

### Почему именно так
- **Очистка в начале** гарантирует отсутствие дублей.
- **`DocumentFragment`** ускоряет вставку и снижает перерисовки.

---

## Вывод плейлиста `renderPlaylist(playlist)`

### Код (ключевая часть)
```javascript
function renderPlaylist(playlist) {
  const container = document.getElementById("playlist");
  container.textContent = "";
  const items = playlist.items || [];
  if (items.length === 0) { /* "В плейлисте пока нет композиций", Элементов: 0 ... */ return; }
  items.forEach((t, i) => {
    // div.playlist-item: номер, название, исполнитель, длительность, кнопка "Удалить"
  });
  document.getElementById("playlistInfo").textContent = `Элементов: ${items.length}, общая длительность: ...`;
}
```

### Пошагово как работает
1. Очистка контейнера, проверка на пустоту (состояние «плейлист пуст»).
2. Для каждого элемента: порядковый номер `i + 1`, название, исполнитель, длительность, кнопка удаления.
3. Сводка: количество элементов и общая длительность через `getTotalDuration()` и `formatDuration`.

### Почему именно так
- **Кнопка удаления** вызывает `removeItem` и перерисовывает плейлист.
- **Сводка** обновляется при каждом рендере.

---

## Оформление (`style.css`)

Карточки `.track-card`, элементы `.playlist-item`, состояния `.empty` оформлены в тёмной теме с жёлтым акцентом. CSS не влияет на логику, но обеспечивает отображение обложек, кнопок и пустых состояний.

---

## Как запустить и проверить

### Способ 1. Через браузер (основной)
1. Откройте папку `G:\2 курс\3 сем сяп\9 лаба`.
2. Дважды щёлкните `index.html` (или File → Open в браузере).
3. На странице отображается каталог из 4 композиций с обложками и кнопками, а также плейлист из 2 композиций с номерами и кнопками удаления.
4. Нажмите «Добавить в плейлист» у любой карточки — плейлист обновится; «Удалить» — элемент исчезнет. Исходный массив `tracks` при этом не меняется.

### Проверка требований
- Карточки создаются только JS, в HTML их нет.
- Текст выводится через `textContent`.
- Id хранится в `data-track-id` (`dataset.trackId`).
- Повторный рендер не дублирует карточки (очистка в начале).
- Обложка/альбом имеют состояния-заглушки.

> Примечание: запуск через Node.js невозможен, т. к. код использует `document` и DOM — нужен браузер.