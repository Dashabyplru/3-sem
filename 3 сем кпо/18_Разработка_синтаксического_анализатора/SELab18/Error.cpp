#include "stdafx.h"
#include "Error.h"

namespace Error
{
    // серии ошибок:   0 - 99   - системные ошибки
    //                100 - 109 - ошибки параметров
    //                110 - 119 - ошибки открытия и чтения файлов
    //                200 - 209 - ошибки лексического анализа (лаб.17-2)
    //                210 - 219 - предупреждения лексического анализа (лаб.17-2)
    //                600 - 699 - ошибки синтаксического анализа (лаб.18, GRB_ERROR_SERIES)
    // Всего элементов таблицы: ERROR_MAX_ENTRY = 1000
    ERROR errors[ERROR_MAX_ENTRY] =
    {
        // ---- 0 - 9: системные ----
        ERROR_ENTRY(0, "Недопустимый код ошибки"),
        ERROR_ENTRY(1, "Системный сбой"),
        ERROR_ENTRY_NODEF(2), ERROR_ENTRY_NODEF(3), ERROR_ENTRY_NODEF(4), ERROR_ENTRY_NODEF(5),
        ERROR_ENTRY_NODEF(6), ERROR_ENTRY_NODEF(7), ERROR_ENTRY_NODEF(8), ERROR_ENTRY_NODEF(9),

        // ---- 10 - 99 ----
        ERROR_ENTRY_NODEF10(10), ERROR_ENTRY_NODEF10(20), ERROR_ENTRY_NODEF10(30),
        ERROR_ENTRY_NODEF10(40), ERROR_ENTRY_NODEF10(50), ERROR_ENTRY_NODEF10(60),
        ERROR_ENTRY_NODEF10(70), ERROR_ENTRY_NODEF10(80), ERROR_ENTRY_NODEF10(90),

        // ---- 100 - 109: параметры командной строки ----
        ERROR_ENTRY(100, "Параметр -in должен быть задан"),
        ERROR_ENTRY_NODEF(101), ERROR_ENTRY_NODEF(102), ERROR_ENTRY_NODEF(103),
        ERROR_ENTRY(104, "Превышена длина входного параметра"),
        ERROR_ENTRY_NODEF(105), ERROR_ENTRY_NODEF(106), ERROR_ENTRY_NODEF(107),
        ERROR_ENTRY_NODEF(108), ERROR_ENTRY_NODEF(109),

        // ---- 110 - 119: файлы ----
        ERROR_ENTRY(110, "Ошибка при открытии файла с исходным кодом (-in)"),
        ERROR_ENTRY(111, "Недопустимый символ в исходном файле (-in)"),
        ERROR_ENTRY(112, "Ошибка при создании файла протокола (-log)"),
        ERROR_ENTRY(113, "Ошибка при создании файла выходного текста (-out)"),    // проектное дополнение (лаб.15)
        ERROR_ENTRY(114, "Превышен максимальный размер исходного текста (1 МБ)"), // проектное дополнение
        ERROR_ENTRY_NODEF(115), ERROR_ENTRY_NODEF(116), ERROR_ENTRY_NODEF(117),
        ERROR_ENTRY_NODEF(118), ERROR_ENTRY_NODEF(119),

        // ---- 120 - 199 ----
        ERROR_ENTRY_NODEF10(120), ERROR_ENTRY_NODEF10(130), ERROR_ENTRY_NODEF10(140),
        ERROR_ENTRY_NODEF10(150), ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170),
        ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190),

        // ---- 200 - 209: ошибки лексического анализа (расширение таблицы лаб.14) ----
        ERROR_ENTRY(200, "Недопустимая лексема: фрагмент не распознан"),
        ERROR_ENTRY(201, "Превышен максимальный размер таблицы лексем"),
        ERROR_ENTRY(202, "Превышено максимальное количество идентификаторов (2^16)"),
        ERROR_ENTRY(203, "Незакрытый строковый литерал (нет закрывающей кавычки)"),
        ERROR_ENTRY(204, "Превышено максимальное количество функций (2^16)"),
        ERROR_ENTRY(205, "Превышено количество идентификаторов в функции (2^16)"),
        ERROR_ENTRY(206, "Превышен размер таблицы идентификаторов"),
        ERROR_ENTRY_NODEF(207), ERROR_ENTRY_NODEF(208), ERROR_ENTRY_NODEF(209),

        // ---- 210 - 219: предупреждения (правила 2, 9, 10 списка семантики) ----
        ERROR_ENTRY(210, "Идентификатор усечен до 5 символов"),
        ERROR_ENTRY(211, "Строковый литерал усечен до 255 символов"),
        ERROR_ENTRY(212, "Целочисленный литерал приведен к границе диапазона"),
        ERROR_ENTRY_NODEF(213), ERROR_ENTRY_NODEF(214), ERROR_ENTRY_NODEF(215),
        ERROR_ENTRY_NODEF(216), ERROR_ENTRY_NODEF(217), ERROR_ENTRY_NODEF(218),
        ERROR_ENTRY_NODEF(219),

        // ---- 220 - 299 ----
        ERROR_ENTRY_NODEF10(220), ERROR_ENTRY_NODEF10(230), ERROR_ENTRY_NODEF10(240),
        ERROR_ENTRY_NODEF10(250), ERROR_ENTRY_NODEF10(260), ERROR_ENTRY_NODEF10(270),
        ERROR_ENTRY_NODEF10(280), ERROR_ENTRY_NODEF10(290),

        // ---- 300 - 599 ----
        ERROR_ENTRY_NODEF100(300), ERROR_ENTRY_NODEF100(400), ERROR_ENTRY_NODEF100(500),

        // ---- 600 - 699: синтаксические ошибки (лаб.18) ----
        ERROR_ENTRY(600, "Неверная структура программы"),
        ERROR_ENTRY(601, "Ошибочный оператор"),
        ERROR_ENTRY(602, "Ошибка в выражении"),
        ERROR_ENTRY(603, "Ошибка в параметрах функции"),
        ERROR_ENTRY(604, "Ошибка в параметрах вызываемой функции"),
        ERROR_ENTRY_NODEF(605), ERROR_ENTRY_NODEF(606), ERROR_ENTRY_NODEF(607),
        ERROR_ENTRY_NODEF(608), ERROR_ENTRY_NODEF(609),
        ERROR_ENTRY_NODEF10(610), ERROR_ENTRY_NODEF10(620), ERROR_ENTRY_NODEF10(630),
        ERROR_ENTRY_NODEF10(640), ERROR_ENTRY_NODEF10(650), ERROR_ENTRY_NODEF10(660),
        ERROR_ENTRY_NODEF10(670), ERROR_ENTRY_NODEF10(680), ERROR_ENTRY_NODEF10(690),

        // ---- 700 - 999 ----
        ERROR_ENTRY_NODEF100(700), ERROR_ENTRY_NODEF100(800), ERROR_ENTRY_NODEF100(900)
    };

    ERROR geterror(int id)
    {
        // допустимый диапазон: 0 < id < ERROR_MAX_ENTRY, иначе ошибка с кодом 0
        if (id <= 0 || id >= ERROR_MAX_ENTRY) return errors[0];
        ERROR e = errors[id];
        if (e.id < 0) e.id = id;      // элемент-заготовка ERROR_ENTRY_NODEF: код = индекс
        return e;
    }

    ERROR geterrorin(int id, int line, int col)
    {
        ERROR e = geterror(id);
        e.inext.line = (short)line;   // -1 - координат нет
        e.inext.col = (short)col;
        return e;
    }
};
