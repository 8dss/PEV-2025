#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include "FST.h"
#include "LT.h"
#include "LA.h"
#include "In.h"
#include "Log.h"
#include <vector>
#include <cctype>
using namespace LT;

int enter = 0;	


int conv(char* s) {
	int res = 0;      
	int power = 1;    

	for (int i = strlen(s) - 1; i >= 0; --i) {
		int digit = s[i] - '0'; 

		if (digit < 0 || digit > 7) {
			printf("Ошибка: недопустимый символ '%c' в восьмеричном числе.\n", s[i]);
			return 0;
		}

		res += digit * power; 
		power *= 8;           
	}
	return res; 
}

bool LA::CheckInVector(std::vector<const char*> vector, const char* word) {
	for (int i = 0; i < vector.size(); i++) {
		if (strcmp(word, vector[i]) == 0)
			return true;
	}
	return false;
}

void LA::InTables(LA::Tables& tables, int posword, int line, char* word, LA::Inf& inf) {
	LA::Machines machines[N_GRAPHS] = {
		{ LEX_UINT		, FST::FST GRAPH_uint				}, 
		{ LEX_STRING    , FST::FST GRAPH_string				}, 
		{ LEX_BOOL		, FST::FST GRAPH_bool				}, 
		{ LEX_FUN		, FST::FST GRAPH_fun				}, 
		{ LEX_NEW	    , FST::FST GRAPH_new				}, 
		{ LEX_PROGRAM   , FST::FST GRAPH_program			}, 
		{ LEX_OUT	    , FST::FST GRAPH_out				}, 
		{ LEX_RETURN    , FST::FST GRAPH_return				}, 
		{ LEX_IF        , FST::FST GRAPH_if					}, 
		{ LEX_COMMA     , FST::FST GRAPH_COMMA				}, 
		{ LEX_BEGIN	    , FST::FST GRAPH_BEGIN				}, 
		{ LEX_END	    , FST::FST GRAPH_END				}, 
		{ LEX_LEFTHESIS , FST::FST GRAPH_LEFTHESIS			}, 
		{ LEX_RIGHTHESIS, FST::FST GRAPH_RIGHTHESIS			}, 
		{ LEX_LEFTBRACE , FST::FST GRAPH_LEFTBRCE			}, 
		{ LEX_RIGHTBRACE, FST::FST GRAPH_BRACELET			}, 
		{ LEX_INCREMENT , FST::FST GRAPH_INCREMENT			}, 
		{ LEX_DECREMENT , FST::FST GRAPH_DECREMENT			}, 
		{ LEX_INVERSION , FST::FST GRAPH_INVERSION			}, 
		{ LEX_MINUS     , FST::FST GRAPH_MINUS				}, 
		{ LEX_PLUS      , FST::FST GRAPH_PLUS				}, 
		{ LEX_SEMICOLON , FST::FST GRAPH_SEMICOLON			}, 
		{ LEX_EQUALITY  , FST::FST GRAPH_equality			}, 
		{ LEX_EQUAL     , FST::FST GRAPH_EQUAL				}, 
		{ LEX_LITERAL   , FST::FST GRAPH_true				}, 	
		{ LEX_LITERAL   , FST::FST GRAPH_false				}, 
		{ LEX_LITERAL   , FST::FST GRAPH_integerx8_literal	}, 
		{ LEX_LITERAL   , FST::FST GRAPH_integer_literal	}, 
		{ LEX_LITERAL   , FST::FST GRAPH_string_literal		}, 
		{ LEX_ID		, FST::FST GRAPH_id					}, 
		{ LEX_STAR	    , FST::FST GRAPH_MUL				}, 
		{ LEX_DIRSLASH  , FST::FST GRAPH_DIV				}, 
		{ LEX_PERCENT	, FST::FST GRAPH_MOD				}, 
	};
	const char* LiteralPrefix = "L";
	char lexema = (char)"";
	int indexIT = -1;
	bool executeFlag = 0;					
	bool IdFlag = 0;						

	union Value {							
		unsigned int vint;					
		struct {							
			int len;						
			char* str;						
		} vstr;								
		bool vbool;							
	} value{};								
	value.vint = 0;
	value.vstr.str = (char*)" ";
	value.vbool = false;

	const char* keywords[] = { "uint", "string", "bool", "fun", "new", "Program", "out", "return", "if", "true", "false" };
	bool isKeywordToken = false;
	for (const char* keyword : keywords) {
		if (strcmp(word, keyword) == 0) {
			isKeywordToken = true;
			break;
		}
	}

	bool startsWithDigit = std::isdigit(static_cast<unsigned char>(word[0])) != 0;
	bool hasAlphaOrUnderscore = false;
	for (int i = 0; word[i] != '\0'; i++) {
		if (std::isalpha(static_cast<unsigned char>(word[i])) || word[i] == '_') {
			hasAlphaOrUnderscore = true;
			break;
		}
	}
	if (startsWithDigit && hasAlphaOrUnderscore) {
		throw Error::geterrorin(121, line, posword);
	}
	if (inf.expectId && isKeywordToken && strcmp(word, "fun") != 0) {
		throw Error::geterrorin(120, line, posword);
	}

	for (int i = 0; i < N_GRAPHS; i++) {
		if (FST::execute(machines[i].machine, word)) {
			if (machines[i].lexema == 'i' || machines[i].lexema == 'l') { 
				if (i == 24) {  
					inf.iddatatype = IT::IDDATATYPE::BOOL;
					inf.idtype = IT::IDTYPE::L;
					value.vbool = true;
				}
				else if (i == 25) {  
					inf.iddatatype = IT::IDDATATYPE::BOOL;
					inf.idtype = IT::IDTYPE::L;
					value.vbool = false;
				}
				else if (i == 26) {  
					inf.iddatatype = IT::IDDATATYPE::INT;
					inf.idtype = IT::IDTYPE::L;
					int length = strlen(word);
					char* newStart;
					if (length <= 2) {
						word[0] = '\0';
					}
					else {
						newStart = word + 2;
						strcpy(word, newStart);
					}
					value.vint = conv(word);	
				}
				else if (i == 27) {  
					inf.iddatatype = IT::IDDATATYPE::INT;
					inf.idtype = IT::IDTYPE::L;
					value.vint = atoi(word);	
				}
				else if (i == 28) {  
					inf.iddatatype = IT::IDDATATYPE::STR;
					inf.idtype = IT::IDTYPE::L;
					value.vstr = { (int)strlen(word), word };	
					tables.idTable.table[i].id = (char*)8;
					if (value.vstr.len > 255)
						throw Error::geterrorin(126, line, posword);
				}
				IdFlag = true;
			}
			executeFlag = true;
			lexema = machines[i].lexema;
			break;
		}
	}
	if (executeFlag) {
		bool expectIdAfterToken = inf.expectId;

		if (IdFlag) {
			if (CheckInVector(inf.functions, (const char*)word) || lexema == 'l');
			else if (inf.flagInFunc) {
				strcat(word, "_");
				strcat(word, inf.prefix);
			}
			indexIT = IT::IsId(tables.idTable, word);
			if (indexIT != TI_NULLIDX && inf.iddatatype != IT::IDDATATYPE::NODEF && inf.idtype != IT::IDTYPE::L && inf.idtype != IT::IDTYPE::P)
				throw Error::geterrorin(123, line, posword);
			else if (indexIT == TI_NULLIDX) {
				if (inf.iddatatype == IT::IDDATATYPE::NODEF)
					throw Error::geterrorin(122, line, posword);
				indexIT = tables.idTable.size;
				IT::Entry IdTableEntry = { tables.LexTable.size, word, inf.iddatatype, inf.idtype , 0 };
				memcpy(&IdTableEntry.value, &value, sizeof(Value));
				IT::Add(tables.idTable, IdTableEntry);
				inf.iddatatype = IT::IDDATATYPE::NODEF;
				inf.idtype = IT::IDTYPE::V;
			}
			else {
				inf.iddatatype = IT::IDDATATYPE::NODEF;
				inf.idtype = IT::IDTYPE::V;
			}
			expectIdAfterToken = false; 
		}
		else if (lexema == LEX_UINT || lexema == LEX_STRING || lexema == LEX_BOOL) {
			expectIdAfterToken = true; 
		}
		else if (lexema == LEX_FUN) {
			expectIdAfterToken = true; 
		}

		inf.expectId = expectIdAfterToken;
		char opValue = word[0];
		if (lexema == 'x' && strlen(word) == 2) {
			if (word[0] == '+' && word[1] == '+') {
				opValue = 'I'; 
			}
			else if (word[0] == '-' && word[1] == '-') {
				opValue = 'D'; 
			}
		}
		LT::Add(tables.LexTable, { lexema, line, tables.LexTable.size, indexIT, opValue, posword });
	}
	else
		throw Error::geterrorin(113, line, posword);
}

