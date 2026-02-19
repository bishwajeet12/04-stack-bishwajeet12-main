#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>
#include <stdexcept>

using std::ostream;
using std::string;
using std::to_string;
using std::out_of_range;

template <class Type>
struct Node
{
    Type data;
    Node<Type>* next{nullptr};
};

template <class Type>
class Stack;

template <class Type>
ostream& operator<<(ostream&, const Stack<Type>& stack);

template <class Type>
class Stack
{
    friend ostream& operator<< <>(ostream&, const Stack<Type>& stack);

public:
    Stack();
    Stack(const Stack& other);
    Stack<Type>& operator=(const Stack<Type>& other);
    ~Stack();

    int size() const;
    bool empty() const;
    Type top() const;
    void push(const Type&);
    void pop();
    void pop(int);
    Type topPop();
    void clear();

private:
    Node<Type>* head;
    int count;
    // Helper to copy stack in correct order
    void copyFrom(const Stack<Type>& other);
};

/* ===== Implementation ===== */

template <class Type>
Stack<Type>::Stack() : head(nullptr), count(0)
{
}

template <class Type>
Stack<Type>::Stack(const Stack<Type>& other) : head(nullptr), count(0)
{
    copyFrom(other);
}

template <class Type>
Stack<Type>& Stack<Type>::operator=(const Stack<Type>& other)
{
    if (this != &other)
    {
        clear();
        copyFrom(other);
    }
    return *this;
}

template <class Type>
void Stack<Type>::copyFrom(const Stack<Type>& other)
{
    if (!other.head)
        return;

    // Use a temporary array to reverse order
    Type* temp = new Type[other.count];
    Node<Type>* current = other.head;
    int i = other.count - 1;

    while (current)
    {
        temp[i--] = current->data;
        current = current->next;
    }

    // Push into stack to preserve original order
    for (int j = 0; j < other.count; j++)
        push(temp[j]);

    delete[] temp;
}

template <class Type>
Stack<Type>::~Stack()
{
    clear();
}

template <class Type>
int Stack<Type>::size() const
{
    return count;
}

template <class Type>
bool Stack<Type>::empty() const
{
    return count == 0;
}

template <class Type>
Type Stack<Type>::top() const
{
    if (empty())
        throw out_of_range("Stack is empty");
    return head->data;
}

template <class Type>
void Stack<Type>::push(const Type& item)
{
    head = new Node<Type>{item, head};
    count++;
}

template <class Type>
void Stack<Type>::pop()
{
    if (empty())
        return;

    Node<Type>* temp = head;
    head = head->next;
    delete temp;
    count--;
}

template <class Type>
void Stack<Type>::pop(int num)
{
    for (int i = 0; i < num && !empty(); i++)
        pop();
}

template <class Type>
Type Stack<Type>::topPop()
{
    Type value = top();
    pop();
    return value;
}

template <class Type>
void Stack<Type>::clear()
{
    while (!empty())
        pop();
}

template <class Type>
ostream& operator<<(ostream& out, const Stack<Type>& stack)
{
    Node<Type>* current = stack.head;
    // Collect values in reverse order to print bottom->top
    int n = stack.count;
    Type* temp = new Type[n];
    int i = n - 1;

    while (current)
    {
        temp[i--] = current->data;
        current = current->next;
    }

    for (int j = 0; j < n; j++)
    {
        out << temp[j];
        if (j != n - 1)
            out << "->";
    }

    delete[] temp;
    return out;
}

#endif // STACK_H
