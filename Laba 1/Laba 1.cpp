//Zadanie 1
#include <iostream>
using namespace std;

int main()
{
    int n;
    cout << "Enter the length of the array: ";
    cin >> n;

    int* Arr = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> Arr[i];
    }
    cout << "Array: ";
    for (int i = 0; i < n; i++) {
        cout << Arr[i] << " ";
    }
    cout << endl;
    cout << "The address of the first element: " << &Arr[0] << endl;
    cout << "The addresses of other elements:\t" << "Difference between 1 and current:" << endl;
    for (int i = 1; i < n; i++) {
        cout << i + 1 << ") " << &Arr[i] << "\t\t\t" << (&Arr[i] - &Arr[0]) * 4 << endl; // домножаем на 4 так как int - 4 байта
    }

    delete[] Arr;
    return 0;
}

/* //Zadanie 2
#include <iostream>
#include <string>
using namespace std;

class Book {
public:
	string Author;
	string Title;
	string Type;
	bool error = false;

	Book(string author, string title, string type) {
		if (author.empty() || title.empty()) {
			error = true;
			cout << "Error" << endl; // проверяем есть ли название и автор
		}
		else {
			Author = author;
			Title = title;
			Type = type;
		}
	}

	void print() // вывод информации о книге, если она верно записана
	{
		if (error == false) {
			cout << "-/ \tAuthor: " << Author << "\tTitle: '" << Title << "'\tType: (" << Type << ")" << endl;
		}
	}
};

void ChooseWithSwitch(Book library[], int size) {
	int fictCount = 0;
	int techCount = 0;

	for (int i = 0; i < size; i++) {
		switch (library[i].Type[0]) { // берем первый символ типа
		case 'F': // художественная
			fictCount++;
			break;
		case 'T': // техническая
			techCount++;
			break;
		default: break;
		}
	}

	cout << "\nChoose with switch:" << endl;
	cout << "Fiction books: " << fictCount << endl;
	cout << "Technical books: " << techCount << endl;
}

void ChooseWithoutSwith(Book library[], int size) {
	int fictCount = 0;
	int techCount = 0;

	for (int i = 0; i < size; i++) {
		if (library[i].Type == "Fiction") { // проверяем тип
			fictCount++;
		}
		else if (library[i].Type == "Technical") { // проверяем тип
			techCount++;
		}
	}

	cout << "\nChoose without switch:" << endl;
	cout << "Fiction books: " << fictCount << endl;
	cout << "Technical books: " << techCount << endl;
}

int main() {
	int const size = 5;
	Book library[size]{
		Book("George Orwell", "1984", "Fiction"),
		Book("J.R.R. Tolkien", "The Lord of the Rings", "Fiction"),
		Book("Donald Knuth", "Donald Knuth", "Technical"),
		Book("Stephen King", "It", "Fiction"),
		Book("R. C. Martin", "Clean Code", "Technical")
	};

	cout << "Books in library: " << endl;
	for (int i = 0; i < size; i++)
	{
		library[i].print();
	}

	int choose; // реализую выбор между разными подсчетами
	cout << " Choose:\n1)Switch\n2)Without switch\n3)End programm \nEnter: ";
	cin >> choose;
	switch (choose) {
	case 1: ChooseWithSwitch(library, size); break;
	case 2: ChooseWithoutSwith(library, size); break;
	default: cout << "End programm";
	}

	return 0;
}
*/