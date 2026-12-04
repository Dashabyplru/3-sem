# Полное объяснение проекта SELab18 (компилятор языка SVV-2015)

Ниже разобраны все 26 файлов проекта (13 пар .h/.cpp) в логическом порядке работы компилятора. Для каждого файла: резюме, код и построчное объяснение.

---

## 1. Базовая инфраструктура (ЛР 14–16)

### 1.1 stdafx.h
**Резюме:** предкомпилированный заголовок. Включается первым во всех .cpp. Содержит стандартные заголовки и все модули проекта.

```cpp
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <tchar.h>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <locale>
#include <cwchar>
#include <cstdarg>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <ctime>
#include <climits>
#include <utility>
#include <stack>
#include "Error.h"
#include "Parm.h"
#include "In.h"
#include "Out.h"
#include "Log.h"
#include "LEX.h"
#include "MFST.h"
```
**Пояснения:** `#pragma once` защищает от повторного включения. `_CRT_SECURE_NO_WARNINGS` отключает предупреждения MSVC о небезопасных функциях. `<utility>` нужен для std::swap в FST.cpp, `<stack>` — для std::stack в MFST.h. Порядок: сначала стандартные, потом модули проекта.

### 1.2 Error.h
**Резюме:** определение структуры ошибки и макросов. ЛР14 база; ЛР17 добавляет коды 200–219; ЛР18 — 600–604.

```cpp
#pragma once
#define ERROR_THROW(id) Error::geterror(id);
#define ERROR_THROW_IN(id, l, c) Error::geterrorin(id, l, c);
#define ERROR_ENTRY(id, m) {id, m, {-1, -1}}
#define ERROR_MAXSIZE_MESSAGE 200
#define ERROR_ENTRY_NODEF(id) ERROR_ENTRY(-id, "Неопределенная ошибка")
#define ERROR_ENTRY_NODEF10(id) ...
#define ERROR_ENTRY_NODEF100(id) ...
#define ERROR_MAX_ENTRY 1000
namespace Error {
    struct ERROR {
        int id;
        char message[ERROR_MAXSIZE_MESSAGE];
        struct IN { short line; short col; } inext;
    };
    ERROR geterror(int id);
    ERROR geterrorin(int id, int line, int col);
}
```
**Пояснения:** `ERROR_ENTRY` — инициализатор структуры ERROR. `ERROR_ENTRY_NODEF` создаёт заготовку с отрицательным id. `NODEF10/100` — макросы для заполнения 10/100 слотов. `ERROR_THROW` формирует и бросает исключение. `inext` хранит координаты (-1 если нет).

### 1.3 Error.cpp
**Резюме:** таблица `errors[1000]` и реализация geterror/geterrorin. Коды:
- 0–99 системные
- 100–109 параметры
- 110–119 файлы
- 200–209 лексические ошибки (ЛР17)
- 210–219 предупреждения (ЛР17)
- 600–604 синтаксические (ЛР18)

```cpp
ERROR geterror(int id) {
    if (id <= 0 || id >= ERROR_MAX_ENTRY) return errors[0];
    ERROR e = errors[id];
    if (e.id < 0) e.id = id;
    return e;
}
ERROR geterrorin(int id, int line, int col) {
    ERROR e = geterror(id);
    e.inext.line = (short)line;
    e.inext.col = (short)col;
    return e;
}
```
**Пояснения:** если id невалидный — возвращается errors[0] (код 0 «Недопустимый код ошибки»). Для заготовок (id<0) подставляется реальный id.

### 1.4 Parm.h / Parm.cpp
**Резюме:** разбор параметров командной строки. Макросы PARM_IN/PARM_OUT/PARM_LOG. Структура PARM.

