#include "stdafx.h"
#include "Parm.h"
#include "Error.h"


namespace Parm
{
    PARM getparm(int argc, _TCHAR* argv[])
    {
        PARM parm;
        // Обнуляем буферы строк перед началом работы
        wmemset(parm.in, 0, PARM_MAX_SIZE);
        wmemset(parm.out, 0, PARM_MAX_SIZE);
        wmemset(parm.log, 0, PARM_MAX_SIZE);

        bool in_found = false; // Флаг проверки присутствия обязательного параметра -in:

        // Перебираем все переданные аргументы, пропуская argv[0] (имя самого .exe файла)
        for (int i = 1; i < argc; i++)
        {
            // Если длина строки аргумента превышает лимит, генерируем ошибку 104
            if (wcslen(argv[i]) >= PARM_MAX_SIZE)
            {
                ERROR_THROW(104);
            }

            // Ищем вхождение ключа -in: в начале текущего аргумента
            if (wcsstr(argv[i], PARM_IN) == argv[i])
            {
                wcscpy_s(parm.in, argv[i] + wcslen(PARM_IN)); // Копируем путь, идущий сразу за ключом
                in_found = true;
            }
            // Ищем вхождение ключа -out:
            else if (wcsstr(argv[i], PARM_OUT) == argv[i])
            {
                wcscpy_s(parm.out, argv[i] + wcslen(PARM_OUT));
            }
            // Ищем вхождение ключа -log:
            else if (wcsstr(argv[i], PARM_LOG) == argv[i])
            {
                wcscpy_s(parm.log, argv[i] + wcslen(PARM_LOG));
            }
        }

        // Если обязательный параметр -in: отсутствует, выбрасываем ошибку 100
        if (!in_found)
        {
            ERROR_THROW(100);
        }

        // Если параметр -out не задан, формируем его на основе имени входного файла + ".out"
        if (wcslen(parm.out) == 0)
        {
            if (wcslen(parm.in) + wcslen(PARM_OUT_DEFAULT_EXT) >= PARM_MAX_SIZE) ERROR_THROW(104);
            wcscpy_s(parm.out, parm.in);
            wcscat_s(parm.out, PARM_OUT_DEFAULT_EXT);
        }

        // Если параметр -log не задан, формируем его на основе имени входного файла + ".log"
        if (wcslen(parm.log) == 0)
        {
            if (wcslen(parm.in) + wcslen(PARM_LOG_DEFAULT_EXT) >= PARM_MAX_SIZE) ERROR_THROW(104);
            wcscpy_s(parm.log, parm.in);
            wcscat_s(parm.log, PARM_LOG_DEFAULT_EXT);
        }

        return parm; // Возвращаем полностью заполненную структуру параметров
    }
}
