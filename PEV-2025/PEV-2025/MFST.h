#pragma once
#include <fstream>
#include <stack>
#include"Error.h"
#include <iostream>
#include <iomanip>
#include <locale>
#include "tchar.h"
#include "GRB.h"
#include "LA.h"
using namespace std;
#define MFST_DIAGN_MAXSIZE 3 * ERROR_MAXSIZE_MESSAGE
#define MFST_DIAGN_NUMBER 3

#define MFST_TRACE_START traceFile.open("in.txt.trace");			traceFile << std::setw(4)  << std::left << "Шаг" << ": " \
									  << std::setw(20) << std::left << "Правило" \
									  << std::setw(30) << std::left << "Входная лента" \
									  << std::setw(20) << std::left << "Стек" \
									  << std::endl;

#define MFST_TRACE1		traceFile << std::setw(4) << std::left << ++FST_TRACE_n << ": " \
								  << std::setw(20) << std::left << rule.getCRule(rbuf, nrulechain) \
								  << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) \
								  << std::setw(20) << std::left << getCSt(sbuf) \
								  << std::endl;

#define MFST_TRACE2		traceFile << std::setw(4) << std::left << FST_TRACE_n<<": " \
								  << std::setw(20) << std::left << " " \
								  << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) \
								  << std::setw(20) << std::left << getCSt(sbuf) \
								  << std::endl;

#define MFST_TRACE3		traceFile << std::setw(4) << std::left << ++FST_TRACE_n <<": " \
								  << std::setw(20) << std::left << " " \
								  << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) \
								  << std::setw(20) << std::left << getCSt(sbuf) \
								  << std::endl;

#define MFST_TRACE4(c)		traceFile << std::setw(4) << std::left << ++FST_TRACE_n << ": " << std::setw(20) << std::left << c <<std::endl; 
#define MFST_TRACE5(c)		traceFile << std::setw(4) << std::left << FST_TRACE_n << ": " << std::setw(20) << std::left << c << std::endl; 
#define MFST_TRACE6(c, k)	traceFile << std::setw(4) << std::left << FST_TRACE_n << ": " << std::setw(20) << std::left << c << k << std::endl; 
#define MFST_TRACE7			traceFile << std::setw(4) << std::left << state.lenta_position << ": " \
									  << std::setw(20) << std::left << rule.getCRule(rbuf, state.nrulechain) \
									  << std::endl;

typedef std::stack<short> MFSTSTACK;	

namespace MFST {

	struct MfstState {					
		short lenta_position;			
		short nrule;					
		short nrulechain;				
		MFSTSTACK st;					
		MfstState();

		MfstState(
			short pposition,			
			MFSTSTACK pst,				
			short pnrulechain			
		);

		MfstState(
			short pposition,			
			MFSTSTACK pst,				
			short pnrule,				
			short pnrulechain			
		);
	};

	struct Mfst {				

		enum RC_STEP {			
			NS_OK,				// найдено правило и цепочка, цепочка записана в стек
			NS_NORULE,			// не найдено правило грамматики (ошибка в грамматике)
			NS_NORULECHAIN,		// не найдена подходящая цепочка правила (ошибка в исходном коде)
			NS_ERROR,			// неизвестный нетерминальный символ грамматики
			TS_OK,				// тек. символ ленты == вершине стека, продвинулась лента, pop стека
			TS_NOK,				// тек. символ ленты != вершине стека, восстановлено состояние
			LENTA_END,			// текущая позиция ленты >= lenta_size
			SURPRISE			// неожиданный код возврата (ошибка в step)
		};

		struct MfstDiagnosis {				
			short lenta_position;			
			RC_STEP rc_step;				
			short nrule;					
			short nrule_chain;				
			MfstDiagnosis();

			MfstDiagnosis(
				short plenta_position,		
				RC_STEP prt_step,			
				short pnrule,				
				short pnrule_chain			
			);
		} diagnosis[MFST_DIAGN_NUMBER];		

		GRBALPHABET* lenta;					
		short lenta_position;				
		short nrule;						
		short nrulechain;					
		short lenta_size;					
		GRB::Greibach grebach;				
		LA::Tables lex;						
		MFSTSTACK st;						
		std::stack<MfstState> storestate;	
		Mfst();

		Mfst(
			LA::Tables pt,					
			GRB::Greibach pgrebach			
		);

		char* getCSt(char* buf);			
		char* getCLenta(char* buf, short pos, short n = 25);	
		char* getDiagnosis(short n, char* buf);					
		bool savestate();					
		bool restate();						
		bool push_chain(					
			GRB::Rule::Chain chain			
		);

		RC_STEP step();						
		bool start();						
		bool savediagnosis(
			RC_STEP pprc_step				
		);

		void printrules();					

		struct Deducation {					
			short size;						
			short* nrules;					
			short* nrulechains;				
			Deducation() { size = 0; nrules = 0; nrulechains = 0; };
		} deducation;

		bool savededucation();				
	};
}
