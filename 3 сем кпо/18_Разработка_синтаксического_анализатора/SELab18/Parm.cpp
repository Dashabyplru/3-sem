#include "stdafx.h"
#include "Error.h"
#include "Parm.h"

namespace Parm
{
    PARM getparm(int argc, _TCHAR* argv[])
    {
        PARM parm = { L"", L"", L"" };
        bool fin = false, fout = false, flog = false;

        for (int i = 1; i < argc; i++)
        {
            if (wcslen(argv[i]) >= PARM_MAX_SIZE) throw ERROR_THROW(104);

            if (wcsstr(argv[i], PARM_IN) == argv[i])
            {
                wcscpy_s(parm.in, argv[i] + wcslen(PARM_IN));  fin = true;
            }
            else if (wcsstr(argv[i], PARM_OUT) == argv[i])
            {
                wcscpy_s(parm.out, argv[i] + wcslen(PARM_OUT)); fout = true;
            }
            else if (wcsstr(argv[i], PARM_LOG) == argv[i])
            {
                wcscpy_s(parm.log, argv[i] + wcslen(PARM_LOG)); flog = true;
            }
        }

        if (!fin) throw ERROR_THROW(100);                 // -in: обязателен

        if (!fout)                                        // -out: по умолчанию = in + ".out"
        {
            if (wcslen(parm.in) + wcslen(PARM_OUT_DEFAULT_EXT) >= PARM_MAX_SIZE) throw ERROR_THROW(104);
            wcscpy_s(parm.out, parm.in);
            wcsncat_s(parm.out, PARM_MAX_SIZE, PARM_OUT_DEFAULT_EXT, wcslen(PARM_OUT_DEFAULT_EXT));
        }
        if (!flog)                                        // -log: по умолчанию = in + ".log"
        {
            if (wcslen(parm.in) + wcslen(PARM_LOG_DEFAULT_EXT) >= PARM_MAX_SIZE) throw ERROR_THROW(104);
            wcscpy_s(parm.log, parm.in);
            wcsncat_s(parm.log, PARM_MAX_SIZE, PARM_LOG_DEFAULT_EXT, wcslen(PARM_LOG_DEFAULT_EXT));
        }
        return parm;
    }
};