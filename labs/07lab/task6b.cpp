// Algorithm:
// 1. Read the expression from left to right.
// 2. If an operand is encountered, append it to the output string.
// 3. If an opening parenthesis '(' is found, push it onto the stack.
// 4. If a closing parenthesis ')' is found, pop operators from the stack to the output
//    until an opening parenthesis '(' is encountered. Discard both parentheses.
// 5. If an operator is encountered:
//    a. Pop operators from the stack to the output if they have higher or equal precedence
//       than the current operator, AND they are not an opening parenthesis.
//    b. Push the current operator onto the stack.
// 6. After scanning the entire expression, pop any remaining operators from the stack to the output.

#include <iostream>
#include <string>

using namespace std;

class Node {
    public:
        char data;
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
        
        void push(char value) { // a linked stack is never full
            Node* newnode = new Node();
            newnode->data = value;
            newnode->next = top; // new node sits on top of the old top
            top = newnode; // new node becomes the top
            count++;
        }
        
        char pop() {
            if (isEmpty()) {
                cout << "Stack is empty. Nothing to pop." << endl;
                return '\0';
            }
            Node* temp = top; // remember the top node
            char value = temp->data;
            top = top->next; // the node below becomes the top
            delete temp; // free the old top node
            count--;
            return value;
        }
        
        char peek() {
            if (isEmpty()) {
                cout << "Stack is empty." << endl;
                return '\0';
            }
            return top->data; // read the top item, do not remove it
        }
};

bool isOperator(char c) { // true if c is operator
    if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
        return 1;
    }
    return 0;
}

int precedence(char op) { // returns precedence of operator
    if (op == '^') {
        return 3;
    }
    if (op == '*' || op == '/') {
        return 2;
    }
    if (op == '+' || op == '-') {
        return 1;
    }
    return 0;
}

int main() {
    LinkedStack s; // operator stack
    string infix; // input string
    string postfix = ""; // output string

    cout << "Enter infix expression: ";
    cin >> infix;

    for (int i = 0; i < infix.length(); i++) {
        char ch = infix[i]; // current char

        if (ch == ' ') { // remove whitespace
            continue;
        }

        if (ch == '(') { // push open bracket
            s.push(ch);
        } else if (ch == ')') { // pop until matching '('
            while (!s.isEmpty() && s.peek() != '(') {
                postfix += s.pop();
            }
            s.pop(); // remove '('
        } else if (isOperator(ch)) { // if operator
            while (!s.isEmpty() && s.peek() != '(' && precedence(s.peek()) >= precedence(ch)) {
                postfix += s.pop();
            }
            s.push(ch); // push current operator
        } else { // operand
            postfix += ch;
        }
    }

    // pop remaining operators from stack
    while (!s.isEmpty()) {
        postfix += s.pop();
    }

    cout << "Postfix Expression-> " << postfix << endl;

    return 0;
}