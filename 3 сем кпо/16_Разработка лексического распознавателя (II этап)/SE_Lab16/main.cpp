#include "stdafx.h"


int _tmain(int argc, _TCHAR* argv[])
{
    setlocale(LC_ALL, "rus");

    FST::NODE my_nodes[] = {
        //Слово "begin;" (0 -> 5)
        FST::NODE(1, FST::RELATION('b', 1)),   // 0
        FST::NODE(1, FST::RELATION('e', 2)),   // 1
        FST::NODE(1, FST::RELATION('g', 3)),   // 2
        FST::NODE(1, FST::RELATION('i', 4)),   // 3
        FST::NODE(1, FST::RELATION('n', 5)),   // 4
        FST::NODE(1, FST::RELATION(';', 6)),   // 5

        //Пробелы (□)* перед return;
        FST::NODE(2, FST::RELATION(' ', 6), FST::RELATION('r', 7)), // 6

        //Слово "return;" (7 -> 12)
        FST::NODE(1, FST::RELATION('e', 8)),   // 7
        FST::NODE(1, FST::RELATION('t', 9)),   // 8
        FST::NODE(1, FST::RELATION('u', 10)),  // 9
        FST::NODE(1, FST::RELATION('r', 11)),  // 10
        FST::NODE(1, FST::RELATION('n', 12)),  // 11
        FST::NODE(1, FST::RELATION(';', 13)),  // 12

        //Пробелы (□)* перед abs
        FST::NODE(2, FST::RELATION(' ', 13), FST::RELATION('a', 14)), // 13

        //abs(calc+pr); (14 -> 25)
        FST::NODE(1, FST::RELATION('b', 15)),  // 14
        FST::NODE(1, FST::RELATION('s', 16)),  // 15
        FST::NODE(1, FST::RELATION('(', 17)),  // 16

        FST::NODE(2, FST::RELATION('c', 18), FST::RELATION('p', 21)), //17
        FST::NODE(1, FST::RELATION('a', 19)),  // 18
        FST::NODE(1, FST::RELATION('l', 20)),  // 19
        FST::NODE(1, FST::RELATION('c', 22)),  // 20
        FST::NODE(1, FST::RELATION('r', 22)),  // 21
        FST::NODE(1, FST::RELATION(')', 23)),  // 22
        FST::NODE(1, FST::RELATION(';', 24)),  // 23

        //Цикл: ещё abs | пробел 
        FST::NODE(3, FST::RELATION('a', 14), FST::RELATION(' ', 25), FST::RELATION('e', 26)), // 24

        //Пробел перед '*'
        FST::NODE(2, FST::RELATION(' ', 25), FST::RELATION('e', 26)),  // 25

        //Слово "end;" (29 -> 32)
        FST::NODE(1, FST::RELATION('n', 27)),  // 26
        FST::NODE(1, FST::RELATION('d', 28)),  // 27
        FST::NODE(1, FST::RELATION(';', 29)),  // 28

        //'o' после ';'
        FST::NODE(1, FST::RELATION('o', 29)),  // 29

        FST::NODE()
    };

    short nstates = 30; // Всего 30 состояния (индексы 0..29)

    // Массив из 9 тестовых цепочек (7 успешных + 2 с ошибкой)
    const char* test_chains[] = {
        // --- 7 распознаваемых цепочек ---
        "begin;return;abs(calc);end;",                    // Тест 1: calc
        "begin;       return;  abs(pr);  end;ooooooo",    // Тест 2: pr
        "begin;return;abs(pr);abs(calc);end;",            // Тест 3: pr и calc
        "begin; return; abs(calc); end;o",                // Тест 4: calc
        "begin;return;abs(calc);abs(pr);abs(calc);end;ooo", // Тест 5: чередование
        "begin;   return;abs(pr);end;",                   // Тест 6: pr
        "begin;return;  abs(calc);end;oooo",              // Тест 7: calc

        // --- 2 нераспознаваемые цепочки ---
        "begin;return;end;",                              // Тест 8: нет abs()
        "begin;return;abs(calc+pr);end;oooooX"            // Тест 9: + не поддерживается и X в конце
    };

    std::cout << "Запуск тестирования конечного автомата..." << std::endl << std::endl;

    // Проходим по всем тестам в цикле без выноса в отдельную функцию
    for (int i = 0; i < 9; i++)
    {
        std::cout << "Тест " << (i + 1) << ": \"" << test_chains[i] << "\"" << std::endl;

        FST::FST fst(test_chains[i], nstates, my_nodes);

        if (FST::execute(fst))
        {
            std::cout << " -> РАСПОЗНАНА успешно!" << std::endl;
        }
        else
        {
            std::cout << " -> НЕ РАСПОЗНАНА. Ошибка на позиции: "
                << fst.position
                << " (символ: '" << test_chains[i][fst.position] << "')" << std::endl;
        }
    }

    std::cout << std::endl << "Тестирование завершено." << std::endl;
    system("pause");
    return 0;
}