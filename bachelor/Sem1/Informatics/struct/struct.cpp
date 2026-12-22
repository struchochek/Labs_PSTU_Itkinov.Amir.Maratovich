// #include <iostream>
// #include <string>

// struct Advertising {
//     int countob;
//     int click;
//     float srs;
// };
// int main()
// {
//     using namespace std;
//     Advertising dohod;
//     dohod.countob;
//     dohod.click;
//     dohod.srs;
//     cin >> dohod.countob >> dohod.click >> dohod.srs;
//     cout << dohod.countob*dohod.click*dohod.srs;
//     return 0;
// }

// #include <iostream>
// #include <string>

// struct mem {
//     std::string f;
//     std::string i;
//     std::string o;
//     int days;
//     float opl;
//     float prem;
// };

// int main()
// {
//     using namespace std;
//     mem rab;
//     cin >> rab.f >> rab.i >> rab.o >> rab.days >> rab.opl >> rab.prem;
//     cout << rab.f << ' ' << rab.i << ' ' << rab.o << " dohod: " << ((rab.days * rab.opl) + rab.prem);
// }

#pragma region //односвязные списки
// #include <iostream>
// using namespace std;
// struct Node
// {
//     int data;
//     Node* next;
//     Node(int value)
//     {
//         data = value;
//         next = nullptr;
//     }    
// };
// struct list
// {
//     Node* head;
//     Node* tail;
//     list()
//     {
//         head = nullptr;
//         tail = nullptr;
//     }
//     void pushfront(int value);
//     void pushback(int value);
//     void popfront();
//     void popback();
//     Node* getat(int k);
//     void insert(int k, int value);
//     void erase(int k);
//     void show();
//     ~list()
//     {
//         while(head != nullptr)
//             popfront();
//         cout << '\n' << "list clear";
//     }
// };
// void list::pushfront(int value)
// {
//     Node* newnode = new Node(value);
//     newnode->next = head;
//     head = newnode;
//     if (tail == nullptr)
//         tail = newnode;
// }
// void list::pushback(int value)
// {
//     Node* newnode = new Node(value);
//     if (head == nullptr)
//     {
//         head = newnode;
//         return;
//     }
//     Node* current = head;
//     while (current->next != nullptr)
//     {
//         current = current->next;
//     }
//     current->next = newnode;
// }
// void list::popfront()
// {
//     if (head == nullptr) return;
//     Node* temp = head;
//     head = head->next;
//     delete temp;
// }
// void list::popback()
// {
//     if (head == nullptr) return;
//     Node* temp = head;
//     while (temp->next != nullptr)
//     {
//         temp = temp->next;
//     }
//     delete temp;
// }
// Node* list::getat(int k)
// {
//     int i = 0;
//     Node* temp = head;
//     while(temp != nullptr && i != k)
//     {
//         temp = temp->next;
//         i++;
//     }
//     if (i != k) return nullptr;
//     return temp;
// }
// void list::insert(int k, int value)
// {
//     Node* left = getat(k);
//     if (left == nullptr) return;
//     Node* temp = new Node(value);
//     temp->next = left->next;
//     left->next = temp;
// }
// void list::erase(int k)
// {
//     if (head == nullptr || k < 0) return;
//     if (k== 0)
//     {
//         popfront();
//         return;
//     }
//     Node* temp = getat(k-1);
//     Node* delel = getat(k);
//     if (temp == nullptr || delel == nullptr) return;
//     temp->next = delel->next;
//     delete delel;
// }
// void list::show()
// {
//     Node* temp = head;
//     while (temp != nullptr)
//     {
//         cout << temp->data << '\t';
//         temp = temp->next;
//     }
// }
// int main()
// {
//     list lst;
//     lst.pushback(10);
//     lst.pushback(11);
//     lst.pushback(12);
//     lst.pushback(13);
//     lst.insert(2, 100);
//     lst.erase(2);
//     // lst.popfront();
//     lst.show();
//     return 0;
// }
#pragma endregion

