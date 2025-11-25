//Zadanie 1
#include <iostream>
#include <vector>
#include <string>
#include <memory>
using namespace std;

// Шаблонная функция создания объектов ( Позволяет функции принимать любое количество аргументов любого типа )
template<typename T, typename... Args>
shared_ptr<T> make(Args&&... args) { // Создаем shared_ptr, вызывая конструктор с переданными аргументами
    return shared_ptr<T>(new T(forward<Args>(args)...));
}

// Базовый класс для всех деталей
class Detail {
protected:
    string name;
    double weight;
    string material;

    Detail(const string& n, double w, const string& m) : name(n), weight(w), material(m) {} // Защищенный конструктор

public:
    virtual ~Detail() = default; // Виртуальный деструктор для правильного удаления наследников

    // Виртуальные методы для отображения информации (с составом и без)
    virtual void show() const {
        cout << "Деталь: " << name << " (" << weight << " кг, " << material << ")" << endl;
    }

    virtual void showShort() const {
        cout << "Деталь: " << name << " (" << weight << " кг, " << material << ")" << endl;
    }

    // Виртуальные методы получения информации о характеристиках объекта
    virtual double getWeight() const { return weight; }
    virtual string getMaterial() const { return material; }

    // Объявление дружественной шаблонной функции для доступа к protected конструктору
    template<typename T, typename... Args>
    friend shared_ptr<T> make(Args&&... args);
};

// Класс сборки
class Assembly : public Detail {
private:
    vector<shared_ptr<Detail>> parts; // Вектор для хранения элементов сборки

protected:
    Assembly(const string& n, double w, const string& m) : Detail(n, w, m) {} // Защищенный конструктор

public:
    ~Assembly() override = default;

    // Метод для добавления детали или сборки в текущую сборку
    void add(shared_ptr<Detail> part) {
        parts.push_back(part);
    }

    // Переопределение метода show() для отображения сборки с ее составом
    void show() const override {
        cout << "Сборка: " << name << " (" << getWeight() << " кг, " << material << ")" << endl;
        cout << "|Состав|:" << endl;
        for (const auto& part : parts) {
            cout << "- ";
            part->showShort();  // Использую короткий вывод для элементов, имеющих свой состав
        }
    }

    void showShort() const override {
        cout << "Сборка: " << name << " (" << getWeight() << " кг, " << material << ")" << endl;
    }

    double getWeight() const override { // Переопределение метода получения веса
        double total = weight;
        for (const auto& part : parts) {
            total += part->getWeight();
        }
        return total;
    }

    // Объявление дружественной шаблонной функции для доступа к protected конструктору
    template<typename T, typename... Args>
    friend shared_ptr<T> make(Args&&... args);
};

int main() {
    setlocale(LC_ALL, "RU");
    // Создаю хранилище
    vector<shared_ptr<Detail>> storage;

    // Создаю детали
    auto bolt = make<Detail>("Болт", 0.1, "Сталь");
    auto nut = make<Detail>("Гайка", 0.05, "Сталь");
    auto frame = make<Detail>("Рама", 100.0, "Алюминий");
    auto wheel1 = make<Detail>("Колесо переднее 1", 5.5, "Резина");
    auto wheel2 = make<Detail>("Колесо переднее 2", 5.5, "Резина");
    auto wheel3 = make<Detail>("Колесо заднее 1", 6.0, "Укрепленная резина");
    auto wheel4 = make<Detail>("Колесо заднее 2", 6.0, "Укрепленная резина");

    // Создаю сборки
    auto fasteners = make<Assembly>("Крепежный набор", 0.0, "Металл");
    auto vehicle = make<Assembly>("Транспорт", 0.0, "Металл");

    // Добавляю детали в сборки
    fasteners->add(bolt);
    fasteners->add(nut);

    vehicle->add(frame);
    vehicle->add(wheel1);
    vehicle->add(wheel2);
    vehicle->add(wheel3);
    vehicle->add(wheel4);
    vehicle->add(fasteners);

    // Помещаю сборки в хранилище
    storage.push_back(fasteners);
    storage.push_back(vehicle);

    // Вывод
    cout << "\t|||ХРАНИЛИЩЕ|||" << endl;
    for (size_t i = 0; i < storage.size(); i++) {
        cout << i + 1 << ". ";
        storage[i]->show();  // Полный вывод для всех объектов
    }

    storage.clear();
    return 0;
}
//Zadanie 2
/*
#include <iostream>
#include <vector>
#include <memory>
#include <ctime>
using namespace std;

// Базовый класс
class Base {
protected:
    Base() = default; // Защищенный конструктор
public:
    virtual ~Base() = default; // Виртуальный деструктор

    // Виртуальный метод для демонстрации поведения
    virtual void show() const {
        cout << "Это объект Base" << endl;
    }

    friend shared_ptr<Base> createBase(); // Дружественная функция для доступа к protected конструктору
};

// Производный класс
class Derived : public Base {
protected:
    Derived() = default; // Защищенный конструктор
public:
    ~Derived() override = default; // Виртуальный деструктор

    // Переопределение виртуального метода
    void show() const override {
        cout << "Это объект Derived" << endl;
    }

    friend shared_ptr<Derived> createDerived(); // Дружественная функция для доступа к protected конструктору
};

// Функции для создания объектов
shared_ptr<Base> createBase() {
    return shared_ptr<Base>(new Base());  // Создаем Base через friend-функцию
}

shared_ptr<Derived> createDerived() {
    return shared_ptr<Derived>(new Derived());  // Создаем Derived через friend-функцию
}

// Хранилище для объектов
vector<shared_ptr<Base>> storage;

// Функция для добавления объектов в хранилище
void add(shared_ptr<Base> obj) {
    storage.push_back(obj);  // Добавляем объект в конец вектора
}

int main() {
    setlocale(LC_ALL, "RU");
    srand(time(0));

    cout << "|||СОЗДАНИЕ ОБЪЕКТОВ|||" << endl;

    // Создаем 5 случайных объектов
    for (int i = 0; i < 5; i++) {
        int random_num = rand() % 10 + 1;  // Генерируем случайное число

        shared_ptr<Base> obj;

        if (random_num % 2 == 0) {  // Четное число - создаем Base
            cout << "Число " << i + 1 << ": " << random_num << " (четное)" << endl;
            obj = createBase();
        }
        else {  // Нечетное число - создаем Derived
            cout << "Число " << i + 1 << ": " << random_num << " (нечетное)" << endl;
            obj = createDerived();
        }

        add(obj);
    }

    cout << "\n|||ДЕМОНСТРАЦИЯ ПОВЕДЕНИЯ ОБЪЕКТОВ|||" << endl;

    // Показываем разницу в поведении для каждого объекта
    for (size_t i = 0; i < storage.size(); i++) {
        cout << "Число " << i + 1 << ": ";
        storage[i]->show();
    }

    // Очищаем хранилище (автоматически вызовутся деструкторы)
    storage.clear();
    return 0;
}
*/