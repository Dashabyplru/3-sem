#include "stdafx.h"
#include "Error.h"
#include "IT.h"

namespace IT
{
    Entry::Entry()
    {
        idxfirstLE = IT_NULLIDX; id[0] = 0;
        datatype = IT_UNDEF; idtype = IT_V;
        memset(&value, 0, sizeof(value));
    }
    Entry::Entry(int idx, const char* n, DATATYPE dt, IDTYPE it)
    {
        idxfirstLE = idx;
        strcpy_s(id, n);
        datatype = dt; idtype = it;
        memset(&value, 0, sizeof(value));   // integer -> 0, string -> длина 0 (спецификация)
    }

    IdTable Create(int size)
    {
        IdTable t; t.maxsize = size; t.size = 0; t.table = new Entry[size];
        return t;
    }

    void Add(IdTable& t, Entry e)
    {
        if (t.size >= IT_MAXSIZE) throw ERROR_THROW(202);
        if (t.size >= t.maxsize)
        {
            int ns = t.maxsize * 2; if (ns > IT_MAXSIZE) ns = IT_MAXSIZE;
            Entry* nt = new Entry[ns];
            memcpy(nt, t.table, sizeof(Entry) * t.size);
            delete[] t.table; t.table = nt; t.maxsize = ns;
            if (t.size >= t.maxsize) throw ERROR_THROW(206);
        }
        t.table[t.size++] = e;
    }

    Entry GetEntry(IdTable& t, int n) { return t.table[n]; }

    int IsId(IdTable& t, const char id[])
    {
        for (int i = 0; i < t.size; i++)
            if (t.table[i].idtype != IT_L && strcmp(t.table[i].id, id) == 0) return i;
        return IT_NULLIDX;
    }

    int IsLiteral(IdTable& t, DATATYPE dt, int vint, const char* str)
    {
        for (int i = 0; i < t.size; i++)
        {
            Entry& e = t.table[i];
            if (e.idtype != IT_L || e.datatype != dt) continue;
            if (dt == IT_INT && e.value.vint == vint) return i;
            if (dt == IT_STR && str && strcmp(e.value.vstr.str, str) == 0) return i;
        }
        return IT_NULLIDX;
    }

    void Delete(IdTable& t)
    {
        delete[] t.table; t.table = NULL; t.size = t.maxsize = 0;
    }
};