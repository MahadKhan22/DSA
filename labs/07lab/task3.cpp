#include <iostream>
using namespace std;

const int MAX = 200; // the stack can hold at most 3 items

class ArrayStack {
    private:
        char arr[MAX]; // the items are stored here
        int top; // index of the top item (-1 = empty)
    public:
        ArrayStack() { // constructor: start with an empty stack
            top = -1;
        }
        
        bool isEmpty() { return top == -1; }
        bool isFull() { return top == MAX - 1; }
        int size() { return top + 1; }
        
        void push(char value) {
            if (isFull()) {
                cout << "Stack is full. Cannot push " << value << endl;
                return;
            }
            top++; // move top one place up
            arr[top] = value; // store the new item there
            cout << value << " pushed" << endl;
        }

        char pop() {
            if (isEmpty()) {
                cout << "Stack is empty. Nothing to pop." << endl;
                return -1;
            }
            char value = arr[top]; // remember the top item
            top--; // move top one place down
            return value;
        }

        char peek() {
            if (isEmpty()) {
                cout << "Stack is empty." << endl;
                return -1;
            }
            return arr[top]; // read the top item, do not remove it
        }

        void clear() {
            top = -1; // forget all items
        }

        void display() {
            if (isEmpty()) {
                cout << "Stack is empty." << endl;
                return;
            }
            cout << "Stack (top to bottom): ";
            for (int i = top; i >= 0; i--) {
                cout << arr[i];
            }
            cout << endl;
        }
};


int main() {
    ArrayStack s = ArrayStack();

    string str;
    cout << "Enter string to check whether balanced: ";
    getline(cin,str);

    int length = str.length();
    
    for(int i = 0; i < length; i++){
        // cout << i <<": "<<str[i]<< endl;

        if(str[i] == '{' || str[i] == '[' || str[i] == '('){ // push openBracket
            s.push(str[i]);
        }else{ // options: stack.top and closeBracket must match
            bool opt1 = (str[i] == '}' && s.peek()=='{');
            bool opt2 = (str[i] == ')' && s.peek()=='(');
            bool opt3 = (str[i] == ']' && s.peek()=='[');

            if(opt1 || opt2 || opt3) // if match, remove openBracket
                cout << s.pop() << " popped\n";
        }
    }

    if(s.isEmpty()){ // if all popped
        cout << "This expression is correct.";
    }else{ // if openBracket(s) left unmatched
        cout << "This expression is NOT correct.";
    }
}