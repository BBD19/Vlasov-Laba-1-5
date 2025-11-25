#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// Базовый класс для всех ошибок программы
class ProgramError : public exception {
protected:
    string message;
public:
    ProgramError(const string& msg = "Program error") : message(msg) {}
    // Переопределение метода what() из базового класса exception
    virtual const char* what() const noexcept override {
        return message.c_str(); // Возвращаем C-строку из string
    }
    virtual ~ProgramError() {}
};

// Ошибка доступа к памяти
class MemoryAccessError : public ProgramError {
public:
    MemoryAccessError(const string& msg = "Memory access error") : ProgramError(msg) {}
};

// Базовый класс для математических ошибок
class MathError : public ProgramError {
public:
    MathError(const string& msg = "Math error") : ProgramError(msg) {}
};

// Деление на ноль
class DivisionByZero : public MathError {
public:
    DivisionByZero(const string& msg = "Division by zero") : MathError(msg) {} //Вызов конструктора родительского класса
};

// Переполнение
class OverflowError : public MathError {
public:
    OverflowError(const string& msg = "Overflow error") : MathError(msg) {} //Вызов конструктора родительского класса
};

template<typename T> // Объявление шаблона с параметром типа T
class PointerArray {
private:
    T** data;     // Указатель на массив указателей на объекты типа T
    size_t size;  // Размер массива
public:
    // Создаем массив указателей заданного размера
    PointerArray(size_t s) : size(s) {
        data = new T * [size];  // Выделяем память под массив указателей
        // Инициализируем все указатели nullptr, чтобы избежать мусор
        for (size_t i = 0; i < size; ++i) {
            data[i] = nullptr;
        }
    }
    ~PointerArray() {
        for (size_t i = 0; i < size; ++i) {
            delete data[i]; // Удаляем объект (если указатель не nullptr)
        }
        delete[] data;
    }
    // Перегрузка оператора [] для доступа к элементам
    T& operator[](size_t index) {
        // Проверяем выход за границы массива
        if (index >= size) {
            // Выбрасываем исключение с информацией об индексе
            throw out_of_range("Index " + to_string(index) +
                " out of bounds. Size of the array: " + to_string(size));
        }
        return *(data[index]); // Возвращаем ссылку на объект
    }
    // Метод для установки указателя в определенную позицию
    void setElement(size_t index, T* element) {
        if (index >= size) {
            throw MemoryAccessError("Index " + to_string(index) +
                " out of bounds while setting element");
        }
        delete data[index]; // Удаляем старый объект, если он существует
        data[index] = element; // Устанавливаем новый указатель
    }
    // Метод для получения размера массива
    size_t getSize() const {
        return size;
    }
};

class Calculator {
public:
    static double divide(double a, double b) {
        if (b == 0.0) {
            throw DivisionByZero("You can't divide " + to_string(a) + " by 0");
        }
        return a / b;
    }
    static int multiply(int a, int b) {
        if (a > 0 && b > 0 && a > INT_MAX / b) {
            throw OverflowError("Multiplication overflow: " +
                to_string(a) + " * " + to_string(b));
        }
        return a * b;
    }
    static double squareRoot(double x) {
        if (x < 0) {
            throw runtime_error("Can't take square root of negative number: " +
                to_string(x));
        }
        return sqrt(x);
    }
};

void demonstrateProgram() {
    cout << "\tДЕМОНСТРАЦИЯ РАБОТЫ ПРОГРАММЫ\n\n1)Массив:" << endl;
    // Создаем и устанавливаем элементы
    PointerArray<int> intArray(3);
    intArray.setElement(0, new int(10));
    intArray.setElement(1, new int(-20));
    intArray.setElement(2, new int(2147483647));
    cout << "[0]: " << intArray[0] << endl;
    cout << "[1]: " << intArray[1] << endl;
    cout << "[2]: " << intArray[2] << endl;

    cout << "\n2)Демонстрация обработки исключений:" << endl;
    try {
        cout << " =Доступ к 4 элементу:" << endl;
        cout << intArray[4] << endl; // Выход за границы
    }
    catch (const out_of_range& e) {
        cout << "Error! " << e.what() << endl;
    }
    // Демонстрация математических исключений
    cout << "\n3)Демонстрация математических исключений:" << endl;
    try {
        cout << " =Деление:" << endl;
        double result = Calculator::divide(10.0, 0.0);
        cout << "Результат: " << result << endl;
    }
    catch (const DivisionByZero& e) {
        cout << "Error! " << e.what() << endl;
    }
    try {
        cout << " =Умножение:" << endl;
        int result = Calculator::multiply(intArray[2], 2);
        cout << "Результат: " << result << endl;
    }
    catch (const OverflowError& e) {
        cout << "Error! " << e.what() << endl;
    }
    try {
        cout << " =Квадратный корень:" << endl;
        double result = Calculator::squareRoot(intArray[1]);
        cout << "Результат: " << result << endl;
    }
    catch (const runtime_error& e) {
        cout << "Error! " << e.what() << endl;
    }
}

int main() {
    setlocale(LC_ALL, "RU");
    try {
        demonstrateProgram();
        return 0;
    }
    catch (const runtime_error& e) {
        cout << "Непредвиденная ошибка во время выполнения: " << e.what() << endl;
        return 1;
    }
}