#pragma region //двусвязные списки
// #include <iostream>
// using namespace std;
// struct Node
// {
//     int data;
//     Node* next;
//     Node* prev;
//     Node(int value)
//     {
//         data = value;
//         next = nullptr;
//         prev = nullptr;
//     }
// };
// struct list
// {
//     Node* head;
//     Node* tail;
//     int size;
//     list()
//     {
//         head = nullptr;
//         tail = nullptr;
//     }
//     void pushfront(int value);
//     void pushback(int value);
//     void popfront();
//     void popback();
//     void show();
//     void erace(int k);
//     Node* getat(int k);
//     void insert(int k, int value);
//     ~list()
//     {
//         while (head != nullptr)
//         {
//             popfront();
//         }
//     }
// };
// void list::show()
// {
//     Node* temp = head;
//     while (temp != nullptr)
//     {
//         cout << temp->data << '\t';
//         temp = temp->next;
//     }
// }
// void list::pushfront(int value)
// {
//     Node* newnode = new Node(value);
//     newnode->next = head;
//     if (head != nullptr)
//         head->prev = newnode;
//     else
//         tail = newnode;
//     head = newnode;
// }
// void list::pushback(int value)
// {
//     Node* newnode = new Node(value);
//     newnode->prev = tail;
//     if (head != nullptr)
//         tail->next = newnode;
//     else
//         head = newnode;
//     tail = newnode;
// }
// void list::popfront()
// {
//     if (head == nullptr) return;
//     Node* temp = head;
//     head = head->next;
//     if (head != nullptr)
//         head->prev = nullptr;
//     else
//         head = nullptr;
//     delete temp;
// }
// void list::popback()
// {
//     if (head == nullptr) return;
//     Node* temp = tail;
//     tail = tail->prev;
//     if (tail != nullptr)
//         tail->next = nullptr;
//     else
//         tail = nullptr;
//     delete temp;
// }
// Node* list::getat(int k)
// {
//     if (head == nullptr || k >= size) return nullptr;
//     int index;
//     Node* temp;
//     if (k <= size/2)
//     {
//         temp = head;
//         index = 0;
//         while (index < k)
//         {
//             temp = temp->next;
//             index++;
//         }
//     }
//     else {
//         temp = tail;
//         index = size-1;
//         while (index > k)
//         {
//             temp = temp->prev;
//             index--;
//         }  
//     }
//     return temp;
// }
// void list::insert(int k, int value)
// {
//     Node* current = getat(k);
//     if (current == nullptr) return;
//     Node* newnode = new Node(value);
//     newnode->next = current->next;
//     newnode->prev = current;
//     if (current->next != nullptr)
//     {
//         current->next->prev = newnode;
//     }
//     else
//         tail = newnode;
//     current->next = newnode;  
//     size++;
// }

// void list::erace(int k)
// {
//     Node* current = getat(k-1);
//     if (current == nullptr) return;
//     Node* current1 = getat(k);
//     Node* current2 = getat(k+1);
//     if (current2 != nullptr)
//     {
//         current->next =current2;
//         current2->prev = current;
//         delete current1;
//     }
//     else{
//         current->next = nullptr;
//         delete current1;
//     }
//     size--;

// }
// int main()
// {
//     list lst;
//     lst.pushfront(1);
//     lst.pushfront(2);
//     lst.pushfront(3);
//     lst.pushfront(4);
//     lst.pushfront(5);
//     lst.erace(3);
//     lst.show();
// }
#pragma endregion

#pragma region //стэки(скобки)
// #include <iostream>
// using namespace std;
// #include <string>
// struct Node
// {
//     Node* next;
//     int data;
//     Node(int value)
//     {
//         data = value;
//         next = nullptr;
//     }
// };
// struct stack
// {
//     Node* top;
//     int size;
//     stack()
//     {
//         top = nullptr;
//         size = 0;
//     }
//     void push(int value);
//     void pop();

// };
// void stack::push(int value)
// {
//     Node* newnode = new Node(value);
//     if (top == nullptr)
//         top = newnode;
//     else{
//         newnode->next = top;
//         top = newnode;
//         size++;
//     }
// }
// void stack::pop()
// {
//     Node* temp = top;
//     if (top == nullptr) return;
//     top = top->next;
//     delete temp;
//     size--;
// }
// bool ispair(char open, char close)
// {
//     return (open == '(' && close == ')') || (open == '[' && close == ']') || (open == '{' && close == '}');
// }
// bool isopen(char c)
// {
//     return (c == '(' || c == '[' || c == '{');
// }
// bool checkbr(string str)
// {
//     stack st;
//     for (int i = 0; i < str.length(); i++)
//     {
//         char c = str[i];
//         if (isopen(c))
//             st.push(c);
//         else if (c == ')' || c == '}' || c == ']')
//             {
//                 if (st.top == nullptr)
//                     return false;
//                 if (!ispair(st.top->data, c))
//                     return false;
//                 st.pop();
//             }
//     }
//     return st.top == nullptr;
// }
// int main()
// {
//     string str = {'(', '[', ']', ')'};
//     if (checkbr(str))
//         cout << "true";
//     else
//         cout << "false";
//     return 0;
// }
#pragma endregion

#pragma region //оч
// #include <iostream>
// using namespace std;

