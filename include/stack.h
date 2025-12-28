#ifndef STACK_H
#define STACK_H

#include <stdexcept>
#include <iostream>
#include <algorithm>

using namespace std;

template<typename T>
class Stack {
private:
    size_t size;      
    size_t capacity;
    T* begin;
    T* end;           
    T* top_ptr;

    //увеличение вместимости
    void resize(size_t new_capacity) {
        T* new_begin = new T[new_capacity];
        for (size_t i = 0; i < size; ++i) {
            new_begin[i] = begin[i];
        }
        delete[] begin;
        begin = new_begin;
        capacity = new_capacity;
        top_ptr = begin + size;
        end = begin + capacity;
    }

public:
    //конструктор с параметром по умолчанию
    Stack(size_t i_capacity = 10) : size(0), capacity(i_capacity) {
        begin = new T[capacity];
        top_ptr = begin;
        end = begin + capacity;
    }

    //оператор копирования
    Stack(const Stack& s) : size(s.size), capacity(s.capacity) {  
        begin = new T[capacity];  
        top_ptr = begin;
        end = begin + capacity;
        for (size_t i = 0; i < size; ++i) {
            begin[i] = s.begin[i];  
        }
        top_ptr = begin + size;
    }

    //оператор присваивания
    Stack& operator=(const Stack& s) {
        if (this != &s) {
            delete[] begin;
            size = s.size;
            capacity = s.capacity;
            begin = new T[capacity];
            top_ptr = begin;
            end = begin + capacity;
            for (size_t i = 0; i < size; ++i) {
                begin[i] = s.begin[i];  
            }
            top_ptr = begin + size;
        }
        return *this;
    }

    ~Stack() {
        delete[] begin;
        begin = nullptr; 
        end = nullptr;
    }


    void push(const T& elem) {
        if (top_ptr == end) {
            resize(capacity * 2);
        }
        *top_ptr = elem;
        top_ptr++;
        size++;
    }

    bool empty() const {
        return top_ptr == begin;
    }

    void pop() {
        if (empty()) {
            throw underflow_error("Stack is empty");
        }
        top_ptr--;
        size--;
    }

    T& top() {
        if (empty()) {
            throw underflow_error("Stack is empty");
        }
        return *(top_ptr - 1);
    }

    const T& top() const {
        if (empty()) {
            throw underflow_error("Stack is empty");
        }
        return *(top_ptr - 1);
    }

    size_t getSize() const {  
        return size;
    }

    size_t getCapacity() const {
        return capacity;
    }

    //оператор равенства
    bool operator==(const Stack& s) const {
        if (size != s.size) { //проверка размера
            return false;
        }
        for (size_t i = 0; i < size; ++i) {
            if (begin[i] != s.begin[i]) {//проверка элементов
                return false;
            }
        }
        return true;
    }
    //оператор неравестнва
    bool operator!=(const Stack& s) const {
        return !(*this == s);
    }
    
    void print() const {
        cout << "Stack (size= " << size << ", capacity= " << capacity << "): ";
        for (const T* ptr = begin; ptr != top_ptr; ++ptr) {
            cout << *ptr << " ";
        }
        cout << endl;
    }
};

#endif
