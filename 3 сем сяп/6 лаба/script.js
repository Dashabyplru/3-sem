// Лабораторная работа № 6. Деструктуризация

// Задача 1. Координаты мероприятия
const coordinates = [53.902284, 27.561831, 215];

let [latitude, longitude, altitude = 0] = coordinates;
console.log(latitude, longitude, altitude);

function showLocation(latitude, longitude, altitude) {
  console.log(`Координаты: ${latitude}, ${longitude}. Высота: ${altitude} м.`);
}
showLocation(...coordinates);

// Задача 2. Данные пользователя
const user = {
  id: 17,
  firstName: 'Анна',
  lastName: 'Ковалева',
  email: 'anna@example.com',
  role: 'student',
  isActive: true,
};

const { id: userId, firstName: name, lastName: surname, avatar = 'default-avatar.png', ...userDetails } = user;
console.log(userId, name, surname, avatar, userDetails);

const admin = {
  ...user,
  role: 'admin',
  permissions: ['read', 'create', 'edit'],
};
console.log(user);
console.log(admin);

// Задача 3. Обработка данных мероприятия
const event = {
  id: 101,
  title: 'Frontend Meetup',
  category: 'education',
  location: {
    building: {
      name: 'Главный корпус',
      address: {
        city: 'Минск',
        street: 'ул. Свердлова',
        buildingNumber: '13а',
      },
    },
    room: {
      number: '305',
      floor: 3,
    },
  },
  schedule: {
    date: '2026-10-15',
    time: {
      start: '18:00',
      end: '20:30',
    },
  },
  organizer: {
    profile: {
      firstName: 'Мария',
      lastName: 'Соколова',
      contacts: {
        email: 'maria@example.com',
        phone: '+375291234567',
      },
    },
  },
  participants: [
    { id: 1, name: 'Анна', status: 'confirmed' },
    { id: 2, name: 'Иван', status: 'waiting' },
    { id: 3, name: 'Ольга', status: 'confirmed' },
  ],
};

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
console.log(confirmedNames);

// Задача 4. Изменение вложенных настроек
const profile = {
  id: 7,
  name: 'Ирина',
  settings: {
    theme: 'light',
    language: 'ru',
    notifications: {
      email: true,
      push: true,
      sms: false,
    },
  },
};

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
console.log(profile);
console.log(updatedProfile);

// Задача 5. Обновление списка мероприятий
const events = [
  { id: 1, title: 'JavaScript Meetup', category: 'education', participants: 35 },
  { id: 2, title: 'University Run', category: 'sport', participants: 48 },
];

const newEvent = { id: 3, title: 'Design Workshop', category: 'education', participants: 20 };

const eventsWithNewEvent = [...events, newEvent];

function updateEvent(events, eventId, changes) {
  return events.map((ev) => (ev.id === eventId ? { ...ev, ...changes } : ev));
}

const updatedEvents = updateEvent(eventsWithNewEvent, 2, {
  title: 'Autumn University Run',
  participants: 55,
});
console.log(updatedEvents);
console.log(eventsWithNewEvent);

// Задача 6. Расчёт среднего значения
function calculateAverage(...values) {
  if (values.length === 0 || values.some((v) => typeof v !== 'number' || Number.isNaN(v))) {
    return 'Некорректные данные';
  }
  const sum = values.reduce((acc, v) => acc + v, 0);
  return sum / values.length;
}
console.log(calculateAverage(8, 9, 10));
console.log(calculateAverage(5, 7, 8, 10));

const grades = [8, 9, 10];
console.log(calculateAverage(...grades));

// Задача 7. Сложная вложенная деструктуризация
const data = {
  project: {
    info: {
      name: 'Digital Space',
      version: '2.4.0',
      authors: [
        { id: 1, profile: { name: 'Анна', contacts: { email: 'anna@example.com', social: { telegram: '@anna_dev' } } } },
        { id: 2, profile: { name: 'Иван', contacts: { email: 'ivan@example.com', social: { telegram: '@ivan_dev' } } } },
      ],
    },
    settings: {
      interface: {
        language: 'ru',
        theme: { name: 'dark', colors: { primary: '#6c5ce7' } },
      },
      features: { registration: true, notifications: true, analytics: false },
    },
    statistics: {
      users: { total: 1250, activity: { today: 145, week: 684, month: 1027 } },
    },
  },
};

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
console.log(projectName, version, firstAuthorName, firstAuthorEmail, firstAuthorTelegram, language, themeName, primaryColor, secondary, registration, notifications, totalUsers, activeToday, activeWeek, activeMonth);
console.log(otherAuthors);
