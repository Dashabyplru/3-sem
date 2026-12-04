#pragma once
#include <tchar.h>

// Макрос для генерации стандартного исключения (используется в try-catch)
#define ERROR_THROW(id) throw Error::geterror(id);
// Макрос для генерации исключения с указанием строки и позиции ошибки в исходном коде
#define ERROR_THROW_IN(id, l, c) throw Error::geterrorin(id, l, c);

// Макрос для удобного заполнения элемента таблицы ошибок (ID, сообщение, пустые координаты)
#define ERROR_ENTRY(id, m) {id, m, {-1, -1}}
// Максимальная длина сообщения об ошибке в байтах
#define ERROR_MAXSIZE_MESSAGE 200

// Макросы для автоматического заполнения пустых (неопределенных) элементов таблицы ошибок
#define ERROR_ENTRY_NODEF(id) ERROR_ENTRY(-id, "Неопределенная ошибка")
#define ERROR_ENTRY_NODEF10(id) ERROR_ENTRY_NODEF(id+0),ERROR_ENTRY_NODEF(id+1),ERROR_ENTRY_NODEF(id+2),ERROR_ENTRY_NODEF(id+3), \
                                ERROR_ENTRY_NODEF(id+4),ERROR_ENTRY_NODEF(id+5),ERROR_ENTRY_NODEF(id+6),ERROR_ENTRY_NODEF(id+7), \
                                ERROR_ENTRY_NODEF(id+8),ERROR_ENTRY_NODEF(id+9)

#define ERROR_ENTRY_NODEF100(id) ERROR_ENTRY_NODEF10(id+0),ERROR_ENTRY_NODEF10(id+10),ERROR_ENTRY_NODEF10(id+20),ERROR_ENTRY_NODEF10(id+30), \
                                 ERROR_ENTRY_NODEF10(id+40),ERROR_ENTRY_NODEF10(id+50),ERROR_ENTRY_NODEF10(id+60),ERROR_ENTRY_NODEF10(id+70), \
                                 ERROR_ENTRY_NODEF10(id+80),ERROR_ENTRY_NODEF10(id+90)

// Максимальное количество ошибок в таблице
#define ERROR_MAX_ENTRY 1000

namespace Error
{
    // Структура, описывающая ошибку
    struct ERROR
    {
        int id;                                  // Идентификатор (код) ошибки
        char message[ERROR_MAXSIZE_MESSAGE];     // Текст сообщения об ошибке
        struct IN
        {
            short line;                          // Строка в исходном коде, где произошла ошибка
            short col;                           // Позиция в строке (колонка)
        } inext;                                 // Расширение для ошибок во входном файле
    };

    // Функции для извлечения информации об ошибке по её ID из общей таблицы
    ERROR geterror(int id);
    ERROR geterrorin(int id, int line, int col);
}
