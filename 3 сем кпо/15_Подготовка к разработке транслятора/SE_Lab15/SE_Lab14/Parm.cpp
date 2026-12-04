#include "stdafx.h"

namespace Parm
{
    PARM getparm(int argc, _TCHAR* argv[])
    {
        PARM parm;

        bool is_in_set = false;
        bool is_out_set = false;
        bool is_log_set = false;

        for (int i = 1; i < argc; i++)
        {
            
            if (wcslen(argv[i]) >= PARM_MAX_SIZE)
            {
                throw ERROR_THROW(104);
            }

           
            wchar_t* ptr_in = wcsstr(argv[i], PARM_IN);
            if (ptr_in != nullptr)
            {
                wcscpy_s(parm.in, PARM_MAX_SIZE, ptr_in + wcslen(PARM_IN));
                is_in_set = true;
            }

          
            wchar_t* ptr_out = wcsstr(argv[i], PARM_OUT);
            if (ptr_out != nullptr)
            {
                wcscpy_s(parm.out, PARM_MAX_SIZE, ptr_out + wcslen(PARM_OUT));
                is_out_set = true;
            }

          
            wchar_t* ptr_log = wcsstr(argv[i], PARM_LOG);
            if (ptr_log != nullptr)
            {
                wcscpy_s(parm.log, PARM_MAX_SIZE, ptr_log + wcslen(PARM_LOG));
                is_log_set = true;
            }
        }

        if (!is_in_set)
        {
            throw ERROR_THROW(100);
        }

        if (!is_out_set)
        {
            wcscpy_s(parm.out, PARM_MAX_SIZE, parm.in);
            wcsncat_s(parm.out, PARM_MAX_SIZE, PARM_OUT_DEFAULT_EXT, wcslen(PARM_OUT_DEFAULT_EXT));
        }

        if (!is_log_set)
        {
            wcscpy_s(parm.log, PARM_MAX_SIZE, parm.in);
            wcsncat_s(parm.log, PARM_MAX_SIZE, PARM_LOG_DEFAULT_EXT, wcslen(PARM_LOG_DEFAULT_EXT));
        }

        return parm;
    }
}
