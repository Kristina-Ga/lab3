#include "stack.h"
#include "calculator.h"
#include <iostream>
#include <string>
#include <locale.h>
#include <cstdlib>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "\nКалькулятор (calculator)" << endl;
    cout << "\nДопустимые операции: +  -  *  /  s  c";
    cout << "\nПример для синуса и косинуса: s5  c2 и т.д.";
    cout << "\n\nВведите выражение: (enter expression)";
    cout << "\n\n(Вводите выражение, состоящее из однозначных чисел. Значения синуса и косинуса домножаются на 1000)\n";

    string expression;
    getline(cin, expression);
    
    Calculator calculator;
    try {
        string result = calculator.evaluate(expression);
        cout << "Результат: " << result << endl;
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
    
    cout << "\n(press Enter)";
    cin.get();
    
    return 0;
}