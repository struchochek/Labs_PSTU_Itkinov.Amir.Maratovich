#include <iostream>
#include <clocale>
#include <vector>
#include <windows.h>

using namespace std;

// ======================================
// ОЧЕРЕДЬ
// ======================================

struct Queue {
private:
    struct Node {
        int data;
        Node* next;

        Node(int value) {
            data = value;
            next = nullptr;
        }
    };

    Node* front;
    Node* rear;

public:
    Queue() {
        front = nullptr;
        rear = nullptr;
    }

    // Удаление всех элементов с заданным значением
    void eraseValue(int value) {
        if (isEmpty()) return;

        Queue temp;

        // Переносим элементы, не совпадающие со значением
        while (!isEmpty()) {
            int x = pop();

            if (x != value) {
                temp.pushBack(x);
            }
        }

        // Возвращаем оставшиеся элементы
        while (!temp.isEmpty()) {
            pushBack(temp.pop());
        }
    }

    // Проверка на пустоту
    bool isEmpty() {
        return front == nullptr;
    }

    // Добавление в начало
    void pushFront(int value) {
        insertAt(0, value);
    }

    // Добавление в конец
    void pushBack(int value) {
        Node* newNode = new Node(value);

        if (rear == nullptr) {
            front = newNode;
            rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    // Удаление первого элемента
    int pop() {
        if (isEmpty()) return 0;

        Node* temp = front;
        int value = temp->data;

        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;

        return value;
    }

    // Добавление по индексу
    void insertAt(int index, int value) {
        if (index < 0) return;

        // Считаем количество элементов
        int size = 0;
        Node* temp = front;

        while (temp != nullptr) {
            size++;
            temp = temp->next;
        }

        if (index > size) return;

        // Перемещаем элементы до нужного индекса
        for (int i = 0; i < index; i++) {
            int temp = pop();
            pushBack(temp);
        }

        // Добавляем новый элемент
        pushBack(value);

        // Возвращаем оставшиеся элементы
        for (int i = 0; i < size - index; i++) {
            int temp = pop();
            pushBack(temp);
        }
    }

    // Добавление перед заданным элементом
    void insertBefore(int target, int value) {
        int index = 0;
        Node* temp = front;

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
        Node* temp = front;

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

        // Считаем количество элементов
        int size = 0;
        Node* temp = front;

        while (temp != nullptr) {
            size++;
            temp = temp->next;
        }

        if (index >= size) return;

        // Перемещаем элементы до нужного индекса
        for (int i = 0; i < index; i++) {
            int temp = pop();
            pushBack(temp);
        }

        // Удаляем нужный элемент
        pop();

        // Возвращаем оставшиеся элементы
        for (int i = 0; i < size - index - 1; i++) {
            int temp = pop();
            pushBack(temp);
        }
    }

    // Удаление K элементов с заданного индекса
    void eraseK(int index, int k) {
        if (index < 0 || k <= 0) return;

        for (int i = 0; i < k; i++) {
            if (isEmpty()) break;
            eraseAt(index);
        }
    }

    // Сортировка методом вставки с выводом каждого шага
    void insertionSort(bool ascending) {
        vector<int> arr;

        Node* temp = front;

        // Перенос элементов в массив
        while (temp != nullptr) {
            arr.push_back(temp->data);
            temp = temp->next;
        }

        cout << "\nПошаговая сортировка очереди:\n";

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

        // Возвращаем отсортированные элементы
        for (int i = 0; i < (int)arr.size(); i++) {
            pushBack(arr[i]);
        }

        cout << "Отсортированная очередь: ";
        print();
    }

    // Вывод очереди вперед
    void print() {
        Node* temp = front;

        if (temp == nullptr) {
            cout << "Очередь пуста.\n";
            return;
        }

        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }

    // Вывод очереди в обратном порядке
    void printReverse() {
        vector<int> arr;

        Node* temp = front;

        while (temp != nullptr) {
            arr.push_back(temp->data);
            temp = temp->next;
        }

        if (arr.empty()) {
            cout << "Очередь пуста.\n";
            return;
        }

        for (int i = (int)arr.size() - 1; i >= 0; i--) {
            cout << arr[i] << " ";
        }

        cout << endl;
    }

    // Удаление всей очереди
    void clear() {
        while (front != nullptr) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }

        rear = nullptr;
    }

    // Деструктор
    ~Queue() {
        clear();
    }
};


// ======================================
// МЕНЮ ДЛЯ ОЧЕРЕДИ
// ======================================

void runMenu(Queue& queue) {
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
            queue.pushFront(value);
            break;

        case 2:
            cout << "Введите значение: ";
            cin >> value;
            queue.pushBack(value);
            break;

        case 3:
            cout << "Введите индекс и значение: ";
            cin >> index >> value;
            queue.insertAt(index, value);
            break;

        case 4:
            cout << "Перед каким элементом добавить? ";
            cin >> index;

            cout << "Введите новое значение: ";
            cin >> value;

            queue.insertBefore(index, value);
            break;

        case 5:
            cout << "После какого элемента добавить? ";
            cin >> index;

            cout << "Введите новое значение: ";
            cin >> value;

            queue.insertAfter(index, value);
            break;

        case 6:
            cout << "Введите индекс и количество элементов: ";
            cin >> index >> k;

            queue.eraseK(index, k);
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

                queue.insertAt(index + i, value);
            }

            break;

        case 8:
            queue.insertionSort(true);
            cout << "Очередь отсортирована по возрастанию.\n";
            break;

        case 9:
            queue.insertionSort(false);
            cout << "Очередь отсортирована по убыванию.\n";
            break;

        case 10:
            cout << "Очередь от начала к концу: ";
            queue.print();
            break;

        case 11:
            cout << "Очередь от конца к началу: ";
            queue.printReverse();
            break;

        case 12:
            cout << "Введите значение для удаления: ";
            cin >> value;

            queue.eraseValue(value);
            break;

        case 0:
            queue.clear();
            cout << "Очередь удалена.\n";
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

    Queue queue;

    // Начальные элементы
    queue.pushBack(5);
    queue.pushBack(2);
    queue.pushBack(8);
    queue.pushBack(1);
    queue.pushBack(6);

    cout << "Начальная очередь: ";
    queue.print();

    runMenu(queue);

    return 0;
}