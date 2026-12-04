#pragma once
#include "Error.h"

#define IN_MAX_LEN_TEXT 1024*1024        // максимальный размер исходного кода = 1MB
#define IN_CODE_ENDL '\n'                // символ конца строки
#define IN_CODE_SEP  '|'                 // внутренний маркер конца строки (лекция 13)

// таблица проверки входной информации, индекс = код символа (Windows-1251)
// IN::F - запрещенный символ, IN::T - разрешенный символ, IN::I - игнорировать,
// 0 <= значение < 256 - вводится данное значение (замена символа).
// ВНИМАНИЕ: T/F/I объявлены внутри struct IN, поэтому обращение IN::T (как на слайде), а не In::T.
// 0x09 (TAB) -> 32 (пробел); 0x0A (LF) -> T; 0x0D (CR) -> I;
// 0x20-0x7E -> T, кроме 0x7C '|'; 0xA8 'Ё', 0xB8 'ё', 0xB9 '№', 0xC0-0xFF -> T; остальное -> F.
#define IN_CODE_TABLE { \
 IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,   32,IN::T,IN::F,IN::F,IN::I,IN::F,IN::F, \
 IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F, \
 IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T, \
 IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T, \
 IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T, \
 IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T, \
 IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T, \
 IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::F,IN::T,IN::T,IN::F, \
 IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F, \
 IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F, \
 IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::T,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F, \
 IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F,IN::T,IN::T,IN::F,IN::F,IN::F,IN::F,IN::F,IN::F, \
 IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T, \
 IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T, \
 IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T, \
 IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T,IN::T  \
}

namespace In
{
    struct IN                            // исходные данные (лаб.14)
    {
        enum { T = 1024, F = 2048, I = 4096 };
        int size;                        // размер исходного кода
        int lines;                       // количество строк
        int ignor;                       // количество проигнорированных символов
        unsigned char* text;             // исходный код (Windows-1251), '\n' сохранён
        int code[256];                   // таблица проверки: T, F, I, новое значение
    };

    struct TEXT                          // лаб.17-1: нормализованный текст + карта координат
    {
        unsigned char* text;             // пробелы свёрнуты, '\n' заменён на '|'
        int size;
        int* line;                       // номер исходной строки для каждого символа, 1..
        int* col;                        // позиция в исходной строке, 1..
    };

    IN   getin(wchar_t infile[]);        // ввести и проверить входной поток
    TEXT prepare(IN& in);                // удалить лишние пробелы, добавить сепаратор '|'
    void freeIN(IN& in);
    void freeTEXT(TEXT& t);
};