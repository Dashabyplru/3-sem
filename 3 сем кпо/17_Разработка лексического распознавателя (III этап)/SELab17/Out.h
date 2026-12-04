#pragma once
#include <fstream>                      // <-- ДОБАВЛЕНО: std::ofstream
#include "Parm.h"
#include "In.h"

namespace Out                            // вывод преобразованного текста (лаб.15)
{
    struct OUT
    {
        wchar_t outfile[PARM_MAX_SIZE];  // имя выходного файла
        std::ofstream* stream;           // выходной поток
    };
    static const OUT INITOUT = { L"", NULL };

    OUT  getout(wchar_t outfile[]);      // создать/открыть поток, ошибка 113
    void WriteText(OUT out, In::TEXT& t);// записать преобразованный текст
    void Close(OUT out);                 // закрыть поток
};