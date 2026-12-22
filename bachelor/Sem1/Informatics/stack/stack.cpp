#include <iostream>
#include <clocale>
#include <vector>
#include <windows.h>

using namespace std;

// ======================================
// СТЕК
// ======================================

struct Stack {
private:
    struct Node {
        int data;
        Node* next;

        Node(int value) {
            data = value;
            next = nullptr;
        }
    };

    Node* top;

public:
    Stack() {
        top = nullptr;
    }

    // Проверка на пустоту
    bool isEmpty() {
        return top == nullptr;
    }

    // Добавление в начало (вершину стека)
    void pushFront(int value) {
        Node* newNode = new Node(value);
        newNode->next = top;
        top = newNode;
    }
    void create(8)
    {
        for (int i = 0; i<10; i++)
        {
            Node* newnode = new Node(i);
            newnode->next = top;
            top = newnode;   
        }
    }
    // Извлечение верхнего элемента
    int pop() {
        if (isEmpty()) return 0;

        Node* temp = top;
        int value = temp->data;

        top = top->next;
        delete temp;

        return value;
    }

    // Добавление в конец
    void pushBack(int value) {
        Stack temp;

        while (!isEmpty()) {
            temp.pushFront(pop());
        }

        pushFront(value);

        while (!temp.isEmpty()) {
            pushFront(temp.pop());
        }
    }

    // Добавление по индексу
    void insertAt(int index, int value) {
        if (index < 0) return;

        Stack temp;

        for (int i = 0; i < index; i++) {
            if (isEmpty()) {
                while (!temp.isEmpty()) {
                    pushFront(temp.pop());
                }
                return;
            }

            temp.pushFront(pop());
        }

        pushFront(value);

        while (!temp.isEmpty()) {
            pushFront(temp.pop());
        }
    }

    // Добавление перед заданным элементом
    void insertBefore(int target, int value) {
        int index = 0;
        Node* temp = top;

        while (temp != nullptr && temp->data != target) {
            temp = temp->next;
            index++;
        }

        if (temp == nullptr) {
            cout << "Элемент не найден!\n";
            return;
        }

        insertAt(index, value);
    }

    // Добавление после заданного элемента
    void insertAfter(int target, int value) {
        int index = 0;
        Node* temp = top;

        while (temp != nullptr && temp->data != target) {
            temp = temp->next;
            index++;
        }

        if (temp == nullptr) {
            cout << "Элемент не найден!\n";
            return;
        }

        insertAt(index + 1, value);
    }

    // Удаление по индексу
    void eraseAt(int index) {
        if (index < 0 || isEmpty()) return;

        Stack temp;

        for (int i = 0; i < index; i++) {
            if (isEmpty()) {
                while (!temp.isEmpty()) {
                    pushFront(temp.pop());
                }
                return;
            }

            temp.pushFront(pop());
        }

        if (!isEmpty()) {
            pop();
        }

        while (!temp.isEmpty()) {
            pushFront(temp.pop());
        }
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
        Stack temp;

        while (!isEmpty()) {
            int x = pop();

            if (x != value) {
                temp.pushFront(x);
            }
        }

        while (!temp.isEmpty()) {
            pushFront(temp.pop());
        }
    }

    // Сортировка методом вставки с выводом каждого шага
    void insertionSort(bool ascending) {
        vector<int> arr;

        Node* temp = top;

        while (temp != nullptr) {
            arr.push_back(temp->data);
            temp = temp->next;
        }

        cout << "\nПошаговая сортировка стека (LIFO):\n";

        // Сортировка вставками
        for (int i = 1; i < (int)arr.size(); i++) {
            int key = arr[i];
            int j = i - 1;

            while (j >= 0 &&
                (ascending
                    ? arr[j] > key
                    : arr[j] < key)) {

                arr[j + 1] = arr[j];
                j--;
            }

            arr[j + 1] = key;

            // Вывод отсортированной части
            cout << "Шаг " << i << ": отсортированная часть -> ";

            for (int k = 0; k <= i; k++) {
                cout << arr[k] << " ";
            }

            cout << endl;
        }

        clear();

        // Восстановление стека
        for (int i = (int)arr.size() - 1; i >= 0; i--) {
            pushFront(arr[i]);
        }

        cout << "Отсортированный стек: ";
        print();
    }

