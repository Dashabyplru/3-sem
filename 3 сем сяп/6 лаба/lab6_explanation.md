# Лабораторная работа № 6. Деструктуризация — пошаговое описание решения

Этот файл объясняет, что написано в `script.js`, как работает каждая задача и почему реализовано именно так, а не иначе.

---

## Задача 1. Координаты мероприятия

### Что требуется
Из массива координат `[широта, долгота, высота]` с помощью деструктуризации получить отдельные переменные, предусмотреть значение по умолчанию для высоты и вывести координаты через функцию, в которую массив передаётся оператором расширения.

### Код
```javascript
const coordinates = [53.902284, 27.561831, 215];

let [latitude, longitude, altitude = 0] = coordinates;
console.log(latitude, longitude, altitude);

function showLocation(latitude, longitude, altitude) {
  console.log(`Координаты: ${latitude}, ${longitude}. Высота: ${altitude} м.`);
}
showLocation(...coordinates);
```

### Пошагово как работает
1. `let [latitude, longitude, altitude = 0] = coordinates;` — массив распаковывается по порядку: первый элемент → `latitude`, второй → `longitude`, третий → `altitude`.
2. `= 0` у `altitude` — значение по умолчанию: если массив короткий (высоты нет), `altitude` станет `0`.
3. `showLocation(...coordinates)` — оператор расширения разворачивает массив в три отдельных аргумента функции.

### Почему именно так
- **Деструктуризация массива** короче и нагляднее, чем `coordinates[0]`, `coordinates[1]`.
- **Значение по умолчанию** защищает от `undefined`, если высота отсутствует.
- **`...coordinates`** позволяет передать массив как набор аргументов без ручного перечисления.

---

## Задача 2. Данные пользователя

### Что требуется
Из объекта `user` извлечь и переименовать часть свойств, задать значение по умолчанию для отсутствующего `avatar`, собрать остаток в `userDetails`, а затем создать новый объект `admin` через оператор расширения, не меняя исходный `user`.

### Код
```javascript
const { id: userId, firstName: name, lastName: surname, avatar = 'default-avatar.png', ...userDetails } = user;
console.log(userId, name, surname, avatar, userDetails);

const admin = {
  ...user,
  role: 'admin',
  permissions: ['read', 'create', 'edit'],
};
console.log(user);
console.log(admin);
```

### Пошагово как работает
1. `id: userId` — свойство `id` сохраняется в переменную `userId` (переименование).
2. `firstName: name`, `lastName: surname` — аналогичное переименование.
3. `avatar = 'default-avatar.png'` — свойства `avatar` в объекте нет, поэтому берётся значение по умолчанию.
4. `...userDetails` — все оставшиеся свойства (`email`, `role`, `isActive`) собираются в новый объект.
5. `admin = { ...user, role: 'admin', permissions: [...] }` — копия `user`, у которой `role` переопределён, и добавлено новое свойство.

### Почему именно так
- **Переименование** через `ключ: имя` делает код читаемым (`name` вместо `firstName`).
- **Остаточный элемент `...userDetails`** собирает «хвост» свойств, не перечисленных явно.
- **Оператор расширения** создаёт новый объект; `role` записан после `...user`, поэтому перекрывает исходное `'student'`. Исходный `user` не меняется.

---

## Задача 3. Обработка данных мероприятия

### Что требуется
Из глубоко вложенного объекта `event` одной операцией извлечь идентификатор, название, адрес, время, организатора и участников; сформировать строку и получить имена только подтверждённых участников, используя деструктуризацию прямо в параметрах `filter`/`map`.

