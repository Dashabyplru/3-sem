#include "stdafx.h"
#include "LEX.h"
#include "FST.h"
#include "Graphs.h"

namespace LEX
{
    static bool isDigit(unsigned char c) { return c >= '0' && c <= '9'; }
    static bool isLower(unsigned char c) { return c >= 'a' && c <= 'z'; }

    // граница фразы для восстановления (правило 12: любой сепаратор)
    static bool isSep(unsigned char c)
    {
        return c == ' ' || c == IN_CODE_SEP || c == ';' || c == ',' || c == '{' || c == '}' ||
            c == '(' || c == ')' || c == '=' || c == '+' || c == '-' || c == '*' ||
            c == '/' || c == '\'';
    }

    static void diag(LEX& lex, Log::LOG log, int id, int ln, int cl)
    {
        Log::WriteError(log, Error::geterrorin(id, ln, cl));
        if (id >= 210 && id <= 219) lex.warnings++; else lex.errors++;
    }

    static bool rec(const char* s, Graphs::GRAPH& g)
    {
        return FST::recognize(s, g.nstates, g.nodes);
    }

    // литерал: повторное значение не дублируется (имя L01, L02, ...)
    static int addLiteral(LEX& lex, IT::DATATYPE dt, int vint, const char* str, int& litCount)
    {
        int idx = IT::IsLiteral(lex.idtable, dt, vint, str);
        if (idx == IT_NULLIDX)
        {
            char name[16]; sprintf_s(name, "L%02d", ++litCount);
            IT::Entry e(lex.lextable.size, name, dt, IT::IT_L);
            if (dt == IT::IT_INT) e.value.vint = vint;
            else { e.value.vstr.len = (int)strlen(str); strcpy_s(e.value.vstr.str, str); }
            idx = lex.idtable.size; IT::Add(lex.idtable, e);
        }
        return idx;
    }

    static int addId(LEX& lex, const char* name, IT::DATATYPE dt, IT::IDTYPE role)
    {
        int idx = IT::IsId(lex.idtable, name);
        if (idx == IT_NULLIDX)
        {
            IT::Entry e(lex.lextable.size, name, dt, role);
            idx = lex.idtable.size; IT::Add(lex.idtable, e);
        }
        return idx;
    }

    static Graphs::GRAPH* graphFor(char c)
    {
        using namespace Graphs;
        switch (c)
        {
        case ';': return &gSemicolon; case ',': return &gComma;
        case '{': return &gLBrace;    case '}': return &gRBrace;
        case '(': return &gLParen;    case ')': return &gRParen;
        case '=': return &gAssign;    default:  return &gOp;
        }
    }

