#include "stdafx.h"
#include <cstdio>
#include "Log.h"

namespace Log
{
    // ---------- служебные ----------
    static std::ostream& os(LOG log)
    {
        return (log.stream && log.stream->is_open()) ? *log.stream : std::cout;
    }

    static void write(LOG log, const char* s)
    {
        os(log) << s << std::endl;
        if (log.stream) log.stream->flush();
    }

    LOG getlog(wchar_t logfile[])
    {
        LOG log;
        wcscpy_s(log.logfile, logfile);
        log.stream = new std::ofstream(logfile);
        if (!log.stream->is_open())
        {
            delete log.stream; log.stream = NULL;
            throw ERROR_THROW(112);
        }
        return log;
    }

    // ---------- конкатенация строк с переменным числом параметров ----------
    void WriteLine(LOG log, const char* c, ...)
    {
        char buf[4096]; buf[0] = 0;
        va_list a; va_start(a, c);
        const char* p = c;
        while (p && *p)                                   // признак конца - пустая строка
        {
            if (strlen(buf) + strlen(p) < sizeof(buf)) strcat_s(buf, p);
            p = va_arg(a, const char*);
        }
        va_end(a);
        write(log, buf);
    }

    void WriteLine(LOG log, const wchar_t* c, ...)
    {
        char buf[4096]; buf[0] = 0;
        va_list a; va_start(a, c);
        const wchar_t* p = c;
        while (p && *p)
        {
            char tmp[2048]; size_t n = 0;
            wcstombs_s(&n, tmp, sizeof(tmp), p, _TRUNCATE);
            if (strlen(buf) + strlen(tmp) < sizeof(buf)) strcat_s(buf, tmp);
            p = va_arg(a, const wchar_t*);
        }
        va_end(a);
        write(log, buf);
    }

    // ---------- заголовок, параметры, входной поток ----------
    void WriteLog(LOG log)
    {
        char buf[128];
        time_t t = time(NULL); struct tm lt;
        localtime_s(&lt, &t);
        strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M:%S", &lt);
        WriteLine(log, "---- SELab17. Протокол лексического анализатора SVV-2015 ----", "");
        WriteLine(log, "Дата/время: ", buf, "");
    }

    void WriteParm(LOG log, Parm::PARM parm)
    {
        WriteLine(log, L"---- Параметры ----", L"");
        WriteLine(log, L"-in:  ", parm.in, L"");
        WriteLine(log, L"-out: ", parm.out, L"");
        WriteLine(log, L"-log: ", parm.log, L"");
    }

    void WriteIn(LOG log, In::IN in)
    {
        char buf[256];
        WriteLine(log, "---- Входной поток ----", "");
        sprintf_s(buf, "Всего символов: %d", in.size);  write(log, buf);
        sprintf_s(buf, "Всего строк:    %d", in.lines); write(log, buf);
        sprintf_s(buf, "Пропущено:      %d", in.ignor); write(log, buf);
    }

    // ---------- диагностика ----------
    void WriteError(LOG log, Error::ERROR e)
    {
        char buf[512];
        const char* kind = (e.id >= 210 && e.id <= 219) ? "Предупреждение" : "Ошибка";
        if (e.inext.line >= 0)
            sprintf_s(buf, "%s %d: строка %d, позиция %d - %s",
                kind, e.id, e.inext.line, e.inext.col, e.message);
        else
            sprintf_s(buf, "%s %d: %s", kind, e.id, e.message);
        write(log, buf);
        if (log.stream && log.stream->is_open()) std::cout << buf << std::endl;
    }

    // ---------- таблица лексем ----------
    void WriteLT(LOG log, LT::LexTable& lt)
    {
        WriteLine(log, "---- Таблица лексем (ТЛ) ----", "");
        std::ostream& s = os(log);
        int cur = -1;
        for (int i = 0; i < lt.size; i++)
        {
            if (lt.table[i].sn != cur)
            {
                if (cur != -1) s << std::endl;
                cur = lt.table[i].sn;
                s << std::setw(2) << std::setfill('0') << cur << std::setfill(' ') << " ";
            }
            s << lt.table[i].lexema;
        }
        s << std::endl;
        if (log.stream) log.stream->flush();
    }

    // ---------- таблица идентификаторов ----------
    static const char* dtName(IT::DATATYPE d)
    {
        return d == IT::IT_INT ? "integer" : d == IT::IT_STR ? "string" : "-";
    }

    static const char* itName(IT::IDTYPE t)
    {
        switch (t)
        {
        case IT::IT_V: return "переменная";
        case IT::IT_F: return "функция";
        case IT::IT_P: return "параметр";
        case IT::IT_L: return "литерал";
        default:       return "тип";
        }
    }

    void WriteIT(LOG log, IT::IdTable& it)
    {
        WriteLine(log, "---- Таблица идентификаторов (ТИ) ----", "");
        std::ostream& s = os(log);
        s << std::left
            << std::setw(8) << "Индекс"
            << std::setw(14) << "Имя"
            << std::setw(9) << "Тип"
            << std::setw(12) << "Вид"
            << std::setw(10) << "1-е в ТЛ"
            << "Значение" << std::endl;
        for (int i = 0; i < it.size; i++)
        {
            IT::Entry& e = it.table[i];
            s << std::left
                << std::setw(8) << i
                << std::setw(14) << e.id
                << std::setw(9) << dtName(e.datatype)
                << std::setw(12) << itName(e.idtype)
                << std::setw(10) << e.idxfirstLE;
            if (e.datatype == IT::IT_STR)
                s << "'" << e.value.vstr.str << "' (len=" << e.value.vstr.len << ")";
            else
                s << e.value.vint;
            s << std::endl;
        }
        if (log.stream) log.stream->flush();
    }

    // ---------- отладочный вывод ТЛ ----------
    void WriteLTDebug(LOG log, LT::LexTable& lt, IT::IdTable& it)
    {
        WriteLine(log, "---- ТЛ (отладка): индекс / лексема / строка / idxTI / op ----", "");
        std::ostream& s = os(log);
        for (int i = 0; i < lt.size; i++)
        {
            LT::Entry& e = lt.table[i];
            s << std::setw(5) << i << "  " << e.lexema
                << "  sn=" << std::setw(3) << e.sn
                << "  idxTI=" << std::setw(4) << e.idxTI;
            if (e.lexema == LEX_OPERATION) s << "  op='" << e.op << "'";
            if (e.idxTI != LT_TI_NULLIDX && e.idxTI >= 0 && e.idxTI < it.size)
                s << "  [" << it.table[e.idxTI].id << "]";
            s << std::endl;
        }
        if (log.stream) log.stream->flush();
    }

    // ---------- итог ----------
    void WriteSummary(LOG log, int errors, int warnings)
    {
        char buf[256];
        sprintf_s(buf, "---- Итог: ошибок %d, предупреждений %d ----", errors, warnings);
        write(log, buf);
        if (errors > 0)
            write(log, "Синтаксический анализ не выполняется (правило 11 списка семантики)");
    }

    void Close(LOG log)
    {
        if (log.stream) { log.stream->close(); delete log.stream; }
    }
};