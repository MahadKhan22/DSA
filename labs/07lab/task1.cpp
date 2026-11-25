#include <iostream>
using namespace std;

const int MAX = 3; // the stack can hold at most 3 items

class ArrayStack {
    private:
        int arr[MAX]; // the items are stored here
        int top; // index of the top item (-1 = empty)
    public:
        ArrayStack() { // constructor: start with an empty stack
            top = -1;
        }
        
        bool isEmpty() { return top == -1; }
        bool isFull() { return top == MAX - 1; }
        int size() { return top + 1; }
        
        void push(int value) {
            if (isFull()) {
                cout << "Stack is full. Cannot push " << value << endl;
                return;
            }
            top++; // move top one place up
            arr[top] = value; // store the new item there
            cout << value << " pushed" << endl;
        }

        int pop() {
            if (isEmpty()) {
                cout << "Stack is empty. Nothing to pop." << endl;
                return -1;
            }
            int value = arr[top]; // remember the top item
            top--; // move top one place down
            return value;
        }

        int peek() {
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
                cout << arr[i] << " ";
            }
            cout << endl;
        }
};



int main() {
    ArrayStack s = ArrayStack();
    int choice = 0; // choice in menu
    int val; // val to push or val popped

    do{
        cout<<"\n\n"<< // menu
        " --- Stack as an array menu ---\n"<<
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
            case 7: // display
                s.display();
                break;
            case 0: // quit
                cout << "Goodbye!";
                break;
            default: // invalid choice
                cout << "Not a valid choice, try again.";
        }

    }while(choice != 0); // repeat until quit

    return 0;
}