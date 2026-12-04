#include "stdafx.h"

// .\SELab18.exe -in:input.svv -out:output.txt -log:protocol.log

int _tmain(int argc, _TCHAR* argv[])
{
    setlocale(LC_ALL, "rus");
    Log::LOG log = Log::INITLOG;
    Out::OUT out = Out::INITOUT;

    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);      // 100 / 104
        log = Log::getlog(parm.log);                      // 112
        Log::WriteLog(log);
        Log::WriteParm(log, parm);

        In::IN in = In::getin(parm.in);                   // 110 / 111 / 114
        Log::WriteIn(log, in);

        In::TEXT t = In::prepare(in);                     // свёртка пробелов + '|'
        out = Out::getout(parm.out);                      // 113
        Out::WriteText(out, t);

        LEX::LEX lex = LEX::analyze(t, log);              // ТЛ + ТИ + диагностика
        Log::WriteLT(log, lex.lextable);
        Log::WriteIT(log, lex.idtable);
        Log::WriteSummary(log, lex.errors, lex.warnings);

        std::cout << "Лексем: " << lex.lextable.size
            << ", идентификаторов: " << lex.idtable.size
            << ", ошибок: " << lex.errors
            << ", предупреждений: " << lex.warnings << std::endl;

        // ---- Синтаксический анализ (лаб.18) ----
        if (lex.errors == 0)
        {
            MFST_TRACE_START
                MFST::Mfst mfst(lex, GRB::getGreibach());
            if (mfst.start())
            {
                mfst.savededucation();
                mfst.printrules();
            }
        }

        LEX::freeLEX(lex);
        In::freeTEXT(t);
        In::freeIN(in);
        Out::Close(out); out.stream = NULL;
        Log::Close(log); log.stream = NULL;
    }
    catch (Error::ERROR e)
    {
        Log::WriteError(log, e);
        if (log.stream) { Log::Close(log); log.stream = NULL; }
    }
    catch (...)
    {
        Log::WriteError(log, Error::geterror(1));
        if (log.stream) { Log::Close(log); log.stream = NULL; }
    }

    system("pause");
    return 0;
}
