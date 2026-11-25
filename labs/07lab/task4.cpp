#include <iostream>
using namespace std;

class Node {
    public:
        char data; // the item
        Node* next; // the node below this one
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
            cout << value << " pushed" << endl;
        }
        
        char pop() {
            if (isEmpty()) {
                cout << "Stack is empty. Nothing to pop." << endl;
                return -1;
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
                return -1;
            }
            return top->data; // read the top item, do not remove it
        }
        
        void clear() {
            while (!isEmpty()) {
                pop(); // pop() frees each node
            }
        }
        
        void display() {
            if (isEmpty()) {
                cout << "Stack is empty." << endl;
                return;
            }
            cout << "Stack (top to bottom): ";
            Node* temp = top;
            while (temp != nullptr) {
                cout << temp->data << " ";
                temp = temp->next;
            }
            cout << endl;
        }
};



int main() {
    LinkedStack s = LinkedStack(); // instantiate stack object

    string str;
    cout << "Enter string to check whether balanced: ";
    getline(cin,str); // input string

    int length = str.length();
    
    for(int i = 0; i < length; i++){ // over the whole string

        if(str[i] == '{' || str[i] == '[' || str[i] == '('){ 
            s.push(str[i]); // push if openBracket
        }else{ // pop options: stack.top and closeBracket must match
            bool opt1 = (str[i] == '}' && s.peek()=='{');
            bool opt2 = (str[i] == ')' && s.peek()=='(');
            bool opt3 = (str[i] == ']' && s.peek()=='[');

            if(opt1 || opt2 || opt3) // if match, remove openBracket
                s.pop();
        }
    }

    if(s.isEmpty()){ // if all popped
        cout << "This expression is correct.";
    }else{ // if openBracket(s) left unmatched
        cout << "This expression is NOT correct.";
    }
}
