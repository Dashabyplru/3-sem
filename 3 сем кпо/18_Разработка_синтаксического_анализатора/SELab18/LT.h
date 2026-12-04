#pragma once

#define LT_MAXSIZE     65536             // предельный размер таблицы лексем
#define LT_TI_NULLIDX  (-1)              // нет ссылки на ТИ

#define LEX_TYPE      't'                // integer / string
#define LEX_ID        'i'                // идентификатор
#define LEX_LITERAL   'l'                // литерал
#define LEX_FUNCTION  'f'                // function
#define LEX_DECLARE   'd'                // declare
#define LEX_RETURN    'r'                // return
#define LEX_PRINT     'p'                // print
#define LEX_MAIN      'm'                // main
#define LEX_OPERATION 'v'                // + - * /
#define LEX_END       '$'                // маркер конца ленты (лекция 18)

namespace LT                             // таблица лексем
{
    struct Entry
    {
        char lexema;                     // лексема
        int  sn;                         // номер строки исходного текста, 1..
        int  idxTI;                      // индекс в ТИ или LT_TI_NULLIDX
        char op;                         // конкретная операция при lexema=='v', иначе 0
        Entry();
        Entry(char lexema, int sn, int idxTI = LT_TI_NULLIDX, char op = 0);
    };

    struct LexTable
    {
        int    maxsize;                  // ёмкость
        int    size;                     // текущий размер
        Entry* table;                    // массив лексем
    };

    LexTable Create(int size = 256);
    void     Add(LexTable& t, Entry e);  // с динамическим увеличением объёма
    Entry    GetEntry(LexTable& t, int n);
    void     Delete(LexTable& t);
};