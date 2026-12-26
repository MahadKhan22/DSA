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

const int MAX = 200;

class ArrayStack {
private:
    string arr[MAX];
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

    void push(string val) {
        if (isFull()) {
            cout << "Stack is full" << endl;
            return;
        }
        top++;
        arr[top] = val;
    }

    string pop() {
        if (isEmpty()) {
            cout << "Stack is empty" << endl;
            return "";
        }
        string val = arr[top];
        top--;
        return val;
    }

    string peek() {
        if (isEmpty()) {
            return "";
        }
        return arr[top];
    }
};

bool isOperator(char c) { // true if c is operator
    if(c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
        return 1;
    }
    return 0;
}

int main() {
    ArrayStack s; // infixed string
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