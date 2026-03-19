#include<iostream>

using namespace std;

// def:= (b+cb-4/a)/(ab-1)

void cppfunc(int a, int b, int c) {
	int delt = a * b - 1;
	if (a == 0 || delt == 0)
		cout << "Zero Definition" << endl;
	else
		cout << (b + c*b - 4/a)/delt;
}

int main()
{	

	int a, b, c, of = 0, zf = 0, result;
	char flagg;
	do {
		of = 0;
		result = 0;
		zf = 0;
		cout << "Enter 'a' num: ";
		cin >> a;
		cout << "Enter 'b' num: ";
		cin >> b;
		cout << "Enter 'c' num: ";
		cin >> c;

		// Очистка буфера( дубль 1)
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		__asm {
			mov eax, a;		eax = a
			mov ebx, b;		ebx = b

			//"delt" знаменатель: a * b - 1
			imul ebx, eax;	ebx = ab
			jo error_of;	of error
			sub ebx, 1;
			jo error_of;
			push ebx;

			//Числитель:( b + cb - 4/a)
			mov ecx, c;		ecx = с
			mov ebx, b;		ebx = b
			//b + cb 
			imul ecx, ebx;	ecx = сb
			jo error_of;
			add ebx, ecx;	ebx = b + сb
			jo error_of;
			//4/a
			mov eax, 4;		eax = 4
			mov ecx, a;		ecx = 4
			test ecx, ecx;	просто проверка, тождественно : a == 0
			jz error_zf; 
			cdq;			eax ==> edx:eax
			idiv ecx;		eax = 4 / a
			//b + cb - 4/a
			sub ebx, eax;	
			jo error_of;	ebx = b + сb - 4 / a
			//PUSH-POP
			push ebx;

			pop eax;		числитель:(b + cb - 4 / a)
			pop ebx;		знаменатель:(ab - 1)

			test ebx, ebx;
			jz error_zf;

			cdq;			eax ==> edx:eax
			idiv ebx;		eax = (b + cb - 4 / a) / (ab - 1)

			mov result, eax
			jmp end_asm; переход к завершению

			error_zf:
				mov zf, 1;				Zero def
				jmp restore_stack;
			error_of :
				mov of, 1; 				oflow
				jmp restore_stack;
			restore_stack:
				mov esp, esi;		stack is back
			end_asm :
		}

		if (zf == 1)
			cout << endl << "Zero Definition" << endl;
		if (of == 1)
			cout << endl << "Out of size" << endl;
		if (of == 0 && zf == 0)
			cout << "Result __asm: " << result << endl;

		cout << "Result C++: " << endl;
		cppfunc(a, b, c);

		cout << "\n Continue? (y/n): ";
		cin >> flagg;

		// Очистка буфера(2)
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		// Если нужен повтор
	} while (flagg == 'Y' || flagg == 'y' || flagg == 'yes' || flagg == 'Yes');
}