//Завдання 1
//Додайте в клас двозв'язного списку механізм обробки винятків. На ваш вибір генеруйте винятки в разі помилок. Наприклад, брак пам'яті, спроба видалення з порожнього списку тощо.

#include <iostream>
#include <exception>
using namespace std;

class EmptyListException : public exception {	
public:
	const char* what() const noexcept override {
		return "List is empty.";
	}
};
class DoublyList {
private:
    struct Node {
        int data;
        Node* prev;
        Node* next;
    };
    Node* head;
    Node* tail;

public:
    DoublyList() : head(nullptr), tail(nullptr) {}

    void push_back(int value) {
        try {
            Node* newNode = new Node{ value, nullptr, nullptr };
            if (!head) {
                head = tail = newNode;
            }
            else {
                tail->next = newNode;
                newNode->prev = tail;
                tail = newNode;
            }
        }
        catch (bad_alloc&) {
            cout << "Invalid memory allocation\n";
        }
    }

    void pop_back() {
        if (!tail)
            throw EmptyListException();

        Node* temp = tail;
        if (head == tail) {
            head = tail = nullptr;
        }
        else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        delete temp;
    }

    void print() {
        Node* temp = head;
        while (temp) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    ~DoublyList() {
        while (head) {
            pop_back();
        }
    }
};

int main() {
    try {
        DoublyList list;

        list.push_back(10);
        list.push_back(20);
        list.print();
        list.pop_back();
        list.pop_back();
        list.pop_back();
    }
    catch (exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}

//Завдання 2
//Створіть ієрархію користувацьких класів - винятків.У ній мають бути класи для різних ситуацій.Як предметну область використовуйте ваші практичні та домашні завдання.Наприклад, мають бути присутні класи для опрацювання всіляких математичних помилок, нестачі пам'яті, проблем із роботою з файлами тощо.
#include <cmath>
#include <fstream>
using namespace std;

class AppException : public exception {
protected:
    const char* message;
public:
    AppException(const char* msg) : message(msg) {}
    const char* what() const noexcept override {
        return message;
    }
};

class MathException : public AppException {
public:
    MathException(const char* msg) : AppException(msg) {}
};
class DivideByZero : public MathException {
public:
	DivideByZero() : MathException("Devision by zero") {}

};
class NegativeSqrt : public MathException {
public: 
    NegativeSqrt() : MathException("Square root of negative number") {}
};

class FileException : public AppException {
public:
    FileException(const char* msg) : AppException(msg) {}
};
class MemoryException : public AppException {
public:
    MemoryException() : AppException("Memory allocation failed") {}
};

double divide(double a, double b) {
    if (b == 0)
        throw DivideByZero();
    return a / b;
}
double mysqrt(double x) {
    if(x<0)
		throw NegativeSqrt();
	return sqrt(x);
}
void openFile(const char* path) {
    ifstream file(path);
    if (!file)
        throw FileException("File not found");
}

int main(){
    try {
        cout << divide(10, 0) << endl;
    }
    catch (const AppException& e) {
        cout << "Math error: " << e.what() << endl;
    }
    try {
        cout << mysqrt(-1) << endl;
    }
    catch (const AppException& e) {
        cout << "Math error: " << e.what() << endl;
    }
    try {
        openFile("nonexistent.txt");
    }
    catch (const AppException& e) {
        cout << "File error: " << e.what() << endl;
    }
    return 0;
}