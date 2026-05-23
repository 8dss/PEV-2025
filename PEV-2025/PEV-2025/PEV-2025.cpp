#include "stdafx.h"
#include <fstream> 
#include <iostream>
#include <locale>
#include <codecvt>

int wmain(int argc, wchar_t* argv[]) {
    setlocale(LC_ALL, "ru");

    std::wofstream traceFile;          
    Log::LOG log = Log::INTLOG;

    try {
        Parm::PARM parm = Parm::getparm(argc, argv);
        log = Log::getlog((parm.log));

        std::wcout << L"-in: " << parm.in
            << L", -out: " << parm.outASM
            << L", -log: " << parm.log
            << L", -trace: " << parm.trace << std::endl;

        In::IN in = In::getin(parm.in);
        LA::Tables Tables = LA::Lex_analyz(in);
        std::wcout << L"Лексический анализ выполнен успешно.\n";

        LA::Inf inf;
        Log::WriteLine(log, " ТЕСТ:", " без ошибок\n", "");
        Log::WriteLog(log);
        Log::WriteParm(log, parm);
        Log::WriteIn(log, in);
        Log::WriteLine(log, "\n\n", "");

        IT::PrintTable(Tables.idTable);
        LT::PrintTable(Tables.LexTable);

        MFST_TRACE_START
            MFST::Mfst mfst(Tables, GRB::getGreibach());
        mfst.start();
        mfst.printrules();
        std::wcout << L"Синтаксический анализ выполнен успешно.\n";

        std::vector<SA::Function> functions = SA::SemAnalysis(Tables);
        std::wcout << L"Семантический анализ выполнен успешно.\n";

        GenASM::Generation(parm.outASM, Tables, functions);
        std::wcout << L"Ассемблер успешно сгенерирован.\n";

        LT::PrintTablePolish(Tables.LexTable);
        std::wcout << L"Польская запись успешно записана.\n";

        Log::WriteLine(log, "\n\n", "");
        Log::Close(log);
        
        std::wcout << L"\nВсе этапы выполнены успешно!\n";
    }
    catch (Error::ERROR error) {

        std::cout << "Ошибка " << error.id << ": " << error.message
                  << " (строка " << error.inext.line
                  << ", позиция " << error.inext.col << ")" << std::endl;
        Log::WriteError(log, error);   
    }
    catch (const std::exception& e) {
        std::wcout << L"Стандартное исключение: ";
        std::cout << e.what() << std::endl;
    }
    catch (...) {
        std::wcout << L"Неизвестная ошибка!" << std::endl;
    }

    system("pause");
}
