#include "stdafx.h"
#include "Graphs.h"

namespace Graphs
{
    GRAPH gInteger, gString, gFunction, gDeclare, gReturn, gPrint, gMain,
        gId, gIntLit, gStrLit, gSemicolon, gComma, gLBrace, gRBrace,
        gLParen, gRParen, gAssign, gOp;

    // список рёбер -> массив NODE с массивами RELATION
    static GRAPH build(short ns, const EDGE* e, short ne)
    {
        GRAPH g; g.nstates = ns; g.nodes = new FST::NODE[ns];
        for (short s = 0; s < ns; s++)
        {
            short cnt = 0;
            for (short k = 0; k < ne; k++) if (e[k].from == s) cnt++;
            g.nodes[s].n_relation = cnt;
            g.nodes[s].relations = cnt ? new FST::RELATION[cnt] : NULL;
            short j = 0;
            for (short k = 0; k < ne; k++)
                if (e[k].from == s) g.nodes[s].relations[j++] = FST::RELATION(e[k].symbol, e[k].to);
        }
        return g;
    }

    struct B                             // накопитель рёбер
    {
        short ns, n; EDGE e[1024];
        B(short s) : ns(s), n(0) {}
        void a(short f, char c, short t) { e[n].from = f; e[n].symbol = c; e[n].to = t; n++; }
        void r(short f, char c1, char c2, short t) { for (char c = c1; c <= c2; c++) a(f, c, t); }
        GRAPH g() { return build(ns, e, n); }
    };

    static GRAPH word(const char* w)     // цепочка-ключевое слово, финал = последний
    {
        short n = (short)strlen(w);
        B b(n + 1);
        for (short k = 0; k < n; k++) b.a(k, w[k], k + 1);
        return b.g();
    }
    static GRAPH one(char c) { B b(2); b.a(0, c, 1); return b.g(); }

    void init()
    {
        gInteger = word("integer");
        gString = word("string");
        gFunction = word("function");
        gDeclare = word("declare");
        gReturn = word("return");
        gPrint = word("print");
        gMain = word("main");

        // идентификатор [a-z]{1,5}: Sk -буква-> S(k+1) и Sk -буква-> S5 (финал)
        B id(6);
        for (short k = 0; k < 5; k++) { id.r(k, 'a', 'z', k + 1); id.r(k, 'a', 'z', 5); }
        gId = id.g();

        // целый литерал [0-9]+
        B il(2); il.r(0, '0', '9', 1); il.r(1, '0', '9', 1); gIntLit = il.g();

        // строковый литерал '...' (алфавит = разрешённые символы In, кроме ' и '|')
        B sl(3);
        sl.a(0, '\'', 1);
        for (int c = 0x20; c <= 0x7E; c++) if (c != '\'' && c != '|') sl.a(1, (char)c, 1);
        sl.a(1, (char)0xA8, 1); sl.a(1, (char)0xB8, 1); sl.a(1, (char)0xB9, 1);
        for (int c = 0xC0; c <= 0xFF; c++) sl.a(1, (char)c, 1);
        sl.a(1, '\'', 2);
        gStrLit = sl.g();

        gSemicolon = one(';'); gComma = one(',');
        gLBrace = one('{'); gRBrace = one('}');
        gLParen = one('('); gRParen = one(')');
        gAssign = one('=');

        B op(2); op.a(0, '+', 1); op.a(0, '-', 1); op.a(0, '*', 1); op.a(0, '/', 1);
        gOp = op.g();
    }

    static void freeG(GRAPH& g)
    {
        for (short s = 0; s < g.nstates; s++) if (g.nodes[s].relations) delete[] g.nodes[s].relations;
        delete[] g.nodes; g.nodes = NULL; g.nstates = 0;
    }

    void destroy()
    {
        GRAPH* all[] = { &gInteger,&gString,&gFunction,&gDeclare,&gReturn,&gPrint,&gMain,
                         &gId,&gIntLit,&gStrLit,&gSemicolon,&gComma,&gLBrace,&gRBrace,
                         &gLParen,&gRParen,&gAssign,&gOp };
        for (int i = 0; i < 18; i++) freeG(*all[i]);
    }
};