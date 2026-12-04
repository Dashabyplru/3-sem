#pragma once

#define IT_MAXSIZE     65536             // 2^16 идентификаторов (спецификация SVV-2015)
#define IT_ID_MAXSIZE  16                // префикс(<=5) + имя(<=5) + запас
#define IT_STR_MAXSIZE 256               // 1 байт длины + 255 символов
#define IT_NULLIDX     (-1)

namespace IT                             // таблица идентификаторов
{
    enum DATATYPE { IT_UNDEF = 0, IT_INT = 1, IT_STR = 2 };
    enum IDTYPE { IT_V = 1, IT_F = 2, IT_P = 3, IT_L = 4, IT_T = 5 };
    // переменная / функция / параметр / литерал / имя типа

    struct Entry
    {
        int      idxfirstLE;             // индекс первого вхождения в ТЛ
        char     id[IT_ID_MAXSIZE + 1];  // имя с префиксом области видимости
        DATATYPE datatype;               // тип данных
        IDTYPE   idtype;                 // вид идентификатора
        union
        {
            int vint;                    // значение integer
            struct { int len; char str[IT_STR_MAXSIZE]; } vstr;   // значение string
        } value;
        Entry();
        Entry(int idxfirstLE, const char* id, DATATYPE dt, IDTYPE it);
    };

    struct IdTable
    {
        int    maxsize;
        int    size;
        Entry* table;
    };

    IdTable Create(int size = 256);
    void    Add(IdTable& t, Entry e);
    Entry   GetEntry(IdTable& t, int n);
    int     IsId(IdTable& t, const char id[]);                                                            // индекс или IT_NULLIDX
    int     IsLiteral(IdTable& t, DATATYPE dt, int vint, const char* str);                                  // дедупликация литералов
    void    Delete(IdTable& t);
};