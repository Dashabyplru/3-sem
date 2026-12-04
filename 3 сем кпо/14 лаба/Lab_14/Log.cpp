#include "stdafx.h"
#include "Log.h"


namespace Log
{
    LOG getlog(wchar_t logfile[])
    {
        LOG log;
        wcscpy_s(log.logfile, logfile);

        // Преобразуем широкий путь wchar_t в стандартный char* для бесконфликтного открытия файлов
        char c_logfile[PARM_MAX_SIZE];
        size_t converted;
        wcstombs_s(&converted, c_logfile, logfile, PARM_MAX_SIZE);

        log.stream = new std::ofstream(c_logfile, std::ios::out | std::ios::binary);
        if (!log.stream->is_open())
        {
            ERROR_THROW(112); // Ошибка 112: не удалось создать файл лога
        }
        return log;
    }

    // Запись цепочки аргументов char* (работа со списками переменных параметров макросов cstdarg)
    void WriteLine(LOG log, char* c, ...)
    {
        if (!log.stream) return;
        va_list args;
        va_start(args, c);
        char* current = c;
        while (current != nullptr && strlen(current) > 0)
        {
            log.stream->write(current, strlen(current));
            current = va_arg(args, char*);
        }
        va_end(args);
    }

    // Запись цепочки аргументов широких строк wchar_t* с автоматическим конвертированием в char*
    void WriteLine(LOG log, wchar_t* c, ...)
    {
        if (!log.stream) return;
        va_list args;
        va_start(args, c);
        wchar_t* current = c;
        char buffer[PARM_MAX_SIZE];
        while (current != nullptr && wcslen(current) > 0)
        {
            size_t converted;
            wcstombs_s(&converted, buffer, current, PARM_MAX_SIZE);
            log.stream->write(buffer, strlen(buffer));
            current = va_arg(args, wchar_t*);
        }
        va_end(args);
    }

    // Вывод шапки протокола с системной датой и временем
    void WriteLog(LOG log)
    {
        if (!log.stream) return;
        time_t t = time(nullptr);
        tm t_str;
        localtime_s(&t_str, &t);
        char date_time[50];
        strftime(date_time, sizeof(date_time), "%d.%m.%Y %H:%M:%S", &t_str);

        *log.stream << "---- Протокол ----- " << date_time << " -----\n";
    }

    // Печать путей к файлам в лог-файл
    void WriteParm(LOG log, Parm::PARM parm)
    {
        if (!log.stream) return;
        char buffer[PARM_MAX_SIZE];
        size_t converted;

        *log.stream << "---- Параметры ----\n";

        wcstombs_s(&converted, buffer, parm.log, PARM_MAX_SIZE);
        *log.stream << "-log: " << buffer << "\n";

        wcstombs_s(&converted, buffer, parm.out, PARM_MAX_SIZE);
        *log.stream << "-out: " << buffer << "\n";

        wcstombs_s(&converted, buffer, parm.in, PARM_MAX_SIZE);
        *log.stream << "-in: " << buffer << "\n";
    }

    // Запись количественных результатов успешного разбора исходного текста
    void WriteIn(LOG log, In::IN in)
    {
        if (!log.stream) return;
        *log.stream << "---- Исходные данные ----\n";
        *log.stream << "Количество символов: " << in.size << "\n";
        *log.stream << "Проигнорировано    : " << in.ignor << "\n";
        *log.stream << "Количество строк   : " << in.lines << "\n";
    }

    // Универсальный обработчик ошибок
    void WriteError(LOG log, Error::ERROR error)
    {
        // Если лог-файл успешно открыт — пишем ошибку туда
        if (log.stream && log.stream->is_open())
        {
            *log.stream << "Ошибка " << error.id << ": " << error.message;
            if (error.inext.line != -1)
            {
                *log.stream << ", строка " << error.inext.line << ", позиция " << error.inext.col;
            }
            *log.stream << "\n";
        }
        // Если упало еще ДО создания лога — выводим сообщение об ошибке на экран в консоль
        else
        {
            std::cout << "Ошибка " << error.id << ": " << error.message;
            if (error.inext.line != -1)
            {
                std::cout << ", строка " << error.inext.line << ", позиция " << error.inext.col;
            }
            std::cout << "\n";
        }
    }

    // Корректное закрытие потока вывода
    void Close(LOG log)
    {
        if (log.stream)
        {
            log.stream->close();
            delete log.stream; // Зачищаем динамическую память из кучи
        }
    }
}
