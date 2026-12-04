//Задание 1
//Функция принимает три аргумента: оператор (строка) и два операнда (числа);
// возвращает результат вычисления. Допишите функцию, которая может принимать операторы +, -, *, /. 
/*function basicOperation(operation, value1, value2) {
    switch(operation){
        case '+':
            return value1 + value2;
        case '-':
            return value1 - value2;
        case '*':
            return value1 * value2;
        case '/':
            return value1 / value2;    
    }
}
console.log(basicOperation('+', 5, 10)); // result = 15*/

//Задание 2
//Реализовать функцию, которая принимает число n и возвращает сумму кубов всех чисел до n включительно. 
/*function qube(n){
    let sum = 0;
    for(let i = 1;i<=n;i++){
        sum += i**3;
    }
    return sum;
}
console.log(qube(3));*/

//Задание 3
//Реализовать функцию, которая принимает один аргумент – массив чисел
// и возвращает среднее арифметическое всех элементов массив
/*function getSrednee(arr){
    if(arr.length === 0){return 0};
    let sum = 0;
    for(let i = 0;i<arr.length;i++){
        sum += arr[i];
    }
    return sum / arr.length;
}

console.log(getSrednee([1,2,3,4,5]));*/

//Задание 4
//Реализовать функцию, которая получает строку str, 
//переворачивает ее и возвращает строку, состоящую только из символов английского алфавита.
/*function reverse(str) {
    let result = "";
    for (let i = str.length - 1; i >= 0; i--) {
        if ((str[i] >= "a" && str[i] <= "z") || (str[i] >= "A" && str[i] <= "Z") || str[i] === "  ") {
            result += str[i];
        }
    }
    return result;
}
console.log(reverse("JavaScript"));       // "tpircSavaJ"
console.log(reverse("JavaScr53э? ipt"));  // " tpircSavaJ" */

//Задание 5
//Напишите функцию, которая принимает целое число n и строку s
// в качестве параметров и возвращает строку s, повторяющуюся ровно n раз.
/*function repeat(n, str) {
    let result = "";
    for (let i = 0; i < n; i++) {
        result += str;
    }

    return result;
}
console.log(repeat(3, "JS")); // "JSJSJS" */

//Задание 6
//Напишите функцию, которая принимает два массива строк arr1 и arr2. 
//Функция возвращает массив arr3, которые содержит строки из arr1, но не входящие в arr2.
/*function getDiff(arr1, arr2) {
    let arr3 = [];
    for (let i = 0; i < arr1.length; i++) {
        if (!arr2.includes(arr1[i])) {
            arr3.push(arr1[i]);
        }
    }
    return arr3;
}
let list1 = ["apple", "banana", "orange", "kiwi"];
let list2 = ["banana", "kiwi", "grape"];
console.log(getDiff(list1, list2)); // ["apple", "orange"] */


/*const func = function(a,n){
    return a**n; //Math.pow(a,n);
}
console.log(func(5,2));*/

function funs1(arr){
    let k = 0;
    for(let i = 0;i < arr.length;i++){
        if(arr[i].length > 5){
            k++;
        }
    }
    return k;
}

let list1 = ["apple", "banana", "orange", "kiwi"];
console.log(funs1(list1));