```cpp
PARM getparm(int argc, _TCHAR* argv[]) {
    PARM parm = { L"", L"", L"" };
    bool fin=false, fout=false, flog=false;
    for (int i=1; i<argc; i++) {
        if (wcslen(argv[i]) >= PARM_MAX_SIZE) throw ERROR_THROW(104);
        if (wcsstr(argv[i], PARM_IN) == argv[i]) { wcscpy_s(parm.in, argv[i]+wcslen(PARM_IN)); fin=true; }
        else if (...) ...
    }
    if (!fin) throw ERROR_THROW(100);
    if (!fout) { ... parm.out = in + ".out"; }
    if (!flog) { ... parm.log = in + ".log"; }
    return parm;
}
```
**Пояснения:** проверяет префикс ключа. Если -out/-log не заданы — формирует имя из -in. Ошибка 104 при превышении длины.

### 1.5 In.h / In.cpp
**Резюме:** чтение и проверка входного файла. Таблица IN_CODE_TABLE (256 элементов). Структуры IN и TEXT (ЛР17).

IN: size, lines, ignor, text, code[256]. TEXT: text, size, line*, col*.

```cpp
IN getin(wchar_t infile[]) {
    // читает по байту, проверяет code[c]: F->ошибка 111, I->счётчик ignor, T->как есть, иначе замена
}
```

```cpp
TEXT prepare(IN& in) {
    // сворачивает пробелы, удаляет пробелы вокруг сепараторов, '\n'->'|'
    // сохраняет пробелы внутри '...'
}
```
**Пояснения:** isSep определяет сепараторы. emit записывает символ с координатами. pend — отложенный пробел. lit — режим внутри литерала.

### 1.6 Out.h / Out.cpp
**Резюме:** вывод нормализованного текста. getout создаёт ofstream (ошибка 113). WriteText заменяет '|' на '\n'.

### 1.7 Log.h / Log.cpp
**Резюме:** протокол. WriteLine с varargs (окончание — пустая строка). WriteLog/WriteParm/WriteIn/WriteError. ЛР17: WriteLT, WriteIT, WriteSummary, WriteLTDebug.

WriteLT печатает лексемы по строкам (sn). WriteIT печатает таблицу идентификаторов. WriteError различает ошибку/предупреждение по коду 210–219.

### 1.8 FST.h / FST.cpp
**Резюме:** НКА с ε-свободными переходами. RELATION{symbol,nnode}, NODE, FST. step меняет массивы rstates. execute прогоняет всю строку. recognize — обёртка.

```cpp
bool step(FST& fst, short*& rstates) {
    std::swap(rstates, fst.rstates);
    for (...) if (rstates[i]==fst.position) for (...) if (symbol==string[position]) { rstates[nnode]=position+1; rc=true; }
    return rc;
}
```

### 1.9 Graphs.h / Graphs.cpp
**Резюме:** графы переходов. build строит NODE[] из списка EDGE. B — накопитель рёбер с методами a (add) и r (range). word — ключевое слово цепочкой. init строит все графы. destroy освобождает.

gId: 6 состояний, переходы a-z из каждого состояния в следующее и в финальное (5). gIntLit: цифры. gStrLit: '...' с алфавитом In.

---

## 2. Лексический анализ (ЛР17)

### 2.1 LT.h / LT.cpp
**Резюме:** таблица лексем. Entry{lexema, sn, idxTI, op}. Динамический рост до LT_MAXSIZE. LEX_END='$' добавлен в ЛР18.

### 2.2 IT.h / IT.cpp
**Резюме:** таблица идентификаторов. DATATYPE: IT_INT/IT_STR. IDTYPE: V/F/P/L/T. Entry с union value. IsId (без литералов), IsLiteral (дедупликация). Динамический рост.

### 2.3 Graphs — см. выше.

### 2.4 LEX.h / LEX.cpp
**Резюме:** лексический анализатор. Структура LEX{lextable,idtable,errors,warnings}. analyze() строит таблицы.

