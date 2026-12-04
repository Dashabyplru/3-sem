#include "stdafx.h"
#include "In.h"

namespace In
{
    IN getin(wchar_t infile[])
    {
        IN in;
        in.size = 0; in.lines = 0; in.ignor = 0; in.text = NULL;
        static const int tbl[256] = IN_CODE_TABLE;
        memcpy(in.code, tbl, sizeof(in.code));

        std::ifstream f(infile, std::ios::binary);
        if (!f.is_open()) throw ERROR_THROW(110);

        in.text = new unsigned char[IN_MAX_LEN_TEXT + 1];
        int line = 0, col = 0;                     // координаты лаб.14 - с нуля
        unsigned char c;

        while (f.read((char*)&c, 1))
        {
            int v = in.code[c];
            if (v == IN::F)                        // запрещённый символ
            {
                delete[] in.text; in.text = NULL; throw ERROR_THROW_IN(111, line, col);
            }

            if (v == IN::I) { in.ignor++; }        // игнорировать
            else
            {
                if (in.size >= IN_MAX_LEN_TEXT)
                {
                    delete[] in.text; in.text = NULL; throw ERROR_THROW_IN(114, line, col);
                }

                unsigned char nc = (v == IN::T) ? c : (unsigned char)v;   // T или замена
                in.text[in.size++] = nc;
                if (nc == IN_CODE_ENDL) { line++; col = 0; }
                else col++;
            }
        }
        f.close();
        in.text[in.size] = 0;
        in.lines = (in.size > 0) ? line + 1 : 0;   // строк = число переводов строки + 1
        return in;
    }

    // сепараторы, у которых пробельные префиксы/суффиксы удаляются (лекция 13)
    static bool isSep(unsigned char c)
    {
        return c == IN_CODE_SEP || c == ';' || c == ',' || c == '{' || c == '}' ||
            c == '(' || c == ')' || c == '=' || c == '+' || c == '-' || c == '*' || c == '/';
    }

    static void emit(TEXT& t, unsigned char c, int line, int col)
    {
        t.text[t.size] = c; t.line[t.size] = line; t.col[t.size] = col; t.size++;
    }

    // лекция 13: последовательности пробелов -> один пробел;
    // пробелы у ; , { } ( ) = + - * / удаляются; '\n' -> '|' (номер строки = число '|' до лексемы + 1).
    // ВАЖНО: внутри строкового литерала пробелы сохраняются, иначе меняется значение литерала.
    TEXT prepare(IN& in)
    {
        TEXT t;
        t.size = 0;
        t.text = new unsigned char[in.size + 2];
        t.line = new int[in.size + 2];
        t.col = new int[in.size + 2];

        int line = 1, col = 1;
        bool pend = false;                         // есть отложенный (сворачиваемый) пробел
        bool lit = false;                         // находимся внутри '...'

        for (int i = 0; i < in.size; i++)
        {
            unsigned char c = in.text[i];

            if (c == IN_CODE_ENDL)                 // конец строки: маркер '|', литерал не переносится
            {
                pend = false; lit = false;
                emit(t, IN_CODE_SEP, line, col);
                line++; col = 1;
                continue;
            }

            if (lit)                               // внутри литерала - символы «как есть»
            {
                emit(t, c, line, col);
                if (c == '\'') lit = false;
                col++;
                continue;
            }

            if (c == '\'')                         // открывающая кавычка
            {
                if (pend && t.size > 0 && !isSep(t.text[t.size - 1])) emit(t, ' ', line, col);
                emit(t, c, line, col);
                lit = true; pend = false; col++;
                continue;
            }

            if (c == ' ') { pend = true; col++; continue; }

            // один пробел только между двумя «значимыми» символами
            if (pend && t.size > 0 && !isSep(t.text[t.size - 1]) && !isSep(c)) emit(t, ' ', line, col);
            pend = false;
            emit(t, c, line, col); col++;
        }
        t.text[t.size] = 0;
        return t;
    }

    void freeIN(IN& in)
    {
        if (in.text) { delete[] in.text; in.text = NULL; }
        in.size = 0;
    }
    void freeTEXT(TEXT& t)
    {
        if (t.text)
        {
            delete[] t.text; delete[] t.line; delete[] t.col; t.text = NULL; t.line = NULL; t.col = NULL;
        }
        t.size = 0;
    }
};