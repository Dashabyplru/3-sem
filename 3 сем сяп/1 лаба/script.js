//Задание 1
let a = 5;
let name = "Name";
let i = 0;
let double = 0.23;
let result = 1/0;
let answer = true;
let no = null; 
console.log(typeof double);

//Задание 2
/*let countWidth = 	Math.floor(45/5);
let countHeight = Math.floor(21/5);
let countAll = countWidth*countHeight;
console.log(`В четырехугольник поместится целых квадратов: ${countAll}`); //36*/

//Задание 3
/*let i = 2;
let a = ++i; //a=3 i=3 
let c = i--;
let b = i++;
console.log(`a = ${a}; b = ${b}`); //a = 3; b = 3
console.log(a==b); //true */

//Задание 4
/*console.log("Котик" > "котик" ? true : false); //false
console.log("Котик" > "китик" ? true : false); //false
console.log("Кот" > "Котик" ? true : false);  //false
console.log("Привет" > "Пока" ? true : false); //true
console.log(73 > "53" ? true : false); // true
console.log(false > 0 ? true : false); // false
console.log(54 > true ? true : false); // true
console.log(123 > false ? true : false); // true
console.log(true > "3" ? true : false); // false
console.log(3 > "5мм" ? true : false); // false
console.log(8 > "-2" ? true : false); // true
console.log(34 > "34" ? true : false); // false
console.log(null > undefined ? true : false); // false */

//Задание 5
/*let teacherName = "Кудлацкая Марина Федоровна".toLowerCase();
let userName = prompt("Введите имя преподавателя:", "");

if (userName) {
  let cleanedInput = userName.trim().toLowerCase();
  if (cleanedInput === teacherName) {
    alert("Введенные пользователем данные верные.");
  } else {
    alert("Данные не совпадают.");
  }
} else {
  alert("Вы ничего не ввели.");
}*/

//Задание 6
/*let passedRussian = true;
let passedMath = true;
let passedEnglish = true;

if (passedRussian && passedMath && passedEnglish) {
  console.log("Студент сдал все экзамены. Перевод на следующий курс.");
} else if (!passedRussian && !passedMath && !passedEnglish) {
  console.log("Студент не сдал ни одного экзамена. Отчисление.");
} else {
  console.log("Студент не сдал хотя бы один экзамен. Ожидает пересдача.");
}*/

//Задание 7
/*console.log(true+true);
console.log(0+"5");
console.log(5+"mm");
console.log(8/Infinity);
console.log(9*"\n9"); 
console.log(null-1); 
console.log("5"-2);
console.log("5px"-3);
console.log(true-3);
console.log(7||0);  */

//Задание 8
/*for(let i = 1; i < 11; i++){
  if(i%2 === 0){ 
     console.log(i+2);
  }
  else if(i%2 === 1){
    console.log(`${i}mm`);
  }
}*/

//Задание 9
/*const dayNum = parseInt(prompt("Введите номер дня недели от 1 до 7"));

const daysArray = ["пн","вт","ср","чт","пт","сб","вс"]; 
const dayArray = daysArray[dayNum - 1];
console.log(`Через массив ${dayMassive}`);

const daysObject = {
  1 : "пн",
  2 : "вт",
  3 : "ср",
  4 : "чт",
  5 : "пт",
  6 : "сб",
  7 : "вс"
}
const dayObject = daysObject[dayNum];
console.log(`Через объект ${dayObject}`); */

//Задание 10

/*function func(first = "default",second,third){
  return `${first} ${second} ${third}`;
}

const userInput = prompt("Введите 3 элемент");
console.log(func(undefined,"second",userInput));*/

//Задание 11

/*function paramsD(a,b){
  if(a === b){
    return 4 * a;
  }
  else{
    return a * b;
  }
}

const paramsE = function(a,b){
  return a === b ? 4 * a : a * b;
};

const paramsStrelka = (a,b) => a === b ? 4 * a : a * b;

let a = 5;
let b = 6;
console.log(paramsD(a,b));
console.log(paramsE(a,b));
console.log(paramsStrelka(a,b));*/

console.log(0&&false&&7);