void LA::GetInf(LA::Inf& inf, char* word) {
	if (strcmp(word, "uint") == 0)
		inf.iddatatype = IT::IDDATATYPE::INT;
	else if (strcmp(word, "string") == 0)
		inf.iddatatype = IT::IDDATATYPE::STR;
	else if (strcmp(word, "bool") == 0)
		inf.iddatatype = IT::IDDATATYPE::BOOL;
	else if (strcmp(word, "fun") == 0) {
		inf.idtype = IT::IDTYPE::F;
		inf.flagFunc = true;
	}
	else if (strcmp(word, "(") == 0 && inf.flagFunc) {
		inf.flagParam = true;	
		inf.flagInFunc = true;
	}
	else if (strcmp(word, ")") == 0 && inf.flagFunc) {
		inf.flagParam = false;
		inf.flagFunc = false;
	}
	else if (inf.idtype == IT::IDTYPE::F || strcmp(word, "Program") == 0) {
		for (int i = 0; i <= strlen(word); i++)
			inf.prefix[i] = word[i];
		if (strcmp(word, "Program") != 0)
			inf.functions.push_back((const char*)word);	
		if (strcmp(word, "Program") == 0) {
			enter++;
			if (enter > 1)
				throw Error::geterrorin(129, 0, 0);
		}
	}
	else if (inf.flagParam)
		inf.idtype = IT::IDTYPE::P;
	else if (strcmp(word, "{") == 0)
		inf.flagInFunc = true;
	else if (strcmp(word, "}") == 0) {
		inf.prefix = NULL;
		inf.prefix = new char(256);
		inf.flagInFunc = false;
	}
}

