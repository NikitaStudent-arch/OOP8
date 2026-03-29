#include <iostream>
using namespace std;

template<class T>
struct Node {
    T data;
    Node<T>* next; //авториферентний клас
    Node(T value) {
        data = value;
        next = nullptr;
    }
};

template<class T>
class Stack {
    Node<T>* top;
public:
    Stack() {
        top = nullptr;
    }
    Stack(const Stack<T>& other) {
        top = nullptr;
        if (other.top == nullptr) return;
        Node<T>* current = other.top;
        Stack<T>* temp = new Stack<T>();
        while (current != nullptr) {
            temp.pushBack(current->data);
            current = current->next;
        }
        current = temp.top;
        while (current != nullptr) {
            pushBack(current->data);
            current = current->next;
        }
        delete temp;
    }
    bool isEmpty() {
        return top == nullptr;
    }
    void pushBack(T value) {
        Node<T>* newNode = new Node<T>(value);
        newNode->next = top;
        top = newNode;
    }
    void popBack() {
        if (isEmpty()) {
            cout << "Stack is empty" << endl;
            return;
        }
        Node<T>* current = top;
        top = top->next;
        delete current;
    }
    T peek() {
        if (isEmpty()) {
            cout << "Stack is empty" << endl;
        }
        return top->data;
    }
    void printStack() {
        Node<T>* current = top;
        while (current != nullptr)
        {
            cout << current->data << '\t';
            current = current->next;
        }
    }
    int size() {
        int count = 0;
        Node<T>* current = top;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }
    void clear() {
        while (!isEmpty()) {
            popBack();
        }
    }
    void reverse() {
        Node<T>* previous = nullptr;
        Node<T>* current = top;
        Node<T>* next = nullptr;
        while (current != nullptr) {
            next = current->next;
            current->next = previous;
            previous = current;
            current = next;
        }
        top = previous;
    }
    void removeValue(T value) {
        Node<T>* current;
        Stack<T>* temp = new Stack<T>();
        while (!isEmpty()) {
            current = top;
            if (current->data != value) {
                temp->pushBack(current->data);
            }
            popBack();
        }
        while (!temp->isEmpty()) {
            current = temp->top;
            pushBack(current->data);
            temp->popBack();
        }
        delete temp;
    }
    bool contains(T value) {
        Node<T>* current = top;
        while (current != nullptr) {
            if (current->data == value) return true;
            current = current->next;
        }
        return false;
    }
    T min() {
        Node<T>* current = top;
        T min = top->data;
        while (current != nullptr) {
            if (current->data < min)
            {
                min = current->data;
            }
            current = current->next;
        }
        return min;
    }
    bool isBalanced(string str) {
        Stack s;

        for (char ch : str) {

            // відкриваючі
            if (ch == '(' || ch == '{' || ch == '[') {
                s.push(ch);
            }
            // закриваючі
            else if (ch == ')' || ch == '}' || ch == ']') {

                if (s.isEmpty()) return false;

                char top = s.peek();

                if ((ch == ')' && top != '(') ||
                    (ch == '}' && top != '{') ||
                    (ch == ']' && top != '[')) {
                    return false;
                }

                s.pop();
            }
        }

        return s.isEmpty();
    }
    ~Stack() {
        while (!isEmpty()) {
            popBack();
        }
    }
};

int main()
{
    Stack<int>* stack = new Stack<int>();

    stack->pushBack(1);
    stack->pushBack(2);
    stack->pushBack(3);
    stack->pushBack(4);
    stack->pushBack(5);

    stack->printStack();
    cout << endl << endl;

    cout << "Size: " << stack->size() << endl << endl;

    cout << "Peek: " << stack->peek() << endl << endl;

    /*stack->clear();
    stack->printStack();
    cout << endl<< endl;*/

    stack->reverse();
    stack->printStack();
    cout << endl << endl;

    Stack<int>* stack1 = stack;
    stack1->printStack();
    cout << endl << endl;

    stack1->removeValue(5);
    stack1->printStack();
    cout << endl << endl;

    cout << "contains(4) == " << stack1->contains(4);
    cout << endl << endl;

    cout << "min() == " << stack1->min();
    cout << endl << endl;

    return 0;
}