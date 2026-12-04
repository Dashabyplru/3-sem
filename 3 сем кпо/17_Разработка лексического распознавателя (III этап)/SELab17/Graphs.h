#pragma once
#include "FST.h"

namespace Graphs                         // графы переходов лексем SVV-2015
{
    struct EDGE { short from; char symbol; short to; };   // ребро графа
    struct GRAPH { short nstates; FST::NODE* nodes; };     // готовый граф для FST

    extern GRAPH gInteger, gString, gFunction, gDeclare, gReturn, gPrint, gMain,
        gId, gIntLit, gStrLit, gSemicolon, gComma, gLBrace, gRBrace,
        gLParen, gRParen, gAssign, gOp;

    void init();                         // построить все графы (один раз)
    void destroy();                      // освободить память графов
};