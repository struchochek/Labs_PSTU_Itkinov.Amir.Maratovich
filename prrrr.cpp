#include <iostream>
#include <cmath> // для функции abs()

using namespace std;
template<class T>
class list
{
public:
    list();
    ~list();
    void pushback(T data);
    int getsize()
    {
        return size;
    }
    T& operator[](const int index);

private:
    template<class T>
    class Node
    {
    public:
        Node* pNext;
        T data;
        Node(T data, Node* pNext = nullptr)
        {
            this->data = data;
            this->pNext = pNext;
        }
    };
    int size;
    Node<T> *head;
};

template<class T>
list<T>::list()
{
    size = 0;
    head = nullptr;
}
template<class T>
list<T>::~list()
{

}
template<class T>
void list<T>::pushback(T data)
{
    if (head == nullptr)
        head = new Node<T>(data);
    else {
        Node<T> *current = this->head;
        while(current->pNext != nullptr)
        {
            current = current->pNext;
        }
        current->pNext = new Node<T>(data);
    }
    size++;

}
template<class T>
T & list<T>::operator[](const int index)
{
    int count = 0;
    Node<T> *current = this->head;
    while (current != nullptr)
    {
        if (count == index)
        {
            return current->data;
        }
        current = current->pNext;
        count++;
    }   
}

int main()
{
    list<int> lst;
    lst.pushback(5);
    lst.pushback(10);
    lst.pushback(22);
    for (int i = 0; i < lst.getsize(); i++)
       cout << lst[i] << '\t';
    return 0;
}