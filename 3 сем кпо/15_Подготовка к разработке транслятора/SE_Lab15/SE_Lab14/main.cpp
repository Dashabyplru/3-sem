#include "stdafx.h"


//--------------------------------------ТЕСТ geterror и geterrorin
//int _tmain(int argc, _TCHAR* argv[])
//{
//    setlocale(LC_ALL, "rus");
//    std::cout << "---- тест Error::geterror   ---" << std::endl << std::endl;
//    try { throw ERROR_THROW(100); }
//    catch (Error::ERROR e)
//    {
//        std::cout << "Ошибка " << e.id << ": " << e.message << std::endl << std::endl;
//    };
//
//    std::cout << "---- тест Error::geterrorin  ---" << std::endl << std::endl;
//    try { throw ERROR_THROW_IN(111, 7, 7); }
//    catch (Error::ERROR e)
//    {
//        std::cout << "Ошибка " << e.id << ": " << e.message
//            << ", строка " << e.inext.line
//            << ", позиция " << e.inext.col << std::endl << std::endl;
//    };
//
//    system("pause");
//    return 0;
//};



//тестирование getparm
//int _tmain(int argc, _TCHAR* argv[])
//{
//    setlocale(LC_ALL, "rus");
//    std::cout << "---- тест Parm::getparm  ---" << std::endl << std::endl;
//    try
//    {
//        Parm::PARM parm = Parm::getparm(argc, argv);
//        std::wcout << L"-in:" << parm.in << ", -out:" << parm.out << ", -log:" << parm.log << std::endl << std::endl;
//    }
//    catch (Error::ERROR e)
//    {
//        std::cout << "Ошибка " << e.id << ": " << e.message << std::endl << std::endl;
//    }
//
//    system("pause");
//    return 0;
//};

//тестирование getin
int _tmain(int argc, _TCHAR* argv[])
{
    setlocale(LC_ALL, "rus");
    std::cout << "---- тест In::getin   ---" << std::endl << std::endl;
    try
    {
        
        Parm::PARM parm = Parm::getparm(argc, argv);
        In::IN in = In::getin(parm.in);
        Out::getout(parm.out, in);
        std::cout << in.text << std::endl;
        std::cout << "Всего символов: " << in.size << std::endl;
        std::cout << "Всего строк: " << in.lines << std::endl;
        std::cout << "Пропущено: " << in.ignor << std::endl;
    }
    catch (Error::ERROR e)
    {
       std::cout << "Ошибка " << e.id << ": " << e.message << std::endl << std::endl;
    };
//    system("pause");
//    return 0;
//};


//тестирование создания log-файла
//int _tmain(int argc, _TCHAR* argv[]) {
//    setlocale(LC_ALL, "rus");
    Log::LOG log = Log::INITLOG;
    Parm::PARM parm;
    try
    {
        parm = Parm::getparm(argc, argv);
        log = Log::getlog(parm.log);
        Log::WriteLine(log, (char*)"Тест:", (char*)" без ошибок \n", "");
        Log::WriteLine(log, (wchar_t*)L"Тест:", (wchar_t*)L" без ошибок \n", L"");
        Log::WriteLog(log);
        Log::WriteParm(log, parm);
        In::IN in = In::getin(parm.in);
        Log::WriteIn(log, in);
        Log::Close(log);
    }
    catch (Error::ERROR e) {
        Log::WriteError(log, e);
        Out::writeError(parm.out, e);
    };
    return 0;
}