    LEX analyze(In::TEXT& t, Log::LOG log)
    {
        LEX lex;
        lex.lextable = LT::Create();
        lex.idtable = IT::Create();
        lex.errors = 0; lex.warnings = 0;
        Graphs::init();

        char scope[IT_ID_MAXSIZE + 1] = "";   // текущая конструкция (префикс ТИ)
        char saved[IT_ID_MAXSIZE + 1] = "";   // объемлющая конструкция для declare function
        bool declFunc = false;
        int  litCount = 0, funcCount = 0, scopeIds = 0, fail = 0, lastLine = 1;
        IT::DATATYPE lastType = IT::IT_UNDEF;
        char frag[600];
        int  i = 0;

        while (i < t.size)
        {
            unsigned char c = t.text[i];
            if (c == ' ' || c == IN_CODE_SEP) { i++; continue; }

            int ln = t.line[i], cl = t.col[i]; lastLine = ln;
            int start = i;
            bool ok = false;

            // ---------- строковый литерал ----------
            if (c == '\'')
            {
                int j = i + 1;
                while (j < t.size && t.text[j] != '\'' && t.text[j] != IN_CODE_SEP) j++;
                if (j >= t.size || t.text[j] == IN_CODE_SEP)
                {
                    diag(lex, log, 203, ln, cl);
                    while (i < t.size&& t.text[i] != IN_CODE_SEP) i++;
                }
                else
                {
                    int content = j - i - 1;
                    int clen = content > 255 ? 255 : content;
                    if (content > 255) diag(lex, log, 211, ln, cl);      // правило 9
                    frag[0] = '\'';
                    memcpy(frag + 1, t.text + i + 1, clen);
                    frag[clen + 1] = '\''; frag[clen + 2] = 0;
                    if (rec(frag, Graphs::gStrLit))
                    {
                        char val[IT_STR_MAXSIZE];
                        memcpy(val, frag + 1, clen); val[clen] = 0;
                        int idx = addLiteral(lex, IT::IT_STR, 0, val, litCount);
                        LT::Add(lex.lextable, LT::Entry(LEX_LITERAL, ln, idx));
                        ok = true;
                    }
                    else diag(lex, log, 200, ln, cl);
                    i = j + 1;
                }
            }
            // ---------- целочисленный литерал ----------
            else if (isDigit(c))
            {
                int j = i; bool letters = false;
                while (j < t.size && (isDigit(t.text[j]) || isLower(t.text[j])))
                {
                    if (isLower(t.text[j])) letters = true; j++;
                }
                int len = j - i, clen = len < 599 ? len : 599;
                memcpy(frag, t.text + i, clen); frag[clen] = 0;

                if (letters) diag(lex, log, 200, ln, cl);                // например 2x
                else if (rec(frag, Graphs::gIntLit))
                {
                    long long v = 0; bool ovf = false;
                    for (int k = 0; k < len; k++)
                    {
                        v = v * 10 + (t.text[i + k] - '0');
                        if (v > INT_MAX) { ovf = true; v = INT_MAX; break; }
                    }
                    if (ovf) diag(lex, log, 212, ln, cl);                // правило 10
                    int idx = addLiteral(lex, IT::IT_INT, (int)v, NULL, litCount);
                    LT::Add(lex.lextable, LT::Entry(LEX_LITERAL, ln, idx));
                    ok = true;
                }
                else diag(lex, log, 200, ln, cl);
                i = j;
            }
            // ---------- ключевые слова и идентификаторы ----------
            else if (isLower(c))
            {
                int j = i; bool digits = false;
                while (j < t.size && (isLower(t.text[j]) || isDigit(t.text[j])))
                {
                    if (isDigit(t.text[j])) digits = true; j++;
                }
                int len = j - i, clen = len < 599 ? len : 599;
                memcpy(frag, t.text + i, clen); frag[clen] = 0;
                int k = j; while (k < t.size && t.text[k] == ' ') k++;
                bool isCall = (k < t.size && t.text[k] == '(');          // вызов функции
                i = j;

                if (digits) diag(lex, log, 200, ln, cl);                 // цифра в идентификаторе
                else
                {
                    char kw = 0;                                         // правило 3: сначала ключевые слова
                    if (len == 7 && rec(frag, Graphs::gInteger)) { kw = LEX_TYPE; lastType = IT::IT_INT; }
                    else if (len == 6 && rec(frag, Graphs::gString)) { kw = LEX_TYPE; lastType = IT::IT_STR; }
                    else if (len == 8 && rec(frag, Graphs::gFunction))   kw = LEX_FUNCTION;
                    else if (len == 7 && rec(frag, Graphs::gDeclare))    kw = LEX_DECLARE;
                    else if (len == 6 && rec(frag, Graphs::gReturn))     kw = LEX_RETURN;
                    else if (len == 5 && rec(frag, Graphs::gPrint))      kw = LEX_PRINT;
                    else if (len == 4 && rec(frag, Graphs::gMain))       kw = LEX_MAIN;

                    if (kw)
                    {
                        int idx = LT_TI_NULLIDX;
                        if (kw == LEX_TYPE) idx = addId(lex, frag, lastType, IT::IT_T);
                        LT::Add(lex.lextable, LT::Entry(kw, ln, idx));
                        if (kw == LEX_MAIN) { strcpy_s(scope, "main"); scopeIds = 0; }
                        ok = true;
                    }
                    else
                    {
                        char id[6]; int idlen = len > 5 ? 5 : len;
                        if (len > 5) diag(lex, log, 210, ln, cl);        // правило 2: усечение
                        memcpy(id, frag, idlen); id[idlen] = 0;

                        LT::LexTable& L = lex.lextable;
                        char p1 = L.size > 0 ? L.table[L.size - 1].lexema : 0;
                        char p2 = L.size > 1 ? L.table[L.size - 2].lexema : 0;
                        char p3 = L.size > 2 ? L.table[L.size - 3].lexema : 0;

                        IT::IDTYPE role; bool isFunc = false, isRef = false;
                        if (p1 == LEX_FUNCTION) { role = IT::IT_F; isFunc = true; }
                        else if (isCall) { role = IT::IT_F; isRef = true; }
                        else if (p1 == LEX_TYPE && p2 == LEX_DECLARE) role = IT::IT_V;
                        else if (p1 == LEX_TYPE)                      role = IT::IT_P;
                        else                                          role = IT::IT_V;

                        char name[IT_ID_MAXSIZE + 1];
                        if (isFunc || isRef || scope[0] == 0) strcpy_s(name, id);
                        else sprintf_s(name, "%s%s", scope, id);       // префикс = имя конструкции

                        IT::DATATYPE dt = (p1 == LEX_TYPE || isFunc) ? lastType : IT::IT_UNDEF;
                        int before = lex.idtable.size;
                        int idx = addId(lex, name, dt, role);
                        LT::Add(L, LT::Entry(LEX_ID, ln, idx));

                        if (isFunc)
                        {
                            funcCount++; if (funcCount > IT_MAXSIZE) diag(lex, log, 204, ln, cl);
                            if (p1 == LEX_FUNCTION && p2 == LEX_TYPE && p3 == LEX_DECLARE)
                            {
                                strcpy_s(saved, scope); declFunc = true;
                            }   // declare ... function
                            strcpy_s(scope, id); scopeIds = 0;
                        }
                        else if (!isRef && idx == before)
                        {
                            scopeIds++; if (scopeIds > IT_MAXSIZE) diag(lex, log, 205, ln, cl);
                        }
                        ok = true;
                    }
                }
            }
            // ---------- разделители и операции ----------
            else
            {
                char lx = 0, op = 0;
                switch (c)
                {
                case ';': case ',': case '{': case '}': case '(': case ')': case '=':
                    lx = (char)c; break;
                case '+': case '-': case '*': case '/':
                    lx = LEX_OPERATION; op = (char)c; break;             // операция сохраняется в op
                }
                if (lx)
                {
                    frag[0] = (char)c; frag[1] = 0;
                    if (rec(frag, *graphFor((char)c)))
                    {
                        LT::Add(lex.lextable, LT::Entry(lx, ln, LT_TI_NULLIDX, op));
                        ok = true;
                        if (lx == ';' && declFunc) { strcpy_s(scope, saved); declFunc = false; }
                        if (lx == '}') scope[0] = 0;                     // конец конструкции
                    }
                    else diag(lex, log, 200, ln, cl);
                }
                else diag(lex, log, 200, ln, cl);
                i++;
            }

            // ---------- восстановление (правила 12-14 списка семантики) ----------
            if (ok) fail = 0;
            else
            {
                fail++;
                if (i <= start) i = start + 1;
                if (fail >= 3)
                {
                    Log::WriteLine(log, "Три ошибочные фразы подряд: лексический анализ остановлен", "");
                    break;
                }
                while (i < t.size && !isSep(t.text[i])) i++;             // пропуск ошибочной фразы
            }
        }

        LT::Add(lex.lextable, LT::Entry(LEX_END, lastLine));               // маркер конца ленты (лаб.18)
        Graphs::destroy();
        return lex;
    }

    void freeLEX(LEX& lex) { LT::Delete(lex.lextable); IT::Delete(lex.idtable); }
};