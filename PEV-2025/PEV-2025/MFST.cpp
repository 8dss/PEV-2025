#include <fstream>
#include "MFST.h"
#include"Error.h"
#define ERROR_ZERO_LINE 0
#define ERROR_ZERO_COL 0
int FST_TRACE_n = -1;
char rbuf[205],		
sbuf[205],			
lbuf[1024];			
#define NS(n)	GRB::Rule::Chain::N(n)
#define TS(n)	GRB::Rule::Chain::T(n)
#define ISNS(n)	GRB::Rule::Chain::isN(n)

std::ofstream traceFile("in.txt.trace");		

namespace MFST {


	MfstState::MfstState() {
		lenta_position = 0;
		nrule = -1;
		nrulechain = -1;
	};

	MfstState::MfstState(short pposition, MFSTSTACK pst, short pnrulechain) {
		lenta_position = pposition;
		st = pst;
		nrulechain = pnrulechain;
	};

	MfstState::MfstState(short pposition, MFSTSTACK pst, short pnrule, short pnrulechain) {	
		lenta_position = pposition;
		st = pst;
		nrule = pnrule;
		nrulechain = pnrulechain;
	};

	Mfst::MfstDiagnosis::MfstDiagnosis() {
		lenta_position = -1;
		rc_step = SURPRISE;
		nrule = -1;
		nrule_chain = -1;
	};

	Mfst::MfstDiagnosis::MfstDiagnosis(short plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain) {
		lenta_position = plenta_position;
		rc_step = prc_step;
		nrule = pnrule;
		nrule_chain = pnrule_chain;
	};

	Mfst::Mfst() { lenta = 0; lenta_size = lenta_position = 0; };

	Mfst::Mfst(LA::Tables plex, GRB::Greibach pgrebach) {
		grebach = pgrebach;
		lex = plex;
		lenta = new short[lenta_size = lex.LexTable.size];		
		for (int k = 0; k < lenta_size; k++)
			lenta[k] = TS(lex.LexTable.table[k].lexema);		
		lenta_position = 0;
		st.push(grebach.stbottomT);								
		st.push(grebach.startN);								
		nrulechain = -1;
	};

	Mfst::RC_STEP Mfst::step() {								
		RC_STEP rc = SURPRISE;									
		if (lenta_position < lenta_size) {						
			if (ISNS(st.top())) {								
				GRB::Rule rule;
				if ((nrule = grebach.getRule(st.top(), rule)) >= 0) {
					GRB::Rule::Chain chain;
					if ((nrulechain = rule.getNextChain(lenta[lenta_position], chain, nrulechain + 1)) >= 0) {
						MFST_TRACE1			
							savestate();	
						st.pop();			
						push_chain(chain);	
						rc = NS_OK;			
						MFST_TRACE2			
					}
					else {					
						MFST_TRACE4("TNS_NORULECHAIN/NS_NORULE")
							savediagnosis(NS_NORULECHAIN);
						rc = restate() ? NS_NORULECHAIN : NS_NORULE;	
					};
				}
				else
					rc = NS_ERROR;			
			}
			else if ((st.top() == lenta[lenta_position])) {				

				lenta_position++;										
				st.pop(); nrulechain = -1; rc = TS_OK;
				MFST_TRACE3										
			}
			else {
				MFST_TRACE4("TS_NOK/NS_NORULECHAIN")					
					rc = restate() ? TS_NOK : NS_NORULECHAIN;
			};
		}
		else {
			rc = LENTA_END;
			MFST_TRACE4("LENTA_END")
		};
		return rc;
	};

	bool Mfst::push_chain(GRB::Rule::Chain chain) {
		for (int k = chain.size - 1; k >= 0; k--)
			st.push(chain.nt[k]);
		return true;
	};

	bool Mfst::savestate() {
		storestate.push(MfstState(lenta_position, st, nrule, nrulechain));
		MFST_TRACE6("SAVESTATE:", storestate.size());					
		return true;
	};

	bool Mfst::restate() {
		bool rc = false;
		MfstState state;
		if (rc = (storestate.size() > 0)) {
			state = storestate.top();
			lenta_position = state.lenta_position;
			st = state.st;
			nrule = state.nrule;
			nrulechain = state.nrule;
			nrulechain = state.nrulechain;
			storestate.pop();
			MFST_TRACE5("RESTATE");
			MFST_TRACE2
		};
		return rc;
	};

