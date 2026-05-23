#include <iostream>
#include "LT.h"
#include <fstream>
#include <string>
#include <iomanip>
#include "Error.h"
using namespace LT;
using namespace std;

LexTable LT::Create() {
	LexTable LexTable = {};
	LexTable.size = 0;
	LexTable.maxsize = LT_MAXSIZE;
	LexTable.table = new Entry[LexTable.maxsize];
	if (LexTable.size > LT_MAXSIZE)
		throw ERROR_THROW(116);
	return LexTable;
}

void LT::Add(LexTable& lextable, Entry entry) {
	lextable.table[lextable.size] = entry;
	lextable.size++;
}

void LT::Delete(LexTable& lextable) {
	LexTable temp = {};
	lextable = temp;
}

Entry LT::GetEntry(LexTable& lextable, int n) {
	if (n > lextable.size)
		throw ERROR_THROW(118);
	return lextable.table[n];
}

void LT::PrintTable(LexTable& lextable) {
	fstream fout("in.txt.lextable", fstream::out);
	if (!fout.is_open()) {
		throw ERROR_THROW(115);
	}
	Entry e;
	fout  << "--------- ÒÀÁËÈÖÀ ËÅÊÑÅÌ ---------" << endl << endl;

	int num_string = 0;		
	for (int i = 0; i < lextable.size;)
	{
		if (num_string == lextable.table[i].sn)	
			fout << lextable.table[i++].lexema;	
		else
		{
			num_string++;
			if (lextable.table[i].sn != num_string)
			{
				continue;
			}
			fout << '\n' << num_string << ".\t";

			if (num_string == lextable.table[i].sn)
				fout << lextable.table[i++].lexema;
		}
	}

	fout.close();
}

void LT::PrintTablePolish(LexTable& lextable) {
	fstream fout("in.txt.polish", fstream::out);
	if (!fout.is_open()) {
		throw ERROR_THROW(115);
	}
	Entry e;
	
	fout << "--------- ÒÀÁËÈÖÀ ËÅÊÑÅÌ(ÏÎËÜÑÊÀß ÍÎÒÀÖÈß) ---------" << endl << endl;

	int num_string = 0;		
	for (int i = 0; i < lextable.size;)
	{
		if (num_string == lextable.table[i].sn)	
			fout << lextable.table[i++].lexema;	
		else
		{
			num_string++;
			if (lextable.table[i].sn != num_string)
			{
				continue;
			}
			fout << '\n' << num_string << ".\t";

			if (num_string == lextable.table[i].sn)
				fout << lextable.table[i++].lexema;
		}
	}
	fout.close();
}