#pragma once
#include <fstream>
#include "In.h"
#include "Parm.h"
#include "Error.h"
#include "LT.h"
#include "IT.h"

namespace Log                                   // работа с протоколом
{
    struct LOG                                  // протокол
    {
        wchar_t logfile[PARM_MAX_SIZE];         // имя файла протокола
        std::ofstream* stream;                  // выходной поток протокола
    };
    static const LOG INITLOG = { L"", NULL };   // начальная инициализация LOG

    LOG  getlog(wchar_t logfile[]);             // сформировать структуру LOG (ошибка 112)

    // на слайде лаб.14 сигнатуры char* / wchar_t*;
    // const - вынужденное уточнение для строковых литералов (MSVC /permissive-).
    // Последний параметр ОБЯЗАН быть пустой строкой: "" или L"".
    void WriteLine(LOG log, const char* c, ...);
    void WriteLine(LOG log, const wchar_t* c, ...);

    void WriteLog(LOG log);                             // заголовок протокола
    void WriteParm(LOG log, Parm::PARM parm);           // параметры запуска
    void WriteIn(LOG log, In::IN in);                   // характеристики входного потока
    void WriteError(LOG log, Error::ERROR error);       // ошибка/предупреждение

    // ---- лаб.17-2 ----
    void WriteLT(LOG log, LT::LexTable& lt);            // ТЛ по строкам исходного текста
    void WriteIT(LOG log, IT::IdTable& it);             // ТИ со ссылками на первое вхождение в ТЛ
    void WriteSummary(LOG log, int errors, int warnings);

    // ---- лаб.17-3 (отладка) ----
    void WriteLTDebug(LOG log, LT::LexTable& lt, IT::IdTable& it);

    void Close(LOG log);                                // закрыть поток (после Close log не использовать)
};