#pragma once
#include <iostream>

namespace FST
{
    struct RELATION       // ребро: символ -> вершина графа переходов КА
    {
        char symbol;      // символ перехода
        short nnode;      // номер смежной вершины
        RELATION(
            char c = 0x00,    // символ перехода
            short ns = 0      // новое состояние
        );
    };

    struct NODE           // вершина графа переходов
    {
        short n_relation;        // количество инцидентных ребер
        RELATION* relations;     // инцидентные ребра
        NODE();
        NODE(
            short n,             // количество инцидентных ребер
            RELATION rel, ...    // список ребер
        );
    };

    struct FST            // недетерминированный конечный автомат
    {
        char* string;      // цепочка (строка, завершается 0x00)
        short position;    // текущая позиция в цепочке
        short nstates;     // количество состояний автомата
        NODE* nodes;       // граф переходов
        short* rstates;    // возможные состояния автомата на данной позиции

        // Исправленный безопасный конструктор через явный массив
        FST(
            const char* s,
            short ns,
            NODE* nodes_array
        );
    };

    bool execute(          // выполнить распознавание цепочки
        FST& fst
    );
}
 