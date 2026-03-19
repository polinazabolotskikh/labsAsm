#include <iostream>
#include <limits>
using namespace std;

// Условное выражение:
// (a*b+11)/(a-2b), если a > b
// -1, если a = b
// (2b-9)/a, если a < b

// Функция на C++ для проверки
void calc_plus(int a, int b) {
    if (a > b) {
        int denom = a - 2 * b;
        if (denom == 0) { cout << "Division by zero"; return; }
        cout << (a * b + 11) / denom;
    }
    else if (a == b) {
        cout << -1;
    }
    else { // a < b
        if (a == 0) { cout << "Division by zero"; return; }
        cout << (2 * b - 9) / a;
    }
}

// Функция на встроенном ассемблере

int calc_asm(int a, int b, int* of, int* zf) {
    int result = 0;

    __asm {
        
                mov ecx, a; ecx = a
                mov ebx, b; ebx = b

                ; Инициализируем флаги ошибок
                mov eax, of
                mov dword ptr[eax], 0
                mov eax, zf
                mov dword ptr[eax], 0

                ; Сравнение a и b
                cmp ecx, ebx
                jg l_bigger; переход если a > b
                jl l_smaller; переход если a < b

                ; a = b
                mov result, -1
                jmp end_asm

                ; a > b →(a * b + 11) / (a - 2 * b)
                l_bigger:
                ; Вычисляем числитель : a * b + 11
                    mov eax, ecx; eax = a
                    imul eax, ebx; eax = a * b
                    jo error_of; проверка переполнения
                    add eax, 11; eax = a * b + 11
                    jo error_of; проверка переполнения

                    ; Сохраняем числитель во временной переменной
                    mov edi, eax; edi = числитель

                    ; Вычисляем знаменатель : a - 2 * b
                    mov eax, ebx; eax = b
                    add eax, eax; eax = 2 * b
                    jo error_of; проверка переполнения
                    mov edx, ecx; edx = a
                    sub edx, eax; edx = a - 2 * b
                    jo error_of; проверка переполнения

                    ; Проверка деления на ноль
                    cmp edx, 0
                    je error_zf

                    ; Деление
                    mov eax, edi; eax = числитель
                    mov esi, edx; esi=знаменатель
                    cdq; расширяем до edx : eax
                    idiv esi; делим на esi
                    jo error_of; проверка переполнения
                    mov result, eax
                    jmp end_asm

                    ; a < b →(2 * b - 9) / a
                    l_smaller :
                ; Вычисляем числитель : 2 * b - 9
                    mov eax, ebx; eax = b
                    add eax, eax; eax = 2 * b
                    jo error_of; проверка переполнения
                    sub eax, 9; eax = 2 * b - 9
                    jo error_of; проверка переполнения

                    ; Проверка деления на ноль
                    cmp ecx, 0
                    je error_zf

                    ; Деление
                    cdq; расширяем до edx : eax
                    idiv ecx; делим на a
                    jo error_of; проверка переполнения
                    mov result, eax
                    jmp end_asm

                    ; Обработка ошибки деления на ноль
                    error_zf :
                    mov eax, zf
                    mov dword ptr[eax], 1
                    mov result, 0
                    jmp end_asm

                    ; Обработка ошибки переполнения
                    error_of :
                    mov eax, of
                    mov dword ptr[eax], 1
                    mov result, 0

                    end_asm :
               
                    mov eax, result
            
        
    }
}

int main() {
    int a, b;
    char count;

    do {
        cout << "Enter 'a' num: ";
        cin >> a;
        cout << "Enter 'b' num: ";
        cin >> b;

        // Очистка буфера ввода
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Переменные для флагов ошибок
        int of = 0, zf = 0;

        // Вызов asm
        int asm_result = calc_asm(a, b, &of, &zf);

        // Вывод результатов 
        if (zf == 1)
            cout << endl << "Division by zero!" << endl;
        else if (of == 1)
            cout << endl << "Out of size!" << endl;
        else
            cout << "Result __asm: " << asm_result << endl;

        cout << "C++ variant result: ";
        calc_plus(a, b);  // вызов функции на C++

        cout << "\n\nContinue? (y/n): ";
        cin >> count;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } while (count == 'y' || count == 'Y');

    return 0;
}