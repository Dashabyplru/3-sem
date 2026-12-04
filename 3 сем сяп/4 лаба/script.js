//Задание 1
//Создайте коллекцию Set, содержащую категории мероприятий.
/*const categories = new Set();
function addCategory(category) {
    categories.add(category);
}
function removeCategory(category) {
    categories.delete(category);
}
function hasCategory(category) {
    return categories.has(category);
}
function getCategoriesCount() {
    return categories.size;
}
function getCategories(){
	return[...categories].sort((a,b) => a.localeCompare(b,'ru'));
}
addCategory('Спорт');
addCategory('Образование');
addCategory('Развлечения');
addCategory('Спорт');
console.log(getCategoriesCount()); // 3
console.log(getCategories());      // ['Образование', 'Развлечения', 'Спорт']
console.log(hasCategory('Спорт')); // true
removeCategory('Спорт');
console.log(hasCategory('Спорт')); // false */

//Задание 2
//Создайте массив объектов:
//С помощью методов массивов реализуйте функции, которые:
//• находят мероприятие по id; 
//• возвращают только активные мероприятия; 
//• фильтруют мероприятия по категории; 
//• проверяют, есть ли мероприятия без участников; 
//• сортируют мероприятия по количеству участников; 
//• возвращают массив названий мероприятий; 
//• вычисляют общее количество участников. 

/*const events = [
  { id: 1, title: 'Вечер настольных игр', category: 'Развлечения', participants: 24, isActive: true },
  { id: 2, title: 'Frontend Meetup',       category: 'Образование', participants: 40, isActive: true },
  { id: 3, title: 'Осенний забег',         category: 'Спорт',       participants: 18, isActive: false },
];
const findEventById = (id) => events.find(e => e.id === id);
const getActiveEvents = () => events.filter(e => e.isActive);
const getEventsByCategory = (category) => events.filter(e => e.category === category);
const hasEventsWithoutParticipants = () => events.some(e => e.participants === 0);
const sortByParticipants = () => [...events].sort((a, b) => a.participants - b.participants);
const getEventTitles = () => events.map(e => e.title);
const getTotalParticipants = () => events.reduce((sum, e) => sum + e.participants, 0);

console.log(findEventById(2));
console.log(getActiveEvents());
console.log(getEventsByCategory('Спорт'));
console.log(hasEventsWithoutParticipants()); // false
console.log(sortByParticipants().map(e => e.participants)); // [18, 24, 40]
console.log(getEventTitles());
console.log(getTotalParticipants()); // 82 */

//Задание 3
//Создайте коллекцию Map, в которой:
//• ключ — идентификатор мероприятия; 
//• значение — объект с информацией о регистрации. 
//Реализуйте функции, которые:
//• добавляют мероприятие в список регистраций; 
//• проверяют наличие регистрации по id; 
//• удаляют регистрацию; 
//• изменяют количество участников; 
//• изменяют стоимость билета; 
//• возвращают количество зарегистрированных мероприятий; 
//• вычисляют общее количество билетов; 
//• рассчитывают итоговую стоимость всех регистраций. 

/*const registrations = new Map();

registrations.set(1, {
  title: 'Вечер настольных игр',
  participants: 2,
  price: 10,
});
// Добавить мероприятие (при повторе — увеличить участников)
function addRegistration(id, info) {
  if (registrations.has(id)) {
    const existing = registrations.get(id);
    existing.participants += info.participants ?? 1;
  } else {
    registrations.set(id, { ...info });
  }
}

const hasRegistration = (id) => registrations.has(id);
const removeRegistration = (id) => registrations.delete(id);
function updateParticipants(id, participants) {
  const reg = registrations.get(id);
  if (reg) reg.participants = participants;
}
function updatePrice(id, price) {
  const reg = registrations.get(id);
  if (reg) reg.price = price;
}
const getRegistrationsCount = () => registrations.size;
const getTotalTickets = () =>
  [...registrations.values()].reduce((sum, r) => sum + r.participants, 0);
const getTotalCost = () =>
  [...registrations.values()].reduce((sum, r) => sum + r.participants * r.price, 0);
addRegistration(2, { title: 'Frontend Meetup', participants: 3, price: 15 });
addRegistration(1, { title: 'Вечер настольных игр', participants: 2, price: 10 }); // увеличит до 4
console.log(registrations.get(1)); // participants: 4
console.log(getRegistrationsCount()); // 2
console.log(getTotalTickets());       // 7
console.log(getTotalCost());          // 4*10 + 3*15 = 85 */

//Задание 4
//Выполните следующие действия:
//• получите названия категорий через Object.keys; 
//• получите количество мероприятий через Object.values; 
//• сформируйте строки вида Образование: 12 через Object.entries; 
//• найдите общее количество мероприятий; 
//• создайте новый объект, содержащий только категории, в которых больше 10 мероприятий. 

/*const statistics = {
  education: 12,
  sport: 8,
  entertainment: 15,
};

const ruNames = {
  education: 'Образование',
  sport: 'Спорт',
  entertainment: 'Развлечения',
};

const keys = Object.keys(statistics);          // ['education', 'sport', 'entertainment']
const values = Object.values(statistics);      // [12, 8, 15]
const lines = Object.entries(statistics)
  .map(([key, value]) => `${ruNames[key] ?? key}: ${value}`);
console.log(lines);
const total = Object.values(statistics).reduce((s, v) => s + v, 0); // 35
const filtered = Object.fromEntries(
  Object.entries(statistics).filter(([, v]) => v > 10)
);
console.log(filtered); // { education: 12, entertainment: 15 }*/

//Задание 5
//Создайте функцию getEventStatistics(event), принимающую объект мероприятия и возвращающую результат расчёта
const cache = new WeakMap();

function getEventStatistics(event) {
  if (cache.has(event)) {
    console.log('Результат получен из кеша');
    return cache.get(event);
  }

  console.log('Выполняется расчёт');
  const capacity = 40; // вместимость площадки
  const availablePlaces = Math.max(0, capacity - event.participants);
  const occupancyPercent = Math.round((event.participants / capacity) * 100);

  const result = { availablePlaces, occupancyPercent };
  cache.set(event, result);
  return result;
}

const event = { id: 1, title: 'Вечер настольных игр', participants: 24 };

getEventStatistics(event);        // Выполняется расчёт
getEventStatistics(event);        // Результат получен из кеша

getEventStatistics({ ...event }); // Выполняется расчёт — новый объект  

const map = new Map();

map.set(1,"Markhel");
map.set(2,"Darya");
map.set(3,"Sergeevna");

for(let i =1;i<4; i++){
  if(map.get(i) == "Darya"){
    console.log(i);
  }
}