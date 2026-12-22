#include <iostream>
#include <clocale>
#include <vector>
#include <windows.h>

using namespace std;

// ======================================
// ОДНОСВЯЗНЫЙ СПИСОК
// ======================================

struct ForwardList {
private:
    struct Node {
        int data;
        Node* next;

        Node(int value) {
            data = value;
            next = nullptr;
        }
    };

    Node* head;

public:
    ForwardList() {
        head = nullptr;
    }

    // Добавление в начало
    void pushFront(int value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    // Добавление в конец
    void pushBack(int value) {
        Node* newNode = new Node(value);

        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node* temp = head;

        while (temp->next != nullptr) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    // Добавление по индексу
    void insertAt(int index, int value) {
        if (index < 0) return;

        if (index == 0) {
            pushFront(value);
            return;
        }

        Node* temp = head;

        for (int i = 0; i < index - 1 && temp; i++) {
            temp = temp->next;
        }

        if (temp == nullptr) return;

        Node* newNode = new Node(value);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    // Добавление перед заданным элементом
    void insertBefore(int target, int value) {
        if (head == nullptr) return;

        if (head->data == target) {
            pushFront(value);
            return;
        }

        Node* temp = head;

        while (temp->next != nullptr &&
               temp->next->data != target) {
            temp = temp->next;
        }

        if (temp->next == nullptr) return;

        Node* newNode = new Node(value);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    // Добавление после заданного элемента
    void insertAfter(int target, int value) {
        Node* temp = head;

        while (temp != nullptr && temp->data != target) {
            temp = temp->next;
        }

        if (temp == nullptr) return;

        Node* newNode = new Node(value);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    // Удаление по индексу
    void eraseAt(int index) {
        if (index < 0 || head == nullptr) return;

        Node* temp = head;

        if (index == 0) {
            head = head->next;
            delete temp;
            return;
        }

        for (int i = 0; i < index - 1 && temp; i++) {
            temp = temp->next;
        }

        if (temp == nullptr || temp->next == nullptr) return;

        Node* del = temp->next;
        temp->next = del->next;

        delete del;
    }

    // Удаление K элементов с заданного индекса
    void eraseK(int index, int k) {
        if (index < 0 || k <= 0) return;

        for (int i = 0; i < k; i++) {
            if (index == 0 && head == nullptr) break;

            eraseAt(index);
        }
    }

    // Удаление всех элементов с заданным значением
    void eraseValue(int value) {
        Node* temp = head;
        Node* prev = nullptr;

        while (temp != nullptr) {
            if (temp->data == value) {
                Node* del = temp;

                if (prev == nullptr) {
                    head = temp->next;
                }
                else {
                    prev->next = temp->next;
                }

                temp = temp->next;
                delete del;
            }
            else {
                prev = temp;
                temp = temp->next;
            }
        }
    }

    // Сортировка методом вставки с выводом каждого шага
    void insertionSort(bool ascending) {
        Node* sorted = nullptr;
        Node* current = head;

        int step = 0;

        cout << "\nПошаговая сортировка односвязного списка:\n";

        while (current != nullptr) {
            Node* nextNode = current->next;

            if (sorted == nullptr ||
                (ascending
                    ? current->data < sorted->data
                    : current->data > sorted->data)) {

                current->next = sorted;
                sorted = current;
            }
            else {
                Node* temp = sorted;

                while (temp->next != nullptr &&
                    (ascending
                        ? temp->next->data <= current->data
                        : temp->next->data >= current->data)) {

                    temp = temp->next;
                }

                current->next = temp->next;
                temp->next = current;
            }

            current = nextNode;
            step++;

            // Вывод отсортированной части
            cout << "Шаг " << step
                << ": отсортированная часть -> ";

            Node* printTemp = sorted;

            while (printTemp != nullptr) {
                cout << printTemp->data << " ";
                printTemp = printTemp->next;
            }

            cout << endl;
        }

        head = sorted;

        cout << "Отсортированный список: ";
        print();
    }
    // Вывод списка
    void print() {
        Node* temp = head;

        if (temp == nullptr) {
            cout << "Список пуст.";
        }

        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }

    // Удаление всего списка
    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    ~ForwardList() {
        clear();
    }
};


// ======================================
// ДВУСВЯЗНЫЙ СПИСОК
// ======================================

struct DoublyList {
private:
    struct Node {
        int data;
        Node* next;
        Node* prev;

        Node(int value) {
            data = value;
            next = nullptr;
            prev = nullptr;
        }
    };

    Node* head;
    Node* tail;

public:
    DoublyList() {
        head = nullptr;
        tail = nullptr;
    }

    // Добавление в начало
    void pushFront(int value) {
        Node* newNode = new Node(value);

        newNode->next = head;

        if (head != nullptr) {
            head->prev = newNode;
        }
        else {
            tail = newNode;
        }

        head = newNode;
    }

    // Добавление в конец
    void pushBack(int value) {
        Node* newNode = new Node(value);

        newNode->prev = tail;

        if (tail != nullptr) {
            tail->next = newNode;
        }
        else {
            head = newNode;
        }

        tail = newNode;
    }

    // Добавление по индексу
    void insertAt(int index, int value) {
        if (index < 0) return;

        if (index == 0) {
            pushFront(value);
            return;
        }

        Node* temp = head;
        int i = 0;

        while (temp != nullptr && i < index) {
            temp = temp->next;
            i++;
        }

        if (i != index) return;

        if (temp == nullptr) {
            pushBack(value);
            return;
        }

        Node* newNode = new Node(value);

        newNode->next = temp;
        newNode->prev = temp->prev;

        temp->prev->next = newNode;
        temp->prev = newNode;
    }

    // Добавление перед заданным элементом
    void insertBefore(int target, int value) {
        Node* temp = head;

        while (temp != nullptr && temp->data != target) {
            temp = temp->next;
        }

        if (temp == nullptr) return;

        if (temp == head) {
            pushFront(value);
            return;
        }

        Node* newNode = new Node(value);

        newNode->prev = temp->prev;
        newNode->next = temp;

        temp->prev->next = newNode;
        temp->prev = newNode;
    }

    // Добавление после заданного элемента
    void insertAfter(int target, int value) {
        Node* temp = head;

        while (temp != nullptr && temp->data != target) {
            temp = temp->next;
        }

        if (temp == nullptr) return;

        if (temp == tail) {
            pushBack(value);
            return;
        }

        Node* newNode = new Node(value);

        newNode->next = temp->next;
        newNode->prev = temp;

        temp->next->prev = newNode;
        temp->next = newNode;
    }

    // Удаление по индексу
    void eraseAt(int index) {
        if (index < 0) return;

        Node* temp = head;

        for (int i = 0; i < index && temp; i++) {
            temp = temp->next;
        }

        if (temp == nullptr) return;

        if (temp->prev != nullptr) {
            temp->prev->next = temp->next;
        }
        else {
            head = temp->next;
        }

        if (temp->next != nullptr) {
            temp->next->prev = temp->prev;
        }
        else {
            tail = temp->prev;
        }

        delete temp;
    }

    // Удаление K элементов с заданного индекса
    void eraseK(int index, int k) {
        if (index < 0 || k <= 0) return;

        for (int i = 0; i < k; i++) {
            eraseAt(index);
        }
    }

    // Удаление всех элементов с заданным значением
    void eraseValue(int value) {
        Node* temp = head;

        while (temp != nullptr) {
            if (temp->data == value) {
                Node* del = temp;

                if (temp->prev != nullptr) {
                    temp->prev->next = temp->next;
                }
                else {
                    head = temp->next;
                }

                if (temp->next != nullptr) {
                    temp->next->prev = temp->prev;
                }
                else {
                    tail = temp->prev;
                }

                temp = temp->next;
                delete del;
            }
            else {
                temp = temp->next;
            }
        }
    }

   // Сортировка методом вставки с выводом каждого шага
    void insertionSort(bool ascending) {
        if (head == nullptr) return;

        Node* current = head->next;
        int step = 1;

        cout << "\nПошаговая сортировка двусвязного списка:\n";

        while (current != nullptr) {
            int key = current->data;
            Node* temp = current;

            while (temp->prev != nullptr &&
                (ascending
                    ? temp->prev->data > key
                    : temp->prev->data < key)) {

                temp->data = temp->prev->data;
                temp = temp->prev;
            }

            temp->data = key;

            // Вывод отсортированной части
            cout << "Шаг " << step
                << ": отсортированная часть -> ";

            Node* printTemp = head;

            for (int i = 0; i < step + 1 && printTemp != nullptr; i++) {
                cout << printTemp->data << " ";
                printTemp = printTemp->next;
            }

            cout << endl;

            current = current->next;
            step++;
        }

        cout << "Отсортированный список: ";
        print();
    }

    // Вывод списка вперед
    void print() {
        Node* temp = head;

        if (temp == nullptr) {
            cout << "Список пуст.";
        }

        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }

    // Вывод списка назад
    void printReverse() {
        Node* temp = tail;

        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->prev;
        }

        cout << endl;
    }

    // Удаление всего списка
    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        tail = nullptr;
    }

    ~DoublyList() {
        clear();
    }
};


// ======================================
// МЕНЮ ДЛЯ ОБОИХ СПИСКОВ
// ======================================

template <typename ListType>
void runMenu(ListType& list) {
    int choice;

    do {
        cout << "1. Добавить в начало\n";
        cout << "2. Добавить в конец\n";
        cout << "3. Добавить по индексу\n";
        cout << "4. Добавить перед элементом\n";
        cout << "5. Добавить после элемента\n";
        cout << "6. Удалить K элементов с индекса\n";
        cout << "7. Добавить K элементов с индекса\n";
        cout << "8. Сортировка по возрастанию\n";
        cout << "9. Сортировка по убыванию\n";
        cout << "10. Вывести список\n";
        cout << "11. Удалить по значению\n";
        cout << "0. Удалить список и выйти\n";

        cout << "Ваш выбор: ";

        cin >> choice;

        int value, index, k;

        switch (choice) {
        case 1:
            cout << "Введите значение: ";
            cin >> value;
            list.pushFront(value);
            break;

        case 2:
            cout << "Введите значение: ";
            cin >> value;
            list.pushBack(value);
            break;

        case 3:
            cout << "Введите индекс и значение: ";
            cin >> index >> value;
            list.insertAt(index, value);
            break;

        case 4:
            cout << "Перед каким элементом добавить? ";
            cin >> index;
            cout << "Введите новое значение: ";
            cin >> value;
            list.insertBefore(index, value);
            break;

        case 5:
            cout << "После какого элемента добавить? ";
            cin >> index;
            cout << "Введите новое значение: ";
            cin >> value;
            list.insertAfter(index, value);
            break;

        case 6:
            cout << "Введите индекс и количество элементов: ";
            cin >> index >> k;
            list.eraseK(index, k);
            break;

        case 7:
            cout << "Введите индекс и количество элементов: ";
            cin >> index >> k;

            if (index < 0 || k <= 0) {
                cout << "Неверные данные!\n";
                break;
            }

            for (int i = 0; i < k; i++) {
                cout << "Введите элемент " << i + 1 << ": ";
                cin >> value;
                list.insertAt(index + i, value);
            }
            break;

        case 8:
            list.insertionSort(true);
            cout << "Список отсортирован по возрастанию.\n";
            break;

        case 9:
            list.insertionSort(false);
            cout << "Список отсортирован по убыванию.\n";
            break;

        case 10:
            list.print();
            break;

        case 11:
            cout << "Введите значение для удаления: ";
            cin >> value;
            list.eraseValue(value);
            break;

        case 0:
            list.clear();
            cout << "Список удален.\n";
            break;

        default:
            cout << "Неверный пункт меню!\n";
        }

    } while (choice != 0);
}


// ======================================
// ГЛАВНАЯ ФУНКЦИЯ
// ======================================

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int choice;

    cout << "Выберите тип списка:\n";
    cout << "1. Односвязный список\n";
    cout << "2. Двусвязный список\n";
    cout << "Ваш выбор: ";

    cin >> choice;

    if (choice == 1) {
        ForwardList list;

        list.pushBack(5);
        list.pushBack(2);
        list.pushBack(8);
        list.pushBack(1);
        list.pushBack(6);

        cout << "\nНачальный список: ";
        list.print();

        runMenu(list);
    }
    else if (choice == 2) {
        DoublyList list;
        list.pushBack(5);
        list.pushBack(2);
        list.pushBack(8);
        list.pushBack(1);
        list.pushBack(6);

        cout << "\nНачальный список: ";
        list.print();

        runMenu(list);
    }
    else {
        cout << "Неверный выбор!\n";
    }

    return 0;
}