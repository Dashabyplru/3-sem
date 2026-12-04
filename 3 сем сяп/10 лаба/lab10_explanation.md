# Лабораторная работа № 10. События — пошаговое описание решения

Этот файл объясняет, что написано в `index.html`, `style.css` и `script.js`, как работает каждая часть и почему реализовано именно так.

---

## Общая идея

Каталог и проигрыватель из ЛР №9 сделаны интерактивными: кнопки реагируют на клики, воспроизведение имитируется таймером, добавлены поиск (с задержкой), фильтр, сортировка и громкость. Всё работает без перезагрузки страницы.

---

## Структура страницы (`index.html`)

Добавлены новые элементы управления:
```html
<select id="filterGenre"><option value="">Все жанры</option></select>
<select id="sortSelect">
  <option value="none">Без сортировки</option>
  <option value="title">По названию</option>
  <option value="duration">По продолжительности</option>
</select>
```
Кнопки карточек/плейлиста/проигрывателя создаются в JS и помечаются `data-action`.

---

## Классы MediaContent / Track

Как в ЛР №8–9, но `Track` хранит ещё и `cover` (обложку). `formattedDuration` форматирует секунды в `мм:сс`.

---

## Проигрыватель Player (главная новинка)

### Что добавлено
Приватные поля `#position` (позиция в секундах) и `#timer` (единственный таймер), а также колбэк `onUpdate` для обновления интерфейса.

### Код (ключевая часть)
```javascript
play() { this.#status = "playing"; this.#startTimer(); if (this.onUpdate) this.onUpdate(); }
pause() { if (this.#status !== "playing") return; this.#status = "paused"; this.#stopTimer(); }
#startTimer() { this.#stopTimer(); this.#timer = setInterval(() => this.#tick(), 1000); }
#stopTimer() { if (this.#timer !== null) { clearInterval(this.#timer); this.#timer = null; } }
#tick() {
  const track = this.currentItem;
  this.#position++;
  if (this.#position >= track.duration) {
    this.#position = 0;
    this.#currentIndex = (this.#currentIndex + 1) % this.#items.length;
  }
  if (this.onUpdate) this.onUpdate();
}
```

### Пошагово как работает
1. `play()` запускает таймер через `#startTimer` (сначала остановив прежний — гарантия одного таймера).
2. Каждую секунду `#tick` увеличивает `#position`. Когда позиция достигает длительности — индекс переходит к следующей композиции (по кругу), позиция сбрасывается, воспроизведение продолжается.
3. `pause()` останавливает таймер через `clearInterval`.

### Почему именно так
- **Один таймер**: `#startTimer` всегда сначала вызывает `#stopTimer`, а `#timer` хранит единственный идентификатор — несколько таймеров работать не могут (требование задания).
- **Зацикливание** `next/previous/#tick` через `% length` — индекс не выходит за границы.
- **`onUpdate`** отделяет логику плеера от отображения: плеер не знает про DOM, он лишь сообщает «обновись».

---

## Поиск, фильтрация, сортировка

### Код (ключевая часть)
```javascript
function getVisibleTracks() {
  let result = catalog.filter((track) => {
    const bySearch = state.searchQuery === "" ||
      track.title.toLowerCase().includes(state.searchQuery) ||
      track.artist.toLowerCase().includes(state.searchQuery);
    const byGenre = state.genre === "" || track.genre === state.genre;
    return bySearch && byGenre;
  });
  if (state.sortBy === "title") result = result.sort((a, b) => a.title.localeCompare(b.title, "ru"));
  else if (state.sortBy === "duration") result = result.sort((a, b) => a.duration - b.duration);
  return result;
}
```

### Пошагово как работает
1. `filter` отбирает композиции по строке поиска (название/исполнитель) и жанру.
2. `sort` сортирует результат по названию или длительности.
3. Поиск выполняется по `title` и `artist` одновременно.