	bool Mfst::savediagnosis(RC_STEP prc_step) {
		bool rc = false;
		short k = 0;
		while (k < MFST_DIAGN_NUMBER && lenta_position <= diagnosis[k].lenta_position)
			k++;
		if (rc = (k < MFST_DIAGN_NUMBER)) {
			diagnosis[k] = MfstDiagnosis(lenta_position, prc_step, nrule, nrulechain);
			for (short j = k + 1; j < MFST_DIAGN_NUMBER; j++)
				diagnosis[j].lenta_position = -1;
		};
		return rc;
	};

	bool Mfst::start() {
		bool rc = false;
		RC_STEP rc_step = SURPRISE;
		char buf[MFST_DIAGN_MAXSIZE];
		rc_step = step();
		while (rc_step == NS_OK || rc_step == NS_NORULECHAIN || rc_step == TS_OK || rc_step == TS_NOK)
			rc_step = step();
		//NS_OK,				// найдено правило и цепочка, цепочка записана в стек
		//NS_NORULECHAIN,		// не найдена подходящая цепочка правила (ошибка в исходном коде)
		//TS_OK,				// тек. символ ленты == вершине стека, продвинулась лента, pop стека
		//TS_NOK,				// тек. символ ленты != вершине стека, восстановлено состояние,
		switch (rc_step) {
		case LENTA_END:
			MFST_TRACE4("------>LENTA_END")
				if (st.top() == '$') {
					traceFile << "--------------------------------------------------------------------------" << endl;
					sprintf_s(buf, MFST_DIAGN_MAXSIZE, "%d всего строк %d, синтаксический анализ выполнен без ошибок", 0, lenta_size);
					traceFile << setw(4) << left << 0 << ": всего строк - " << lenta_size << ", синтаксический анализ выполнен без ошибок" << endl;
					traceFile << "--------------------------------------------------------------------------" << endl;
					rc = true;
				}
				else {
					int lpos = diagnosis[0].lenta_position;
					throw Error::geterrorin(600, 0, 0);
				}
			break;
		case NS_NORULE:
			MFST_TRACE4("------>NS_NORULE")	
				traceFile << "--------------------------------------------------------------------------" << endl;
			traceFile << endl;
			traceFile << getDiagnosis(0, buf) << endl;
			throw Error::geterrorin(600, 0, 0);
			break;
		case NS_NORULECHAIN:
			MFST_TRACE4("------>NS_NORULENORULECHAIN") 
				break;
		case NS_ERROR:
			MFST_TRACE4("------>NS_ERROR") // неизвестный нетерминальный символ грамматики
				break;
		case SURPRISE:
			MFST_TRACE4("------>SURPRISE") // неожиданный код возврата (ошибка в step)
				break;
		};
		return rc;
	};

	char* Mfst::getCSt(char* buf) {
		for (int k = (signed)st.size() - 1; k >= 0; --k) {
			short p = st._Get_container()[k];	
			buf[st.size() - 1 - k] = GRB::Rule::Chain::alphabet_to_char(p);	
		};
		buf[st.size()] = 0x00;
		return buf;
	};

	char* Mfst::getCLenta(char* buf, short pos, short n) {
		short i, k = (pos + n < lenta_size) ? pos + n : lenta_size;
		for (i = pos; i < k; i++)
			buf[i - pos] = GRB::Rule::Chain::alphabet_to_char(lenta[i]);
		buf[i - pos] = 0x00;
		return buf;
	};

	char* Mfst::getDiagnosis(short n, char* buf) {
		char* rc = (char*)"";
		int errid = 0;
		int lpos = -1;
		if (n < MFST_DIAGN_NUMBER && (lpos = diagnosis[n].lenta_position) >= 0) {
			errid = grebach.getRule(diagnosis[n].nrule).iderror;
			Error::ERROR err = Error::geterrorin(errid, lex.LexTable.table[lpos].sn, lex.LexTable.table[lpos].posWord);
			sprintf_s(buf, MFST_DIAGN_MAXSIZE, "Ошибка %d: %s (строка %d, позиция %d)", err.id, err.message, lex.LexTable.table[lpos].sn, lex.LexTable.table[lpos].posWord);
			rc = buf;
		}
		return rc;
	};

	void Mfst::printrules() {
		MfstState state;
		GRB::Rule rule;
		for (unsigned short k = 0; k < storestate.size(); k++) {
			state = storestate._Get_container()[k];
			rule = grebach.getRule(state.nrule);
			MFST_TRACE7	
		};
	};

	bool Mfst::savededucation() {
		MfstState state;
		GRB::Rule rule;
		deducation.nrules = new short[deducation.size = storestate.size()];
		deducation.nrulechains = new short[deducation.size];
		for (unsigned short k = 0; k < storestate.size(); k++) {
			state = storestate._Get_container()[k];
			deducation.nrules[k] = state.nrule;
			deducation.nrulechains[k] = state.nrulechain;
		};
		return true;
	};

}
