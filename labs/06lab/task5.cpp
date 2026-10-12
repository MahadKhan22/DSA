#include <iostream>
using namespace std;

// One node of the list
class ListNode {
    public:
        int data; // the value stored in this node
        ListNode* next = nullptr; // address of the next node (nullptr at the end)
        ListNode* prev = nullptr; // address of the previous node (nullptr at the front)
};


// The list itself
class DoublyLinkedList {
    public:
        ListNode* head; // address of the first node
        ListNode* tail; // address of the last node
        ListNode* loc; // used by Search(): node that holds the value
        ListNode* ploc; // used by Search(): node just before loc
 
    // Constructor: an empty list has no nodes, so every pointer is nullptr
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        loc = nullptr;
        ploc = nullptr;
    }

    bool IsEmpty() {
        return head==nullptr;
        return false; // replace this line
    }

    void InsertAtFront(int value) {
        ListNode* newNode = new ListNode;
        newNode->data = value;
        if(IsEmpty()){
            head = newNode;
            tail = newNode;
        }else{
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }

    void PrintList() {
        if(IsEmpty()){
            cout << "List is empty.\n";
        }else{
            cout << "List: ";
            ListNode* temp = head;
            while(temp!=nullptr){
                cout << temp->data << " <-> ";
                temp = temp->next;
            }
            cout << "NULL\n";
        }
    }

    void PrintBackward() {
        if(IsEmpty()){
            cout << "List is empty.\n";
        }else{
            cout << "Backward: ";
            ListNode* temp = tail;
            while(temp!=nullptr){
                cout << temp->data << " <-> ";
                temp = temp->prev;
            }
            cout << "NULL\n";
        }
    }

    void InsertAtEnd(int value) {
        ListNode* newNode = new ListNode;
        newNode->data = value;
        if(IsEmpty()){
            head = newNode;
            tail = newNode;
        }else{
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
    }

    int DeleteFront() {
        if(IsEmpty()){
            cout << "List is empty. Nothing to delete.\n";
            return -1;
        }else{
            ListNode* temp = head;  // same address to delete
            int val = temp->data; // save val to return
            if(head==tail){ // if just 1 elem
                head = nullptr; // empty the list
                tail = nullptr;
            }else{          // if more than 1 elem
                head = head->next; // move head fwd
                head->prev = nullptr; // new head has no prev
            }
            delete temp;
            return val;
        }
    }

    int DeleteLast() {
        if(IsEmpty()){
            cout << "List is empty. Nothing to delete.\n";
            return -1;
        }else{
            ListNode* temp = tail;
            int val = temp->data;
            if(head==tail){
                head = nullptr;
                tail = nullptr;
            }else{
                tail = tail->prev;
                tail->next = nullptr;
            }
            delete temp;
            return val;
        }
    }

    void Search(int value) {
        loc = head; // start from front
        ploc = nullptr;
        // search all existing smaller values
        while(loc!=nullptr && loc->data < value){ 
            ploc = loc; // move pointers fwd
            loc = loc->next;
        } // loop will stop if found val or if went too far

        if(loc!=nullptr && loc->data != value){ // at a bigger value
            loc = nullptr; 
        }
    }

    void InsertSorted(int value) {
        // TASK 6: write your code here
    }

    void Delete(int value) {
        // TASK 7: write your code here
    }

    void DestroyList() {
        // TASK 8: write your code here
    }

    // TASK 9: add operator<< here

};


// Calls Search() and prints loc and ploc. (given)
void ShowSearch(DoublyLinkedList& list, int value) {
list.Search(value);
cout << "Search(" << value << "): ";
if (list.loc != nullptr)
cout << "found    ";
else
cout << "not found";
cout << " loc = ";
if (list.loc != nullptr) cout << list.loc->data << "  ";
else cout << "NULL";
cout << " ploc = ";
if (list.ploc != nullptr) cout << list.ploc->data;
else cout << "NULL";
cout << endl; // end the line
}


int main() {
DoublyLinkedList list; // empty list
list.InsertAtEnd(10); // build a sorted list:
list.InsertAtEnd(20);
list.InsertAtEnd(30);
list.InsertAtEnd(40);
list.PrintList();
ShowSearch(list, 5); // smaller than all values
ShowSearch(list, 10); // in the first node
ShowSearch(list, 30); // in a middle node
ShowSearch(list, 25); // not there, between 20 and 30
ShowSearch(list, 40); // in the last node
ShowSearch(list, 50); // bigger than all values
return 0;
}