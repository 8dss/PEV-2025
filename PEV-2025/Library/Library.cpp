#include "pch.h"
#include "framework.h"
#include <iostream>
#include <Windows.h>
#include <string>
#include <ctime>


using namespace std;



extern "C" {

	char* strcat2(char* dest, char* src) {
		if (dest == nullptr || src == nullptr) {
			return dest;
		}
		int dest_len = strlen(dest);
		int i = 0;
		while (src[i] != '\0') {
			dest[dest_len + i] = src[i];
			i++;
		}
		dest[dest_len + i] = '\0';
		return dest;
	}

	void writeNum(int a) {
		cout << a << endl;
	}

	void writeStr(char* ptr) {
		SetConsoleCP(1251);
		SetConsoleOutputCP(1251);
		if (ptr == nullptr) {
			cout << endl;
			return;
		}
		for (int i = 0; ptr[i] != '\0'; i++) {
			cout << ptr[i];
		}
		cout << endl;
	}

	void writeBool(int a) {
		if (a == 1)
			cout << "true" << endl;
		else
			cout << "false" << endl;
	}

	int strcmp1(char* str2, char* str1) {
		SetConsoleCP(1251);
		SetConsoleOutputCP(1251);
		int i = 0;
		while (str1[i] != '\0' && str2[i] != '\0') {
			if (str1[i] < str2[i]) {
				cout << "Строка " << str1 << " лексикографически меньше строки " << str2 << endl;
				return 0;
			}
			else if (str1[i] > str2[i]) {
				cout << "Строка " << str1 << " лексикографически больше строки " << str2 << endl;
				return 0;
			}
			i++;
		}

		if (str1[i] == '\0' && str2[i] != '\0') {
			cout << "Строка " << str1 << " лексикографически меньше строки " << str2 << endl;
			return 0;
		}
		else if (str1[i] != '\0' && str2[i] == '\0') {
			cout << "Строка " << str1 << " лексикографически больше строки " << str2 << endl;
			return 0;
		}

		cout << "Строки равны" << endl;
		return 1;
	}

	void writePause() {
		cout << "\n";
		system("pause");
	}

	int power(int num, int num2)
	{
		return pow(num2, num);
	}

	int random(int end, int start)
	{
		srand(time(NULL));
		return rand() % end + start;
	}

}