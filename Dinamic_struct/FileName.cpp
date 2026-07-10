#include <iostream>
using namespace std;

template <class T>
struct Node
{
    T data;
    Node<T>* next;

    Node(T value)
    {
        data = value;
        next = nullptr;
    }
};

template <class T>
class List
{
private:
    Node<T>* head;
    int count;

public:
    List()
    {
        head = nullptr;
        count = 0;
    }

    ~List()
    {
        while (head != nullptr)
        {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void PushBack(T value)
    {
        Node<T>* newNode = new Node<T>(value);

        if (head == nullptr)
        {
            head = newNode;
        }
        else
        {
            Node<T>* current = head;

            while (current->next != nullptr)
            {
                current = current->next;
            }

            current->next = newNode;
        }

        count++;
    }

    void Print()
    {
        Node<T>* current = head;

        while (current != nullptr)
        {
            cout << current->data << " ";
            current = current->next;
        }

        cout << endl;
    }

    void InsertAt(int pos, T value)
    {
        if (pos < 1 || pos > count + 1)
        {
            return;
        }

        Node<T>* newNode = new Node<T>(value);

        if (pos == 1)
        {
            newNode->next = head;
            head = newNode;
            count++;
            return;
        }

        Node<T>* current = head;

        for (int i = 1; i < pos - 1; i++)
        {
            current = current->next;
        }

        newNode->next = current->next;
        current->next = newNode;

        count++;
    }


    int Find(T value)
    {
        Node<T>* current = head;
        int pos = 1;

        while (current != nullptr)
        {
            if (current->data == value)
            {
                return pos;
            }

            current = current->next;
            pos++;
        }

        return 0;
    }

};


template <class T>
class Stack
{
private:
    Node<T>* top;

public:
    Stack()
    {
        top = nullptr;
    }

    ~Stack()
    {
        while (top != nullptr)
        {
            Pop();
        }
    }

    bool Empty()
    {
        return top == nullptr;
    }

    void Push(T value)
    {
        Node<T>* newNode = new Node<T>(value);
        newNode->next = top;
        top = newNode;
    }

    void Pop()
    {
        if (Empty())
        {
            return;
        }

        Node<T>* temp = top;
        top = top->next;
        delete temp;
    }

    T Top()
    {
        if (Empty())
        {
            throw "Stack is empty";
        }

        return top->data;
    }

    void Print()
    {
        Node<T>* current = top;

        while (current != nullptr)
        {
            cout << current->data << " ";
            current = current->next;
        }

        cout << endl;
    }
};

int main()
{
    List<int> list;

    list.PushBack(10);
    list.PushBack(20);
    list.PushBack(30);

    cout << "List: ";
    list.Print();

    list.InsertAt(2, 15);

    cout << "After InsertAt: ";
    list.Print();

    cout << "Find 20: " << list.Find(20) << endl;
    cout << "Find 100: " << list.Find(100) << endl;

    Stack<int> st;

    st.Push(5);
    st.Push(10);
    st.Push(15);

    cout << "Stack: ";
    st.Print();

    cout << "Top: " << st.Top() << endl;

    st.Pop();

    cout << "After Pop: ";
    st.Print();

    return 0;
}