    // Вывод стека сверху вниз
    void print() {
        Node* temp = top;

        if (temp == nullptr) {
            cout << "Стек пуст.\n";
            return;
        }

        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }

    // Вывод стека снизу вверх
    void printReverse() {
        vector<int> arr;

        Node* temp = top;

        while (temp != nullptr) {
            arr.push_back(temp->data);
            temp = temp->next;
        }

        if (arr.empty()) {
            cout << "Стек пуст.\n";
            return;
        }

        for (int i = (int)arr.size() - 1; i >= 0; i--) {
            cout << arr[i] << " ";
        }

        cout << endl;
    }

    // Удаление всего стека
    void clear() {
        while (top != nullptr) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }

    // Деструктор
    ~Stack() {
        clear();
    }
};


// ======================================
// МЕНЮ ДЛЯ СТЕКА
// ======================================

void runMenu(Stack& stack) {
    int choice;

    do {
        cout << "\n========== МЕНЮ ==========\n";
        cout << "1. Добавить в начало\n";
        cout << "2. Добавить в конец\n";
        cout << "3. Добавить по индексу\n";
        cout << "4. Добавить перед элементом\n";
        cout << "5. Добавить после элемента\n";
        cout << "6. Удалить K элементов с индекса\n";
        cout << "7. Добавить K элементов с индекса\n";
        cout << "8. Сортировка по возрастанию\n";
        cout << "9. Сортировка по убыванию\n";
        cout << "10. Вывести очередь вперед\n";
        cout << "11. Вывести очередь назад\n";
        cout << "12. Удалить по значению\n";
        cout << "0. Удалить очередь и выйти\n";

        cout << "\nВаш выбор: ";
        cin >> choice;

        int value, index, k;

        switch (choice) {

        case 1:
            cout << "Введите значение: ";
            cin >> value;
            stack.pushFront(value);
            break;

        case 2:
            cout << "Введите значение: ";
            cin >> value;
            stack.pushBack(value);
            break;

        case 3:
            cout << "Введите индекс и значение: ";
            cin >> index >> value;
            stack.insertAt(index, value);
            break;

        case 4:
            cout << "Перед каким элементом добавить? ";
            cin >> index;

            cout << "Введите новое значение: ";
            cin >> value;

            stack.insertBefore(index, value);
            break;

        case 5:
            cout << "После какого элемента добавить? ";
            cin >> index;

            cout << "Введите новое значение: ";
            cin >> value;

            stack.insertAfter(index, value);
            break;

        case 6:
            cout << "Введите индекс и количество элементов: ";
            cin >> index >> k;

            stack.eraseK(index, k);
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

                stack.insertAt(index + i, value);
            }

            break;

        case 8:
            stack.insertionSort(true);
            cout << "Стек отсортирован по возрастанию.\n";
            break;

        case 9:
            stack.insertionSort(false);
            cout << "Стек отсортирован по убыванию.\n";
            break;

        case 10:
            cout << "Стек сверху вниз: ";
            stack.print();
            break;

        case 11:
            cout << "Стек снизу вверх: ";
            stack.printReverse();
            break;

        case 12:
            cout << "Введите значение для удаления: ";
            cin >> value;
            stack.eraseValue(value);
            break;

        case 0:
            stack.clear();
            cout << "Стек удален.\n";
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

    Stack stack;

    // Начальные элементы
    stack.create();

    cout << "Начальный стек: ";
    stack.print();

    runMenu(stack);

    return 0;
}