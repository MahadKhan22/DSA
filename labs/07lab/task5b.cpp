// Algorithm:
// 1. Read the postfix expression from left to right.
// 2. If an operand is found, push it (as a string) to the stack.
// 3. If an operator is found: 
//    3.1. Pop the top two operands (strings) from the stack: op1 (first pop) and op2 (second pop).
//    3.2. Create a new string: ( + op2 + operator + op1 + ).
//    3.3. Push the new string back onto the stack.
// 4. The final string in the stack is the Infix expression.

#include <iostream>
#include <string>

using namespace std;

class Node {
    public:
        string data;
        Node* next;
};

class LinkedStack {
    private:
        Node* top; // the top node (nullptr = empty)
        int count; // number of items

    public:
        LinkedStack() { // constructor: start with an empty stack
            top = nullptr;
            count = 0;
        }

        bool isEmpty() { return top == nullptr; }
        int size() { return count; }
        
        void push(string value) { // a linked stack is never full
            Node* newnode = new Node();
            newnode->data = value;
            newnode->next = top; // new node sits on top of the old top
            top = newnode; // new node becomes the top
            count++;
        }
        
        string pop() {
            if (isEmpty()) {
                cout << "Stack is empty. Nothing to pop." << endl;
                return "";
            }
            Node* temp = top; // remember the top node
            string value = temp->data;
            top = top->next; // the node below becomes the top
            delete temp; // free the old top node
            count--;
            return value;
        }
        
        string peek() {
            if (isEmpty()) {
                cout << "Stack is empty." << endl;
                return "";
            }
            return top->data; // read the top item, do not remove it
        }
};

bool isOperator(char c) { // true if c is operator
    if(c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
        return 1;
    }
    return 0;
}

int main() {
    LinkedStack s; // infixed string
    string postfix; // input string

    cout << "Enter postfix expression: ";
    cin >> postfix;

    for (int i = 0; i < postfix.length(); i++) {
        char ch = postfix[i]; // current char

        if (ch == ' ') { // remove whitespace
            continue;
        }

        if (isOperator(ch)) { // if operator
            string op1 = s.pop(); // store and remove top 2 elems
            string op2 = s.pop();

            string res = "(" + op2 + ch + op1 + ")"; // push infixed substring
            s.push(res);
        } else {
            string operand = "";
            operand += ch; // current char to str
            s.push(operand); // push current char
        }
    }
    // output the only element left in s:
    cout << "Infix expression: " << s.pop() << endl; 

    return 0;
}