### Код (ключевая часть)
```javascript
const {
  id: eventId,
  title: eventTitle,
  location: {
    building: {
      name: buildingName,
      address: { city, street, buildingNumber },
    },
    room: { number: roomNumber, floor },
  },
  schedule: { date, time: { start, end } },
  organizer: { profile: { firstName: organizerFirstName, lastName: organizerLastName, contacts: { email: organizerEmail } } },
  participants,
} = event;

const [y, m, d] = date.split('-');
console.log(`${eventTitle} пройдёт ${d}.${m}.${y} с ${start} до ${end} по адресу: ${city}, ${street}, ${buildingNumber}, ${buildingName}, аудитория ${roomNumber}. Организатор: ${organizerFirstName} ${organizerLastName}.`);

const confirmedNames = participants
  .filter(({ status }) => status === 'confirmed')
  .map(({ name }) => name);
```

### Пошагово как работает
1. Вложенные блоки `{ ... }` повторяют структуру объекта и «достают» значения с любого уровня глубины.
2. Переименования (`id: eventId`, `title: eventTitle`) делают имена переменных осмысленными.
3. `date.split('-')` даёт массив `[год, месяц, день]`, который сразу распаковывается в `y, m, d` — так дата форматируется в `дд.мм.гггг`.
4. `.filter(({ status }) => ...)` — деструктуризация в параметре: из каждого участника берётся только `status`.
5. `.map(({ name }) => name)` — из каждого подтверждённого участника берётся только `name`.

### Почему именно так
- **Вложенная деструктуризация** избавляет от длинных цепочек `event.location.building.address.city`.
- **Деструктуризация в параметрах** `filter`/`map` — требование задания и компактная запись.
- **`map`/`filter` не мутируют** исходный массив участников.

---

## Задача 4. Изменение вложенных настроек

### Что требуется
Создать копию объекта `profile`, изменив имя, тему и push-уведомления на каждом уровне вложенности, не затрагивая оригинал.

### Код
```javascript
const updatedProfile = {
  ...profile,
  name: 'Ирина Петрова',
  settings: {
    ...profile.settings,
    theme: 'dark',
    notifications: {
      ...profile.settings.notifications,
      push: false,
    },
  },
};
```

### Пошагово как работает
1. `...profile` — копия верхнего уровня, `name` переопределяется.
2. `settings: { ...profile.settings, theme: 'dark', ... }` — новый объект настроек (копия + изменённая тема).
3. `notifications: { ...profile.settings.notifications, push: false }` — новый объект уведомлений с отключённым push.

### Почему именно так
Оператор расширения даёт **поверхностную** копию. Чтобы изменение вложенного свойства (`push`) не затронуло оригинал, нужно копировать **каждый изменяемый уровень**. Поэтому `...` применяется трижды: на уровне `profile`, `settings` и `notifications`.

---

## Задача 5. Обновление списка мероприятий

### Что требуется
Добавить новое мероприятие в массив и создать функцию `updateEvent`, которая возвращает новый массив с обновлённым объектом, не меняя исходные данные.

### Код
```javascript
const eventsWithNewEvent = [...events, newEvent];

function updateEvent(events, eventId, changes) {
  return events.map((ev) => (ev.id === eventId ? { ...ev, ...changes } : ev));
}

const updatedEvents = updateEvent(eventsWithNewEvent, 2, {
  title: 'Autumn University Run',
  participants: 55,
});
```

### Пошагово как работает
1. `[...events, newEvent]` — новый массив: старые элементы + новый.
2. `updateEvent` перебирает массив через `map`:
   - если `ev.id === eventId` — возвращает новый объект `{ ...ev, ...changes }` (копия + изменения);
   - иначе — возвращает исходный объект без изменений.
3. `map` формирует новый массив; исходный `eventsWithNewEvent` и его объекты не мутируются.

### Почему именно так
- **`map` + расширение** — стандартный иммутабельный способ обновить элемент.
- **`changes` после `...ev`** перекрывает только переданные свойства, остальные сохраняются.
- Новый объект создаётся только для нужного мероприятия, что видно по выводу оригинала после вызова.

---

## Задача 6. Расчёт среднего значения

### Что требуется
Функция `calculateAverage(...values)` принимает произвольное число аргументов, проверяет данные и возвращает среднее арифметическое либо строку `'Некорректные данные'`.

