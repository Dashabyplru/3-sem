#include "stdafx.h"
#include "FST.h"

namespace FST
{
    RELATION::RELATION(char c, short nn) { symbol = c; nnode = nn; }

    NODE::NODE() { n_relation = 0; relations = NULL; }

    NODE::NODE(short n, RELATION rel, ...)
    {
        n_relation = n;
        relations = new RELATION[n];
        relations[0] = rel;
        va_list a; va_start(a, rel);
        for (short i = 1; i < n; i++) relations[i] = va_arg(a, RELATION);
        va_end(a);
    }

    FST::FST() { string = NULL; position = -1; nstates = 0; nodes = NULL; rstates = NULL; }

    FST::FST(char* s, short ns, NODE n, ...)
    {
        string = s;
        nstates = ns;
        nodes = new NODE[ns];
        nodes[0] = n;
        va_list a; va_start(a, n);
        for (short k = 1; k < ns; k++) nodes[k] = va_arg(a, NODE);
        va_end(a);
        rstates = new short[nstates];
        memset(rstates, 0xff, sizeof(short) * nstates);
        rstates[0] = 0;
        position = -1;
    }

    bool step(FST& fst, short*& rstates)          // один такт, два массива (лаб.16)
    {
        bool rc = false;
        std::swap(rstates, fst.rstates);          // смена массивов
        for (short i = 0; i < fst.nstates; i++)
        {
            if (rstates[i] == fst.position)
                for (short j = 0; j < fst.nodes[i].n_relation; j++)
                {
                    if (fst.nodes[i].relations[j].symbol == fst.string[fst.position])
                    {
                        fst.rstates[fst.nodes[i].relations[j].nnode] = fst.position + 1;
                        rc = true;
                    };
                };
        };
        return rc;
    }

    bool execute(FST& fst)                        // выполнить распознавание цепочки
    {
        short* rstates = new short[fst.nstates];
        memset(rstates, 0xff, sizeof(short) * fst.nstates);
        short lstring = (short)strlen(fst.string);
        bool rc = true;
        for (short i = 0; i < lstring && rc; i++)
        {
            fst.position++;                       // продвинули позицию
            rc = step(fst, rstates);              // один шаг автомата
        };
        delete[] rstates;
        return (rc ? (fst.rstates[fst.nstates - 1] == lstring) : rc);
    }

    // проектная обёртка: граф построен один раз (Graphs), владеет им вызывающая сторона
    bool recognize(const char* s, short ns, NODE* nodes)
    {
        FST fst;
        fst.string = (char*)s; fst.nstates = ns; fst.nodes = nodes;
        fst.rstates = new short[ns];
        memset(fst.rstates, 0xff, sizeof(short) * ns);
        fst.rstates[0] = 0;
        fst.position = -1;
        bool rc = execute(fst);
        delete[] fst.rstates;
        return rc;
    }
};