Ключевые алгоритмы:
- isSep, diag (счётчик ошибок/предупреждений)
- addLiteral (дедупликация через IsLiteral, имя L01, L02…)
- addId (поиск через IsId)
- graphFor — граф по символу
- Главный цикл: пропуск пробелов/сепараторов; обработка строковых/целых литералов, ключевых слов и идентификаторов, разделителей.
- Префикс области видимости: scope = имя функции; идентификаторы внутри получают префикс. declare function сохраняет saved.
- Усечение имён до 5 символов (предупреждение 210).
- Восстановление: после 3 ошибочных фраз подряд — остановка.
- В конце: `LT::Add(lex.lextable, LT::Entry(LEX_END, lastLine))` — маркер '$' (ЛР18).

---

## 3. Синтаксический анализ (ЛР18)

### 3.1 GRB.h / GRB.cpp
**Резюме:** грамматика Грейбах. GRBALPHABET: терминалы >0, нетерминалы <0. Rule{nn,iderror,size,chains[]}. Chain{size,nt[]}. Greibach{size,startN,stbottomT,rules[]}. Методы getRule, getNextChain, getCChain, getCRule.

Грамматика: 6 правил (S,N,E,M,F,W). S→main{...} или function. N→операторы. E→выражения. M→операция. F→параметры. W→аргументы вызова. Ошибки 600–604.

### 3.2 MFST.h / MFST.cpp
**Резюме:** магазинный автомат. MfstState сохраняет позицию, стек, номер правила/цепочки. MFSTSTSTACK — стек short. MFSTSTATE — стек состояний.

RC_STEP: NS_OK, NS_NORULE, NS_NORULECHAIN, NS_ERROR, TS_OK, TS_NOK, LENTA_END, SURPRISE.

Конструктор Mfst(lex, grebach): перекодирует лексемы ленты в терминалы (TS), инициализирует стек: дно '$' и стартовый S.

step(): если вершина стека — нетерминал: ищет правило и цепочку по текущему символу ленты, сохраняет состояние, pop, push_chain. Если терминал: сравнение с лентой, при совпадении pop и продвижение ленты. Иначе восстановление состояния.

start(): цикл step() пока NS_OK/NS_NORULECHAIN/TS_OK/TS_NOK. При LENTA_END — успех.

saveducation сохраняет номера правил из storestate. printrules печатает их.

---

## 4. Главный файл SELab18.cpp

**Резюме:** точка входа. Порядок работы:
1. getparm (100/104)
2. getlog (112), WriteLog, WriteParm
3. getin (110/111/114), WriteIn
4. prepare → t
5. getout (113), WriteText
6. analyze → lex (ТЛ+ТИ+диагностика)
7. WriteLT, WriteIT, WriteSummary
8. Вывод статистики
9. Если errors==0: MFST_TRACE_START; Mfst mfst(lex, getGreibach()); if start() { savededucation; printrules; }
10. Освобождение: freeLEX, freeTEXT, freeIN, Close out/log.

Обработка исключений Error::ERROR и catch(...).

---

## Сквозная работа компилятора

1. Чтение `input.svv`: `In::getin` → IN (текст + таблица кодов символов).
2. `In::prepare` → TEXT: пробелы свёрнуты, сепараторы '|' , карты line/col; пробелы внутри строк сохранены.
3. `Out::WriteText` → `output.txt`.
4. `LEX::analyze` → LT (лексемы) + IT (идентификаторы); диагностика ошибок/предупреждений; в конце LT добавляется '$' (LEX_END) — маркер конца ленты.
5. `Log::WriteLT/WriteIT/WriteSummary` выводят таблицы и итог.
6. При отсутствии ошибок: `MFST::Mfst mfst(lex, GRB::getGreibach())`; `mfst.start()` разбирает ленту магазинным автоматом по правилам грамматики Грейбах. При успехе сохраняется вывод (savededucation) и печатаются правила (printrules).
7. Освобождение памяти и закрытие потоков.