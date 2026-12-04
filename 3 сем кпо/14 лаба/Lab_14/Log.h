#pragma once
#include <fstream>
#include "In.h"
#include "Parm.h"
#include "Error.h"

namespace Log
{
    // Структура лога, содержащая файловый поток вывода и путь к лог-файлу
    struct LOG
    {
        wchar_t logfile[PARM_MAX_SIZE];
        std::ofstream* stream;
    };

    // Константа для первичной безопасной инициализации лога (нулевой указатель)
    static const LOG INITLOG = { L"", NULL };

    // Прототипы функций работы с файлом отчета протоколирования
    LOG getlog(wchar_t logfile[]);                  // Создание/открытие потока протокола
    void WriteLine(LOG log, char* c, ...);          // Вывод списка строк типа char* (конкатенация)
    void WriteLine(LOG log, wchar_t* c, ...);       // Вывод списка строк типа wchar_t*
    void WriteLog(LOG log);                         // Вывод стандартного заголовка + текущее время
    void WriteParm(LOG log, Parm::PARM parm);       // Запись в лог считанных параметров командной строки
    void WriteIn(LOG log, In::IN in);               // Запись в лог итоговой статистики по символам и строкам
    void WriteError(LOG log, Error::ERROR error);   // Запись детальной информации об ошибке (или вывод на консоль)
    void Close(LOG log);                            // Закрытие потока и освобождение памяти
}