### Почему именно так
- **`filter` создаёт новый массив**, поэтому последующий `sort` не затрагивает исходный `catalog` (требование «исходный массив изменять нельзя»).
- **`localeCompare(..., 'ru')`** корректно сортирует русские названия.
- Поиск/фильтр/сортировка объединены в одну функцию — единый источник видимого списка.

---

## Отложенный поиск (debounce через замыкание)

### Код
```javascript
function debounce(callback, delay) {
  let timerId = null;
  return function (...args) {
    if (timerId !== null) clearTimeout(timerId);
    timerId = setTimeout(() => callback.apply(this, args), delay);
  };
}
const applySearch = debounce(() => {
  state.searchQuery = document.getElementById("searchInput").value.trim().toLowerCase();
  renderCatalog();
}, 400);
document.getElementById("searchInput").addEventListener("input", applySearch);
```

### Почему именно так
- **`timerId` в замыкании** — общий для всех вызовов `applySearch`, поэтому каждый новый ввод отменяет предыдущий таймер.
- Задержка 400 мс — поиск срабатывает только после паузы в наборе (требование задания).

---

## Делегирование событий

### Каталог (один обработчик на контейнер)
```javascript
document.getElementById("catalog").addEventListener("click", (event) => {
  const button = event.target.closest("button[data-action]");
  if (!button) return;
  const card = button.closest(".track-card");
  const id = Number(card.dataset.trackId);
  const action = button.dataset.action;
  if (action === "play") player.playById(id);
  else if (action === "add") { /* добавить в плейлист */ }
});
```

### Почему именно так
- **Один слушатель** на `#catalog` обрабатывает все кнопки (требование «в каталоге один обработчик клика»).
- **`closest`** поднимается от кнопки к карточке и к самой кнопке.
- **`dataset.trackId` и `dataset.action`** дают идентификатор и тип действия без отдельных обработчиков.

Плейлист и проигрыватель также используют делегирование (`#playlist`, `#player`), а громкость — делегированный `input` по `#volumeSlider`.

---

## Громкость

```javascript
document.getElementById("player").addEventListener("input", (event) => {
  if (event.target.id === "volumeSlider") {
    player.volume = Number(event.target.value); // сеттер проверяет 0..100 и целое
    document.getElementById("volumeValue").textContent = String(player.volume);
  }
});
```
Сеттер `volume` игнорирует некорректные значения, поэтому «недопустимых» значений не возникает.

---

## Рендер и состояния

- `renderCatalog` очищает контейнер, строит карточки через `DocumentFragment`, выводит количество; при пустом результате — «Ничего не найдено».
- `renderPlaylist` показывает номер, название, исполнителя, длительность, кнопку удаления и сводку; при пустом плейлисте — «В плейлисте пока нет композиций».
- `renderPlayer` показывает текущую композицию, статус (`Играет`/`Пауза`/`Остановлено`), позицию `мм:сс / мм:сс`, кнопки и ползунок громкости. Кнопка воспроизведения меняет текст на «Пауза», когда играет (требование задания).

Все текстовые значения выводятся через `textContent`, идентификаторы — в `data-*`.

---

## Как запустить и проверить

1. Откройте `index.html` в браузере (двойной клик или File → Open).
2. Проверьте:
   - **Каталог**: кнопки «Воспроизвести» и «Добавить/В плейлисте»; один клик-обработчик на весь каталог.
   - **Поиск**: ввод с задержкой ~400 мс; ищет по названию и исполнителю.
   - **Фильтр по жанру** и **сортировка** (по названию/длительности) — исходный порядок каталога не меняется.
   - **Плейлист**: добавление/удаление, перерисовка, сводка по количеству и длительности.
   - **Проигрыватель**: «Предыдущая/Воспроизвести(Пауза)/Следующая», позиция растёт раз в секунду, по окончании — следующая композиция; переключение по кругу.
   - **Громкость**: ползунок 0–100, значение отображается рядом.
3. Убедитесь, что одновременно работает только один таймер (пауза останавливает рост позиции).

> Запуск через Node.js невозможен: код использует DOM (`document`, `addEventListener`, `setInterval` в браузере).