// struct Node
// {
//     int data;
//     Node* next;
//     Node(int value)
//     {
//         data = value;
//         next = nullptr;
//     }
// };
// struct queue
// {
//     Node* head;
//     Node* tail;
//     int size;
//     queue()
//     {
//         head = nullptr;
//         tail = nullptr;
//         size = 0;
//     }
//     void popfront();
//     void pushback(int value);
//     Node* getat(int k);  
//     void show();
//     int getdata(int k);
//     void remel(int value);
// };
// void queue::pushback(int value)
// {
//     Node* newnode = new Node(value);
//     if (head == nullptr) 
//     {
//         head = newnode;
//         tail = newnode;
//     }
//     else {
//         tail->next = newnode;
//         tail = newnode;
//     }
//     size++;
// }
// void queue::popfront()
// {
//     if (head == nullptr) return;
//     Node* temp = head;
//     if (head->next == nullptr)
//     {
//         head = nullptr;
//         tail = nullptr;
//     }
//     else {
//         head = head->next;
//         delete temp;
//     }
//     size--;
// }
// Node* queue::getat(int k)
// {
//     if (k >= size) return nullptr;
//     int i = 0;
//     Node* temp = head;
//     while (temp != nullptr && i != k)
//         {
//             i++;
//             temp = temp->next;
//         }
//         if (i == k)
//             return temp;
//         return nullptr;
// }
// int queue::getdata(int k)
// {
//     if (k >= size) return 0;
//     int i = 0;
//     Node* temp = head;
//     while (temp != nullptr && i != k)
//         {
//             i++;
//             temp = temp->next;
//         }
//         if (i == k)
//             return temp->data;
//         return 0;
// }
// void queue::show()
// {
//     Node* temp = head;
//     while(temp != nullptr)
//     {
//         cout << temp->data << '\t';
//         temp = temp->next;
//     }
// }
// void queue::remel(int value)
// {
//     if (head == nullptr) return;
//     int i = 0;
//     while (i < size)
//     {
//         if (head->data != value)
//         {
//             int temp = head->data;
//             pushback(temp);
//             popfront();
//             i++;
//         }
//         else
//         {
//             popfront();
//         }
        
//     }
// }
// int main()
// {
//     queue q;
//     q.pushback(10);
//     q.pushback(20);
//     q.pushback(30);
//     q.pushback(40);
//     q.pushback(50);
//     q.remel(20);
//     // cout << q.getdata(4);
//     q.show();
// }
#pragma endregion


// #include <iostream>
// #include <cmath>
// using namespace std;
// int main()
// {
//     int n = 5;
//     char arr[5][5];
//     int center = 5/2;
//     for (int i = 0; i<n; i++)
//     {
//         for (int j = 0; j<n; j++)
//         {
//             int dist = abs(i-center) + abs(j-center);
//             if (dist <= center)
//             {
//                 arr[i][j] = '0';
//                 cout << arr[i][j];
//             }
//             else
//             {
//                 arr[i][j] = '1';
//                 cout << arr[i][j];
//             }
//         }
//         cout << endl;
//     }
//     return 0;
// }

#include <iostream>
#include <string>
using namespace std;
struct Node
{
    Node* next;
    int data;
    Node(int value)
    {
        next = nullptr;
        data = value;
    }
};
struct stack
{
    Node* top;
    int size;
    stack()
    {
        top = nullptr;
        size = 0;
    }
    void pop();
    void push(int value);
};
void stack::pop()
{
    Node* temp = top;
    if (top == nullptr) return;
    top = top->next;
    delete temp;
    size--;
}
void stack::push(int value)
{
    Node* newnode = new Node(value);
    if (top == nullptr)
        top = newnode;
    else{
        newnode->next = top;
        top = newnode;
        size++;
    }
}
bool isopen(char c)
{
    return (c == '(' || c == '[' || c == '{');
}
bool ispair(char open, char close)
{
    return (open == '(' && close == ')') || (open == '[' && close == ']') || (open == '{' && close == '}');
}
bool checkbr(string str)
{
    stack st;
    for (int i = 0; i<str.length(); i++)
    {
        char c = str[i];
        if (isopen(c))
            st.push(c);
        else if (c == '}' || c == ']' || c == ')')
        {
            if (st.top == nullptr)
                return false;
            if (!ispair(st.top->data, c))
                return false;
            st.pop();
        }
    }
    return st.top == nullptr;
}
// bool checkbr(string str)
// {
//     stack st;
//     for (int i = 0; i < str.length(); i++)
//     {
//         char c = str[i];
//         if (isopen(c))
//             st.push(c);
//         else if (c == ')' || c == '}' || c == ']')
//             {
//                 if (st.top == nullptr)
//                     return false;
//                 if (!ispair(st.top->data, c))
//                     return false;
//                 st.pop();
//             }
//     }
//     return st.top == nullptr;
// }
int main()
{
    string str = {'(', '[', ']', ')'};
    if (checkbr(str))
        cout << "true";
    else
        cout << "false";
    return 0;
}
// добавить в начало, конец, по индексу
// решить задачи из 2 пункта для значений элементов до и после элемента
// удалить и добавить k элементов с индекса, сортировка методом вставки, удаление структуры
