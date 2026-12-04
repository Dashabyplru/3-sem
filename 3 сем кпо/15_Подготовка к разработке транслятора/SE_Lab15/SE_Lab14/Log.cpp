#include "stdafx.h"

namespace Log {
    LOG getlog(wchar_t logfile[]) {
        LOG log_inf;
        wcscpy_s(log_inf.logfile, logfile);
        log_inf.stream = new std::ofstream(logfile);

        if (log_inf.stream->fail()) {
            delete log_inf.stream;
            throw ERROR_THROW(112);
        }

        return log_inf;
    }

    void WriteLine(LOG logfile, char* chr, ...) {
        if (!logfile.stream)
            return;

        va_list args;
        va_start(args, chr);
        char* chr_buf = chr;
        while (chr_buf != nullptr && *chr_buf != '\0') {
            *logfile.stream << chr_buf;
            chr_buf = va_arg(args, char*);
        }
        va_end(args);
    }

    void WriteLine(LOG logfile, wchar_t* chr, ...) {
        if (!logfile.stream) {
            return;
        }
        va_list args;
        va_start(args, chr);
        wchar_t* wchr_buf = chr;
        while (wchr_buf != nullptr && *wchr_buf != L'\0') {
            char chr_buf[1024];
            size_t converted;
            wcstombs_s(&converted, chr_buf, sizeof(chr_buf), wchr_buf, _TRUNCATE);
            *logfile.stream << chr_buf;
            wchr_buf = va_arg(args, wchar_t*);
        }
        va_end(args);
    }

    void WriteLog(LOG logfile) {
        if (!logfile.stream)
            return;
        time_t now = time(NULL);
        struct tm t;
        localtime_s(&t, &now);
        char buf[256];
        strftime(buf, sizeof(buf), "Протокол от %d.%m.%Y %H:%M:%S\n", &t);
        *logfile.stream << buf;
    }

    void WriteParm(LOG log, Parm::PARM parm) {
        if (!log.stream) return;
        char buf[PARM_MAX_SIZE];
        size_t converted;
        wcstombs_s(&converted, buf, sizeof(buf), parm.in, _TRUNCATE);
        *log.stream << "Параметр -in:  " << buf << std::endl;
        wcstombs_s(&converted, buf, sizeof(buf), parm.out, _TRUNCATE);
        *log.stream << "Параметр -out: " << buf << std::endl;
        wcstombs_s(&converted, buf, sizeof(buf), parm.log, _TRUNCATE);
        *log.stream << "Параметр -log: " << buf << std::endl;
    }

    void WriteIn(LOG logfile, In::IN in_inf) {
        if (!logfile.stream) return;
        *logfile.stream << "Всего символов: " << in_inf.size << std::endl;
        *logfile.stream << "Всего строк: " << in_inf.lines << std::endl;
        *logfile.stream << "Пропущено: " << in_inf.ignor << std::endl;
    }

    void WriteError(LOG logfile, Error::ERROR error) {
        if (logfile.stream && logfile.stream->is_open()) {
            *logfile.stream << "Ошибка " << error.id << ": " << error.message;
            if (error.inext.line != -1 || error.inext.col != -1)
                *logfile.stream << ", строка " << error.inext.line << ", позиция " << error.inext.col;
            *logfile.stream << std::endl;
        }
        else {
            std::cout << "Ошибка " << error.id << ": " << error.message;
            if (error.inext.line != -1 || error.inext.col != -1)
                std::cout << ", строка " << error.inext.line << ", позиция " << error.inext.col;
            std::cout << std::endl;
        }
    }

  
    void Close(LOG logfile) {
        if (logfile.stream) {
            logfile.stream->close();
            delete logfile.stream;
        }
    }
}