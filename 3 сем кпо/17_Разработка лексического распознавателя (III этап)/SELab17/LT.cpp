#include "stdafx.h"
#include "Error.h"
#include "LT.h"

namespace LT
{
    Entry::Entry() { lexema = 0; sn = 0; idxTI = LT_TI_NULLIDX; op = 0; }
    Entry::Entry(char l, int s, int i, char o) { lexema = l; sn = s; idxTI = i; op = o; }

    LexTable Create(int size)
    {
        LexTable t; t.maxsize = size; t.size = 0; t.table = new Entry[size];
        return t;
    }

    void Add(LexTable& t, Entry e)       // лекция 13: динамическое увеличение объёма
    {
        if (t.size >= t.maxsize)
        {
            if (t.maxsize >= LT_MAXSIZE) throw ERROR_THROW(201);
            int ns = t.maxsize * 2; if (ns > LT_MAXSIZE) ns = LT_MAXSIZE;
            Entry* nt = new Entry[ns];
            memcpy(nt, t.table, sizeof(Entry) * t.size);
            delete[] t.table; t.table = nt; t.maxsize = ns;
        }
        t.table[t.size++] = e;
    }

    Entry GetEntry(LexTable& t, int n) { return t.table[n]; }

    void Delete(LexTable& t)
    {
        delete[] t.table; t.table = NULL; t.size = t.maxsize = 0;
    }
};