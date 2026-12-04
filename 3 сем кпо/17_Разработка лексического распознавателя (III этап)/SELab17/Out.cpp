#include "stdafx.h"
#include "Error.h"
#include "Out.h"

namespace Out
{
    OUT getout(wchar_t outfile[])
    {
        OUT out;
        wcscpy_s(out.outfile, outfile);
        out.stream = new std::ofstream(outfile);
        if (!out.stream->is_open())
        {
            delete out.stream; out.stream = NULL; throw ERROR_THROW(113);
        }
        return out;
    }

    void WriteText(OUT out, In::TEXT& t)
    {
        if (!out.stream || !out.stream->is_open()) return;
        // '|' - внутренний маркер строки; в файл выводим перевод строки для читаемости
        for (int i = 0; i < t.size; i++)
            *out.stream << (t.text[i] == IN_CODE_SEP ? '\n' : (char)t.text[i]);
        *out.stream << std::endl;
        out.stream->flush();
    }

    void Close(OUT out)
    {
        if (out.stream) { out.stream->close(); delete out.stream; }
    }
};