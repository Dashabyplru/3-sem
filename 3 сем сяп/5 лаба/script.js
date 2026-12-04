// Задача 1. Функция debounce для строки поиска
//Когда пользователь печатает в поиске, функция поиска не должна запускаться при каждом вводе символа.
//Она должна запускаться один раз — через 500 мс после последнего ввода.
/*function debounce(callback, delay) {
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

function searchEvents(query) {
  console.log(`Выполняется поиск: ${query}`);
}*/

// Пример использования (консоль)
/*const debouncedSearch = debounce(searchEvents, 500);
debouncedSearch('j');
debouncedSearch('ja'); 
debouncedSearch('javascript');*/

// Пример с полем ввода
/*const searchInput = document.querySelector('#search');
const handleSearch = debounce(searchEvents, 500);
if (searchInput) {
  searchInput.addEventListener('input', (event) => {
    handleSearch(event.target.value);
  });
} */

// Задача 2. Ограничение количества вызовов функции
//Функцию можно вызвать много раз, но `callback` должен выполниться только при первом вызове.
//Результат первого вызова должен возвращаться при всех последующих вызовах.

function once(callback) {
  let called = false;
  let result;

  return function (...args) {
    if (!called) {
      called = true;
      result = callback.apply(this, args);
      return result;
    }
    return result;
  };
}

// Примеры проверки
function submitForm() {
  console.log('Форма отправлена');
}

const submitOnce = once(submitForm);
submitOnce();
submitOnce();
submitOnce();

/*const initialize = once(() => {
  return 'Приложение инициализировано';
});

console.log(initialize());
console.log(initialize());*/

// Задача 3. Каррированная функция фильтрации
//Создать функцию `filterBy(property)(value)(items)`, которая фильтрует массив объектов по свойству.
//Каждый вызов возвращает функцию для следующего шага.

/*function filterBy(property) {
  return function (value) {
    return function (items) {
      if (!Array.isArray(items)) {
        return [];
      }
      return items.filter((item) => item[property] === value);
    };
  };
}

// Пример использования
const events = [
  {
    id: 1,
    title: 'JavaScript Meetup',
    category: 'education',
    isActive: true,
  },
  {
    id: 2,
    title: 'University Run',
    category: 'sport',
    isActive: false,
  },
  {
    id: 3,
    title: 'React Workshop',
    category: 'education',
    isActive: true,
  },
];

const filterByCategory = filterBy('category');
const filterEducationEvents = filterByCategory('education');
console.log(filterEducationEvents(events)); */

// Задача 4. Генератор порций данных
//Создать функцию-генератор `createBatches(items, batchSize)`, которая по очереди отдаёт части массива заданного размера через `yield`.

function* createBatches(items, batchSize) {
  if (!Array.isArray(items)) {
    return;
  }
  if (!Number.isInteger(batchSize) || batchSize <= 0) {
    return;
  }

  let index = 0;
  const length = items.length;

  while (index < length) {
    const batch = items.slice(index, index + batchSize);
    index += batchSize;
    yield batch;
  }
}

// Пример использования
const users = [
  'Анна',
  'Иван',
  'Мария',
  'Алексей',
  'Ольга',
  'Максим',
  'Елена',
];

const batches = createBatches(users, 3);
console.log(batches.next());
console.log(batches.next());
console.log(batches.next());
console.log(batches.next());

for (const batch of createBatches(users, 3)) {
  console.log('Обрабатывается порция:', batch);
} 

// Задача 5. Обработчики кнопок с параметрами
//Создать функцию `createRegistrationHandler(eventId, callback)`, которая возвращает обработчик клиента.
//Обработчик должен вызывать `callback` с сохранённым `eventId` и объектом события.

/*function createRegistrationHandler(eventId, callback) {
  return function (event) {
    callback(eventId, event);
  };
}

function registerForEvent(eventId) {
  console.log(`Регистрация на мероприятие ${eventId}`);
}

const handleFirstEvent = createRegistrationHandler(101, registerForEvent);
const handleSecondEvent = createRegistrationHandler(205, registerForEvent);

handleFirstEvent();
handleSecondEvent(); */


