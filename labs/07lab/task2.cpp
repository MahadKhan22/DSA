#include <iostream>
using namespace std;

class Node {
    public:
        int data; // the item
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
        
        void push(int value) { // a linked stack is never full
            Node* newnode = new Node();
            newnode->data = value;
            newnode->next = top; // new node sits on top of the old top
            top = newnode; // new node becomes the top
            count++;
            cout << value << " pushed" << endl;
        }
        
        int pop() {
            if (isEmpty()) {
                cout << "Stack is empty. Nothing to pop." << endl;
                return -1;
            }
            Node* temp = top; // remember the top node
            int value = temp->data;
            top = top->next; // the node below becomes the top
            delete temp; // free the old top node
            count--;
            return value;
        }
        
        int peek() {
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
    int choice = 0; // menu choice
    int val; // val to push or val popped

    do{
        cout<<"\n\n"<< // display menu
        " --- Stack as a linked list menu ---\n"<<
        "1. Check if stack empty\n"<<
        "2. Check size of stack\n"<<
        "3. Push data onto stack\n"<<
        "4. Pop data off of stack\n"<<
        "5. Peak data on top of stack\n"<<
        "6. Clear stack\n"<<
        "7. Display stack\n"<<
        "0. Quit\n\n"<<
        
        "Enter choice: ";
        cin >> choice;

        switch(choice){ // case switch logic
            case 1: // check if empty
                cout << "Stack is ";
                cout << (s.isEmpty()?"":"not ");
                cout << "empty.";
                break;
            case 2: // check size
                cout << "Size of stack: " << s.size();
                break;
            case 3: // push
                cout << "Enter data to push: ";
                cin >> val;
                s.push(val);
                break;
            case 4: // pop
                val = s.pop();
                if (val != -1){
                    cout << "Popped data: "<< val;
                }
                break;
            case 5: // peek
                val = s.peek();
                if(val != -1){
                    cout << "Value at top: "<< val;
                }
                break;
            case 6: // clear
                s.clear();
                cout << "Stack cleared.";
                break;
            case 7: // display stack
                s.display();
                break;
            case 0: // quit
                cout << "Goodbye!";
                break;
            default: // invalid input
                cout << "Not a valid choice, try again.";
        }

    }while(choice != 0); // repeat until quit

    return 0;
}