LA::Tables LA::Lex_analyz(In::IN in) {
	LA::Tables tables;
	tables.LexTable = LT::Create();
	tables.idTable = IT::Create();
	LA::Inf inf;	
	inf.functions.push_back("strcat2");	
	inf.functions.push_back("strcmp1");
	inf.functions.push_back("power");
	inf.functions.push_back("random");
	IT::Entry IdTableEntry = { tables.LexTable.size, (char*)"strcat2", IT::IDDATATYPE::STR, IT::IDTYPE::F , 0 };
	IdTableEntry.kek = true;  
	IT::Add(tables.idTable, IdTableEntry);
	IdTableEntry = { tables.LexTable.size, (char*)"strcmp1", IT::IDDATATYPE::BOOL, IT::IDTYPE::F , 0, 0 };
	IT::Add(tables.idTable, IdTableEntry);
	IdTableEntry = { tables.LexTable.size, (char*)"power", IT::IDDATATYPE::INT, IT::IDTYPE::F , 0, 0 };
	IT::Add(tables.idTable, IdTableEntry);
	IdTableEntry = { tables.LexTable.size, (char*)"random", IT::IDDATATYPE::INT, IT::IDTYPE::F , 0, 0 };
	IT::Add(tables.idTable, IdTableEntry);

	int i = 0; 
	int wordIndex = 0;
	int posWord = 0; 
	int line = 1; 
	char* word = new char[256];
	if (in.text == (unsigned char*)' ')
		i++;
	while (i < in.size) {
		if (in.text[i] == '\"') {	
			while (true) {
				word[wordIndex++] = in.text[i++];
				posWord++;
				if (in.text[i] == '\n') {
					line++;
					posWord = 0;
				}
				if (in.text[i] == '\"' || in.text[i] == '\0')
					break;
			}

			word[wordIndex++] = in.text[i++];
			word[wordIndex] = '\0';
			GetInf(inf, word); 
			InTables(tables, posWord, line, word, inf);
			word = NULL;
			word = new char[256];
			wordIndex = 0;
		}
		else if (in.code[in.text[i]] == in.T) {
			while (in.code[in.text[i]] == in.T) {	
				word[wordIndex++] = in.text[i++];
				posWord++;
			}
			if (in.code[in.text[i]] == in.S || in.code[in.text[i]] == in.P || in.code[in.text[i]] == in.Q) {
				word[wordIndex] = '\0';
				wordIndex = 0;
				GetInf(inf, word);
				InTables(tables, posWord, line, word, inf);
				word = NULL;
				word = new char[256];
			}
		}
		else if (in.code[in.text[i]] == in.S) {
			int startPos = posWord;
			word[wordIndex++] = in.text[i++];
			posWord++;
			if (i < in.size && ((word[0] == '+' && in.text[i] == '+') || (word[0] == '-' && in.text[i] == '-'))) {
				word[wordIndex++] = in.text[i++];
				posWord++;
			}
			word[wordIndex] = '\0';
			GetInf(inf, word);
			InTables(tables, startPos, line, word, inf);
			wordIndex = 0;
			word = NULL;
			word = new char[256];
		}
		else if (in.code[in.text[i]] == in.P) {	
			if (in.text[i] == IN_CODE_ENDL) {
				line++;
				posWord = 0;
			}
			wordIndex = 0;
			i++;
		}
		else {
			i++;
			posWord++;
		}
	}
	return tables;
}