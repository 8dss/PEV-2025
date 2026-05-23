#pragma once
#define LEXEMA_FIXSIZE	1
#define LT_MAXSIZE		4096
#define LT_TI_NULLIDX	0xffffffff
#define LEX_UINT		't'			// uint
#define LEX_STRING		't'			// string
#define LEX_BOOL		't'			// bool
#define LEX_ID			'i'			// идентификатор
#define LEX_LITERAL		'l'			// литерал
#define LEX_FUN			'f'			// fun
#define LEX_NEW			'n'			// new
#define LEX_OUT	        'o'			// out 
#define LEX_RETURN		'r'			// return
#define LEX_IF			'c'			// if
#define LEX_SEMICOLON	';'			// ;
#define LEX_COMMA		','			// ,
#define LEX_LEFTBRACE	'{'			// {
#define LEX_RIGHTBRACE	'}'			// }
#define LEX_BEGIN		'['			// [
#define LEX_END		    ']'			// ]
#define LEX_LEFTHESIS	'('			// (
#define LEX_RIGHTHESIS	')'			// )
#define LEX_PLUS		'x'			// +
#define LEX_MINUS		'x'			// -
#define LEX_STAR		'x'			// *
#define LEX_DIRSLASH	'x'			// /
#define LEX_PERCENT     'x'			// %
#define LEX_EQUALITY    'x'			// =
#define LEX_EQUAL       '='			// :
#define LEX_INCREMENT   'x'			// ++
#define LEX_DECREMENT   'x'			// --
#define LEX_INVERSION   'x'			// !
#define LEX_PROGRAM		'p'			// Program

namespace LT {
	struct Entry {
		char lexema;				
		int sn;						
		int idxLT;					
		int indID;					
		char operatorValue;			
		int posWord;				
		char buf[LT_MAXSIZE * 2];	
	};
	struct LexTable {
		int maxsize;				
		int size;					
		Entry* table; 				
	};
	LexTable Create();
	void Add(
		LexTable& lextable,			
		Entry entry					
	);
	Entry GetEntry(					
		LexTable& lextable,			
		int n						
	);
	void Delete(LexTable& lextable);		
	void PrintTable(LexTable& lextable);	
	void PrintTablePolish(LexTable& lextable);	
};