### Код
```javascript
function calculateAverage(...values) {
  if (values.length === 0 || values.some((v) => typeof v !== 'number' || Number.isNaN(v))) {
    return 'Некорректные данные';
  }
  const sum = values.reduce((acc, v) => acc + v, 0);
  return sum / values.length;
}
console.log(calculateAverage(8, 9, 10));      // 9
console.log(calculateAverage(5, 7, 8, 10));   // 7.5

const grades = [8, 9, 10];
console.log(calculateAverage(...grades));     // 9
```

### Пошагово как работает
1. `...values` — остаточный параметр: все аргументы собираются в массив.
2. Проверка: массив не пуст и все элементы — числа (и не `NaN`). Иначе возвращается сообщение об ошибке.
3. `reduce` суммирует значения, результат делится на количество.

### Почему именно так
- **Остаточные параметры** позволяют принимать любое число оценок.
- **`reduce`** — требование задания для суммы.
- **Проверки** защищают от пустого ввода и нечисловых значений (деление на ноль / `NaN`).
- **Оператор расширения** `...grades` показывает передачу массива как отдельных аргументов.

---

## Задача 7. Сложная вложенная деструктуризация

### Что требуется
Одной операцией деструктуризации извлечь множество значений с разных уровней объекта `data`, включая первый элемент массива авторов, остальных авторов, значения по умолчанию и статистику.

### Код (ключевая часть)
```javascript
const {
  project: {
    info: {
      name: projectName,
      version,
      authors: [firstAuthor, ...otherAuthors],
    },
    settings: {
      interface: {
        language,
        theme: { name: themeName, colors: { primary: primaryColor, secondary = '#ffffff' } },
      },
      features: { registration, notifications },
    },
    statistics: { users: { total: totalUsers, activity: { today: activeToday, week: activeWeek, month: activeMonth } } },
  },
} = data;

const { profile: { name: firstAuthorName, contacts: { email: firstAuthorEmail, social: { telegram: firstAuthorTelegram } } } } = firstAuthor;
```

### Пошагово как работает
1. Вложенные объекты разбираются по уровням: `project → info/settings/statistics → …`.
2. `authors: [firstAuthor, ...otherAuthors]` — массив авторов: первый → `firstAuthor`, остальные → `otherAuthors`.
3. `secondary = '#ffffff'` — цвета `secondary` в объекте нет, берётся значение по умолчанию.
4. Отдельной операцией из `firstAuthor` достаются имя, почта и Telegram.

### Почему именно так
- Одна большая деструктуризация показывает полный контроль над структурой данных.
- **Rest в массиве** удобно отделяет «главный» элемент от остальных.
- **Значение по умолчанию** для отсутствующего цвета предотвращает `undefined`.

---

## Как запустить и проверить

### Способ 1. Через Node.js (консоль)
1. Проверьте Node.js: `node -v`.
2. Перейдите в папку: `cd "G:\2 курс\3 сем сяп\6 лаба"`.
3. Запустите: `node script.js`.
4. Ожидаемый вывод содержит:
   - координаты `53.902284 27.561831 215` и строку `Координаты: ... Высота: 215 м.`;
   - `userId name surname avatar userDetails`, затем исходный `user` (роль `student`) и `admin` (роль `admin`);
   - строку мероприятия и массив подтверждённых имён `[ 'Анна', 'Ольга' ]`;
   - исходный `profile` без изменений и `updatedProfile` с `Ирина Петрова`, `dark`, `push: false`;
   - обновлённый массив мероприятий и неизменённый исходный;
   - `9` и `7.5` для средних;
   - значения проекта и массив `otherAuthors`.

### Способ 2. Через браузер (HTML)
Все задачи не требуют DOM и работают в Node.js. При желании откройте `index.html`, подключающий `script.js`, — результаты появятся в консоли браузера (F12 → Console).