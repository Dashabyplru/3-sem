#pragma once
#include "In.h"
#include "LT.h"
#include "IT.h"
#include "Log.h"

namespace LEX                            // лексический анализатор
{
    struct LEX                           // имя и поля — по лекции 18 (.md §25.1)
    {
        LT::LexTable lextable;           // таблица лексем
        IT::IdTable  idtable;            // таблица идентификаторов
        int errors;                      // количество ошибок
        int warnings;                    // количество предупреждений
    };

    LEX  analyze(In::TEXT& t, Log::LOG log);
    void freeLEX(LEX& lex);
};