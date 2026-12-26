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

const int MAX = 200;

class ArrayStack {
private:
    char arr[MAX];
    int top;

public:
    ArrayStack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == MAX - 1;
    }

    void push(char val) {
        if (isFull()) {
            cout << "Stack is full" << endl;
            return;
        }
        top++;
        arr[top] = val;
    }

    char pop() {
        if (isEmpty()) {
            cout << "Stack is empty" << endl;
            return '\0';
        }
        char val = arr[top];
        top--;
        return val;
    }

    char peek() {
        if (isEmpty()) {
            return '\0';
        }
        return arr[top];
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
    ArrayStack s; // operator stack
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