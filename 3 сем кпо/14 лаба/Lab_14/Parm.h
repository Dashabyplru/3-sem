#pragma once
#include <tchar.h>

// Префиксы (ключи) параметров командной строки
#define PARM_IN L"-in:"         // Ключ для входного файла (обязательный)
#define PARM_OUT L"-out:"       // Ключ для выходного файла (необязательный)
#define PARM_LOG L"-log:"       // Ключ для файла журнала/протокола (необязательный)

#define PARM_MAX_SIZE 300       // Максимальная длина пути к файлам

// Расширения файлов по умолчанию, если параметры -out или -log опущены
#define PARM_OUT_DEFAULT_EXT L".out"
#define PARM_LOG_DEFAULT_EXT L".log"

namespace Parm
{
    // Структура для хранения путей ко всем трем рабочим файлам приложения
    struct PARM
    {
        wchar_t in[PARM_MAX_SIZE];
        wchar_t out[PARM_MAX_SIZE];
        wchar_t log[PARM_MAX_SIZE];
    };

    // Функция разбора аргументов argc/argv, переданных операционной системой при старте
    PARM getparm(int argc, _TCHAR* argv[]);
}
