# Полное объяснение проекта SELab18 (компилятор языка SVV-2015)

Все 26 файлов проекта разобраны ниже в логическом порядке работы компилятора. Код приведён с построчными пояснениями.

## 1. Базовая инфраструктура (ЛР 14–16)

### stdafx.h
Предкомпилированный заголовок. Включает стандартные библиотеки и все модули проекта: Error, Parm, In, Out, Log, LEX, MFST. Включается первой директивой в каждом .cpp.

### Error.h / Error.cpp
Таблица ошибок `errors[1000]`. Структура `ERROR { id, message, inext{line,col} }`. Макросы `ERROR_THROW`, `ERROR_THROW_IN`, `ERROR_ENTRY`, `ERROR_ENTRY_NODEF10/100`. Функции `geterror`, `geterrorin`.
Нововведения ЛР17: коды 200–209 (лексические ошибки), 210–219 (предупреждения). ЛР18: коды 600–604 (синтаксические ошибки), серия GRB_ERROR_SERIES=600.

### Parm.h / Parm.cpp
Разбор аргументов командной строки `-in:`, `-out:`, `-log:`. Структура `PARM { in,out,log }`. Значения по умолчанию: out=in+.out, log=in+.log. Ошибка 100/104.

### In.h / In.cpp
`IN` — входной текст (Windows-1251), таблица кодов символов (T/F/I/замена). `getin` читает файл, проверяет символы, считает строки. `TEXT` (ЛР17) — нормализованный текст с картой координат `line`/`col`. `prepare` сворачивает пробелы, удаляет пробелы у сепараторов, заменяет '\n' на '|', сохраняет пробелы внутри строковых литералов.

### Out.h / Out.cpp
Вывод преобразованного текста в файл. `getout`, `WriteText` (заменяет '|' на '\n'), `Close`.

### Log.h / Log.cpp
Протокол. `WriteLine` (varargs), `WriteLog`, `WriteParm`, `WriteIn`, `WriteError`. ЛР17: `WriteLT`, `WriteIT`, `WriteSummary`, `WriteLTDebug`.

### FST.h / FST.cpp
НКА: RELATION, NODE, FST. Функции step, execute, recognize. recognize — обёртка, не владеет графом.

### Graphs.h / Graphs.cpp
Графы переходов ключевых слов и идентификаторов. build, word, one. init/destroy. gId: [a-z]{1,5}; gIntLit: [0-9]+; gStrLit: '...'.

## 2. Лексический анализ (ЛР17)

### LT.h / LT.cpp
`Entry { lexema, sn, idxTI, op }`. `LexTable` с динамическим ростом. Лексемы LEX_*. `LEX_END='$'` (ЛР18 маркер конца ленты).

### IT.h / IT.cpp
`Entry` с id, datatype (int/str), idtype (V/F/P/L/T), value (union). `IdTable`. `IsId`, `IsLiteral` (дедупликация). Динамический рост до IT_MAXSIZE=65536.

### LEX.h / LEX.cpp
`LEX { lextable, idtable, errors, warnings }`. `analyze` строит ТЛ и ТИ: распознаёт строковые/целочисленные литералы, ключевые слова, идентификаторы с префиксами области видимости, операции. Добавляет `$` в конце. Восстановление после ошибок (правила 12-14).

## 3. Синтаксический анализ (ЛР18)

### GRB.h / GRB.cpp
Грамматика Грейбах. `Rule`, `Chain`, `Greibach`. Терминалы >0, нетерминалы <0. Правила для S,N,E,M,F,W. getGreibach().

### MFST.h / MFST.cpp
Магазинный автомат. `step()` — NS_OK/TS_OK и т.д. `start()` — цикл. Сохранение/восстановление состояний. Диагностика из 3 сообщений. Вывод последовательности правил.

## 4. Главный файл

### SELab18.cpp
Точка входа. Порядок: getparm → getlog → getin → prepare → getout → WriteText → analyze → WriteLT/WriteIT/WriteSummary → если errors==0: MFST. Очистка ресурсов.

## Сквозная работа компилятора
1. Чтение input.svv в In::getin → IN (текст + таблица кодов).
2. In::prepare → TEXT (нормализованный, '|' сепараторы, карты line/col).
3. Out::WriteText → output.txt.
4. LEX::analyze → LT (лексемы) + IT (идентификаторы), ошибки/предупреждения. В конце LT добавляется '$'.
5. Log выводит LT, IT, итог.
6. Если errors==0: MFST::Mfst(lex, GRB::getGreibach()); mfst.start() — разбор магазинным автоматом по правилам Грейбах. При успехе savededucation + printrules.
7. Освобождение памяти.
