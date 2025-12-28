#ifndef CALCULATOR_H
#define CALCULATOR_H

#include "stack.h"
#include <string>
#include <cctype>

#include <cmath>
#include <sstream> 

using namespace std;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class Calculator {
private:
    template<typename T>
    class CalcStack : public Stack<T> {
    public:
        CalcStack(size_t capacity = 10) : Stack<T>(capacity) {}
    };

    int getPrior(char op) {
        if (op == 's' || op == 'c') {  
            return 0;  
        }
        if (op == '*' || op == '/') {
            return 1;
        }
        if (op == '+' || op == '-') {
            return 2;
        }
        return 3;
    }

    bool isOp(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/' || c == 's' || c == 'c';
    }

    bool isFunction(char c) {
        return c == 's' || c == 'c';
    }

    int to_do(int a, int b, char op) {
        switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0)
                throw runtime_error("Div on zero");
            return a / b;
        default: return 0;
        }
    }
    //тут значения синуса и косинуса домножаются на 1000, потому что иначе они у меня округлаются до нуляБ и ответ получается неправильным
    int to_do_unary(int a, char op) {
        switch (op) {
        case 's':  // sin
            return static_cast<int>((sin(a * M_PI / 180.0) * 1000));
        case 'c':  // cos
            return static_cast<int>((cos(a * M_PI / 180.0) * 1000));
        default:
            throw runtime_error("Unknown unary operator");
        }
    }
    
    int extractNumber(const string& expr, size_t& i) {
        int num = 0;
        while (i < expr.length() && isdigit(expr[i])) {
            num = num * 10 + (expr[i] - '0');
            i++;
        }
        i--;
        return num;
    }
public:
    string evaluate(const string& expression) {
        CalcStack<char> operators;
        CalcStack<int> numbers;

        for (size_t i = 0; i < expression.length(); ++i) {
            char c = expression[i];

            if (c == ' ') continue;

            // Если цифра - извлекаем число целиком
            if (isdigit(c)) {
                int num = extractNumber(expression, i);
                numbers.push(num);
            }
            
            // Если синус или косинус
            else if (isFunction(c)) {
                
                if (i + 1 < expression.length() && isdigit(expression[i + 1])) {
                    i++;
                    int arg = extractNumber(expression, i);

                    int result = to_do_unary(arg, c);
                    numbers.push(result);
                }
                else if (i + 1 < expression.length() && expression[i + 1] == '(') {
                    operators.push(c);
                    operators.push('(');
                    i++; // пропускаем '('
                }
                else {
                    operators.push(c);
                }
            }
           

            // Если открывающая скобка
            else if (c == '(') {
                operators.push(c);
            }
            // Если закрывающая скобка
            else if (c == ')') {
                while (!operators.empty() && operators.top() != '(') {
                    char op = operators.top(); operators.pop();
                    if (isFunction(op)) {
                        int a = numbers.top(); numbers.pop();
                        int result = to_do_unary(a, op);
                        numbers.push(result);
                    }
                    else {
                        int b = numbers.top(); numbers.pop();
                        int a = numbers.top(); numbers.pop();
                        int result = to_do(a, b, op);
                        numbers.push(result);
                    }
                }
                operators.pop(); // удаляем '('

                
                // Проверяем, была ли перед скобкой функция
                if (!operators.empty() && isFunction(operators.top())) {
                    char func = operators.top(); operators.pop();
                    int a = numbers.top(); numbers.pop();
                    int result = to_do_unary(a, func);
                    numbers.push(result);
                }
            }
            // Если оператор + - * /
            else if (isOp(c)) {
                while (!operators.empty() && operators.top() != '(' &&
                    getPrior(operators.top()) <= getPrior(c)) {
                    char op = operators.top(); operators.pop();

                    if (isFunction(op)) {
                        int a = numbers.top(); numbers.pop();
                        int result = to_do_unary(a, op);
                        numbers.push(result);
                    }
                    else {
                        int b = numbers.top(); numbers.pop();
                        int a = numbers.top(); numbers.pop();
                        int result = to_do(a, b, op);
                        numbers.push(result);
                    }
                }
                operators.push(c);
            }
            else {
                throw runtime_error("Invalid character in expression");
            }
        }

        // Выполняем оставшиеся операции
        while (!operators.empty()) {
            char op = operators.top(); operators.pop();
            if (isFunction(op)) {
                int a = numbers.top(); numbers.pop();
                int result = to_do_unary(a, op);
                numbers.push(result);
            }
            else {
                int b = numbers.top(); numbers.pop();
                int a = numbers.top(); numbers.pop();
                int result = to_do(a, b, op);
                numbers.push(result);
            }
        }

        if (numbers.empty()) {
            throw runtime_error("Empty expression");
        }

        return to_string(numbers.top());
    }
};

#endif
