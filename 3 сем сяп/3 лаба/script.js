  //Задание 1
//Создайте функцию mergeEventIds(firstSchedule, secondSchedule), 
//которая объединяет два массива и возвращает новый одномерный массив.

/*function mergeEventIds(firstSchedule, secondSchedule) {
  const combined = [...firstSchedule, ...secondSchedule];
  return combined.reduce((acc, currentArray) => {
    return currentArray.reduce((innerAcc, item) => {
      innerAcc.push(item);
      return innerAcc;
    }, acc);
  }, []);
}

const firstSchedule = [[101, 102], [103], [104, 105]];
const secondSchedule = [[201], [202, 203]];
console.log(mergeEventIds(firstSchedule, secondSchedule));*/

//Задание 2
//Создайте функцию sumParticipants(data), возвращающую сумму всех чисел в массиве.

/*const participants = [
  12,
  [5, 8],
  [3, [7, 10]],
  [],
];
function sumParticipants(data) {
  if (!Array.isArray(data)) return data;
  return data.reduce((acc, current) => {
    if (Array.isArray(current)) {
      return acc + sumParticipants(current);
    }
    return acc + current;
  }, 0);
}

console.log(sumParticipants(participants));
console.log(sumParticipants([]));*/

//Задание 3
//Создайте функцию groupAvailableEvents(events), которая:
//1. выбирает только мероприятия со свободными местами; 
//2. группирует их по категории; 
//3. возвращает объект, в котором ключ — название категории, а значение — массив соответствующих мероприятий.

/*function groupAvailableEvents(events) {
  const availableEvents = events.filter(event => event.participants < event.capacity);
  return availableEvents.reduce((acc, event) => {
    if (!acc[event.category]) {
      acc[event.category] = [];
    }
    acc[event.category].push({ ...event });
    return acc;
  }, {});
}

const events = [
  { title: 'Frontend Meetup', category: 'education', participants: 45, capacity: 60 },
  { title: 'Campus Run', category: 'sport', participants: 30, capacity: 30 },
  { title: 'JavaScript Workshop', category: 'education', participants: 18, capacity: 25 },
  { title: 'Music Evening', category: 'culture', participants: 70, capacity: 100 },
];
console.log(groupAvailableEvents(events));*/

//Задание 4
//Создайте функцию analyzeEventTitle(title), принимающую название мероприятия в виде строки. Функция должна:
//1. удалить пробелы в начале и конце строки;
//2. разделить строку на отдельные слова;
//3. удалить пустые элементы, появившиеся из-за нескольких пробелов;
//4. определить количество слов; 
//5. найти самое длинное слово;
//6. вычислить среднюю длину слова;
//7. вернуть результаты в виде объекта.

/*function analyzeEventTitle(title) {
  const trimmed = title.trim();
  const words = trimmed.split(' ').filter(word => word.length > 0);
  const wordCount = words.length;
  const longestWord = words.reduce((max, word) => word.length > max.length ? word : max, "");
  const totalLength = words.reduce((sum, word) => sum + word.length, 0);
  const averageLength = wordCount > 0 ? totalLength / wordCount : 0;
  return {
    wordCount,
    longestWord,
    averageLength
  };
}

console.log(analyzeEventTitle('  JavaScript   for modern interfaces  '));*/

//Задание 5
//Создайте функцию mergeSettings(), принимающую произвольное количество объектов
//и возвращающую новый объект со всеми настройками.
function mergeSettings(...args) {
  return Object.assign({}, ...args);
}

const defaultSettings = { theme: 'light', language: 'ru', pageSize: 10 };
const userSettings = { theme: 'dark', pageSize: 20 };
const sessionSettings = { language: 'en' };

const result = mergeSettings(defaultSettings, userSettings, sessionSettings);
console.log(result);
console.log(mergeSettings());

//Задание 6
//Создайте функцию createStorageBar(used, limit, length),
//формирующую текстовый индикатор использования хранилища.
//Создайте функцию createStorageReport(storages, length),
//которая принимает массив облачных хранилищ и возвращает массив строк с названием пользователя, 
//индикатором и процентом использования.
/*function createStorageBar(used, limit, length) {
  if (
    typeof used !== 'number' || typeof limit !== 'number' || typeof length !== 'number' ||
    used < 0 || limit <= 0 || used > limit || length <= 0 || !Number.isInteger(length)
  ) {
    return 'Некорректные данные';
  }
  const filledCount = Math.round((used / limit) * length);
  const emptyCount = length - filledCount;
  return '#'.repeat(filledCount) + '-'.repeat(emptyCount);
}

function createStorageReport(storages, length) {
  return storages.map(storage => {
    const bar = createStorageBar(storage.used, storage.limit, length);
    if (bar === 'Некорректные данные') {
      return `${storage.user}: Некорректные данные`;
    }
    const percent = Math.round((storage.used / storage.limit) * 100);
    return `${storage.user}: ${bar} ${percent}%`;
  });
}

const storages = [
  { user: 'Анна', used: 45, limit: 60 },
  { user: 'Максим', used: 100, limit: 100 },
  { user: 'Олег', used: -5, limit: 50 }
];
console.log(createStorageReport(storages, 10.1));*/

const storages = [
  { user: 'Анна', used: 45, limit: 60 },
  { user: 'Максим', used: 100, limit: 100 },
  { user: 'Олег', used: -5, limit: 50 }
];

function func(storages){
  return Object.assign({},storages[1]);
}

console.log(func(storages));