#include "stdafx.h"
#include "fst.h"


namespace FST
{
    //RELATION
    RELATION::RELATION(char c, short ns)
    {
        symbol = c;
        nnode = ns;
    }

    //NODE
    NODE::NODE()
    {
        n_relation = 0;
        relations = nullptr;
    }

    NODE::NODE(short n, RELATION rel, ...)
    {
        n_relation = n;
        relations = new RELATION[n];
        relations[0] = rel;

        va_list args;
        va_start(args, rel);
        for (short i = 1; i < n; i++)
        {
            relations[i] = va_arg(args, RELATION);
        }
        va_end(args);
    }

    //FST
    FST::FST(const char* s, short ns, NODE* nodes_array)
    {
        size_t len = strlen(s) + 1;
        string = new char[len];
        strcpy_s(string, len, s);

        position = 0;
        nstates = ns;

        nodes = new NODE[ns];
        for (short i = 0; i < ns; i++)
        {
            nodes[i] = nodes_array[i];
        }

        rstates = new short[ns];
        rstates[0] = 0;
        for (short i = 1; i < ns; i++)
        {
            rstates[i] = -1;
        }
    }

    //EXECUTE
    bool execute(FST& fst)
    {
        short length = (short)strlen(fst.string);
        short* next_states = new short[fst.nstates];

        fst.rstates[0] = 0;
        for (short i = 1; i < fst.nstates; i++) fst.rstates[i] = -1;


        for (fst.position = 0; fst.position < length; fst.position++)
        {
            char current_char = fst.string[fst.position];


            for (short i = 0; i < fst.nstates; i++) next_states[i] = -1;
            bool has_transitions = false;

             
            for (short s = 0; s < fst.nstates; s++)
            {
                if (fst.rstates[s] == fst.position)
                {
                    NODE node = fst.nodes[s];
                    for (short r = 0; r < node.n_relation; r++)
                    {
                        if (node.relations[r].symbol == current_char)
                        {
                            short target_node = node.relations[r].nnode;
                            next_states[target_node] = (short)(fst.position + 1);
                            has_transitions = true;
                        }
                    }
                }
            }

            for (short i = 0; i < fst.nstates; i++)
            {
                fst.rstates[i] = next_states[i];
            }

            if (!has_transitions)
            {
                delete[] next_states;
                return false;
            }
        }

        delete[] next_states;
        return (fst.rstates[fst.nstates - 1] == length);
    }
}
