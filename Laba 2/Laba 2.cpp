//Zadanie 1
#include <iostream>
#include <string>
using namespace std;

// Базовый класс
class Publication {
protected:
    string name;
    float price;
public:
    // Виртуальный метод для ввода данных
    virtual void getData() {
        cout << "- Enter the name of book: ";
        getline(cin, name);
        cout << "- Enter the price of book: ";
        cin >> price;
        cin.ignore(); // Очищаем буфер
    }

    // Виртуальный метод для вывода данных
    virtual void putData() const {
        cout << "Name: " << name << endl;
        cout << "Price: " << price << " rub." << endl;
    }

    // Виртуальный деструктор
    virtual ~Publication() = default;
};

class Book : public Publication {
private:
    int pages;
public:
    void getData() override {
        Publication::getData();  // Вызываем базовый метод для названия и цены

        cout << "- Enter the numbers of pages: ";
        cin >> pages;
        cin.ignore();  // Очищаем буфер
    }

    void putData() const override {
        cout << "\t\t||| BOOK |||" << endl;
        Publication::putData();  // Вызываем базовый метод
        cout << "Pages: " << pages << endl;
        cout << endl;
    }
};

class Type : public Publication {
private:
    float recordingTime;
public:
    void getData() override {
        Publication::getData();  // Вызываем базовый метод для названия и цены

        cout << "- Enter the book recording time in minutes: ";
        cin >> recordingTime;
        cin.ignore();  // Очищаем буфер
    }
    void putData() const override {
        cout << "\t\t||| TYPE |||" << endl;
        Publication::putData();  // Вызываем базовый метод
        cout << "Book recording time: " << recordingTime << " min." << endl;
        cout << endl;
    }
};

int main()
{
    Book book1, book2;
    Type type1, type2;

    cout << "\t1) Enter the data for the first book:" << endl;
    book1.getData();
    cout << "\t2) Enter the data for the second book:" << endl;
    book2.getData();
    cout << "\t3) Enter the data for the first type:" << endl;
    type1.getData();
    cout << "\t4) Enter the data for the second type: " << endl;
    type2.getData();

    cout << "\n\t||| INFO OF PUBLICATIONS |||" << endl;
    cout << endl;
    // Выводим все данные
    book1.putData();  // Вывод данных книги 1
    book2.putData();  // Вывод данных книги 2
    type1.putData();  // Вывод данных аудиозаписи 1
    type2.putData();  // Вывод данных аудиозаписи 2
    return 0;
}
//Zadanie 2
/* 
#include <iostream>
#include <string>
using namespace std;

// Базовый класс
class Publication {
protected:
    string name;
    float price;
public:
    // Виртуальный метод для ввода данных
    virtual void getData() {
        cout << "- Enter the name of book: ";
        getline(cin, name);
        cout << "- Enter the price of book: ";
        cin >> price;
        cin.ignore(); // Очищаем буфер
    }

    // Виртуальный метод для вывода данных
    virtual void putData() const {
        cout << "Name: " << name << endl;
        cout << "Price: " << price << " rub." << endl;
    }

    virtual ~Publication() = default; // Виртуальный деструктор
};

class Sales {
protected:
    float sales[3];
public:
    // Виртуальный метод для ввода данных о продажах
    virtual void getSalesData() {
        cout << "- Enter the sales for the last 3 months:" << endl;
        for (int i = 0; i < 3; i++) {
            cout << "Month " << i + 1 << ": ";
            cin >> sales[i];
        }
        cin.ignore();  // Очищаем буфер после ввода чисел
    }

    // Виртуальный Метод для вывода данных о продажах
    virtual void putSalesData() const {
        cout << "The sales for the last 3 months: ";
        for (int i = 0; i < 3; i++) {
            cout << sales[i] << " copies";
            if (i < 2) cout << ", ";
        }
        cout << endl;
    }

    virtual ~Sales() = default; // Виртуальный деструктор
};

class Book : public Publication, public Sales {
private:
    int pages;
public:
    void getData() override {
        Publication::getData();  // Вызываем базовый метод для названия и цены

        cout << "- Enter the numbers of pages: ";
        cin >> pages;
        cin.ignore();  // Очищаем буфер

        Sales::getSalesData(); // Данные продаж
    }

    void putSalesData() const override {
        float total = sales[0] + sales[1] + sales[2];
        cout << "Total: " << total * price << " rub." << endl;
    }

    void putData() const override {
        cout << "\t\t||| BOOK |||" << endl;
        Publication::putData();  // Вызываем базовый метод
        cout << "Pages: " << pages << endl;
        Sales::putSalesData();
        putSalesData();
    }
};

class Type : public Publication, public Sales {
private:
    float recordingTime;
public:
    void getData() override {
        Publication::getData();  // Вызываем базовый метод для названия и цены

        cout << "- Enter the book recording time in minutes: ";
        cin >> recordingTime;
        cin.ignore();  // Очищаем буфер

        Sales::getSalesData(); // Данные продаж
    }

    void putSalesData() const override {
        float total = sales[0] + sales[1] + sales[2];
        cout << "Total: " << total * price << " rub." << endl;
    }

    void putData() const override {
        cout << "\t\t||| TYPE |||" << endl;
        Publication::putData();  // Вызываем базовый метод
        cout << "Book recording time: " << recordingTime << " min." << endl;
        Sales::putSalesData();
        putSalesData();
    }
};

int main()
{
    Book book1, book2;
    Type type1, type2;

    cout << "\t1) Enter the data for the first book:" << endl;
    book1.getData();
    cout << "\t2) Enter the data for the second book:" << endl;
    book2.getData();
    cout << "\t3) Enter the data for the first type:" << endl;
    type1.getData();
    cout << "\t4) Enter the data for the second type: " << endl;
    type2.getData();

    cout << "\n\t||| INFO OF PUBLICATIONS |||" << endl;
    cout << endl;
    // Выводим все данные
    book1.putData();  // Вывод данных книги 1
    book2.putData();  // Вывод данных книги 2
    type1.putData();  // Вывод данных аудиозаписи 1
    type2.putData();  // Вывод данных аудиозаписи 2
    return 0;
}
*/