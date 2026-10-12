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
        Search(value);
        if(loc!=nullptr){
            cout <<value<<" already exists. Not inserted.\n";
            return;
        }else{
            if(ploc==nullptr){
                InsertAtFront(value);
            }else{
                if(ploc == tail){
                    InsertAtEnd(value);
                }else{
                    ListNode* newNode = new ListNode;
                    newNode->data = value;
                    newNode->next = ploc->next;
                    newNode->prev = ploc;
                    ploc->next = newNode;
                    newNode->next->prev = newNode;
                }
            }
        }
    }

    void Delete(int value) {
        if(IsEmpty()){
            cout << "List is empty. Nothing to delete.\n";
            return;
        }
        Search(value);
        if(loc==nullptr){
            cout << value << " not found. Nothing deleted.\n";
            return;
        }
        if(loc==head){
            DeleteFront();
        }else if(loc==tail){
            DeleteLast();
        }else{ // value is at loc
            ploc->next = loc->next; // skip over it in next
            loc->next->prev = ploc; // skip over it in prev
            delete loc;
        }

        loc = nullptr;
        cout << value << " deleted.\n";
        return;
    }

    void DestroyList() {
        while(head!=nullptr){
            ListNode* temp = head;
            head = head->next;
            delete temp;

            tail = nullptr;
            loc = nullptr;
            ploc = nullptr;
        }        
    }

    // TASK 9: add operator<< here

};



    int main() {
    DoublyLinkedList list;
    int choice, value;
    do {
        cout << endl << "===== Doubly Linked List Menu =====" << endl;
        cout << "1. Insert a value (sorted)" << endl;
        cout << "2. Delete a value" << endl;
        cout << "3. Search a value" << endl;
        cout << "4. Print forward" << endl;
        cout << "5. Print backward" << endl;
        cout << "6. Delete the first node" << endl;
        cout << "7. Delete the last node" << endl;
        cout << "8. Destroy the list" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                list.InsertSorted(value);
                list.PrintList();
            break;

            case 2:
                cout << "Enter value to delete: ";
                cin >> value;
                list.Delete(value);
                list.PrintList();
            break;

            case 3:
                cout << "Enter value to delete: ";
                cin >> value;
                list.Search(value);
                if(list.loc == nullptr)
                    cout << "Not found.\n";
                else
                    cout << "Found.\n";
            break;

            case 4:
                list.PrintList();
                // TASK 8: print the list forward
            break;

            case 5:
                list.PrintBackward();
                // TASK 8: print the list backward
            break;

            case 6:
                if(list.IsEmpty())
                    cout << "List empty. Nothing to delete.\n";
                else
                    cout << "Deleted " << list.DeleteFront() << endl;
            break;

            case 7:
                if(list.IsEmpty())
                    cout << "List empty. Nothing to delete.\n";
                else
                    cout << "Deleted " << list.DeleteLast() << endl;
            break;

            case 8:
            list.DestroyList();
            cout << "All nodes deleted.\n";
                // TASK 8: call DestroyList() and print "All nodes deleted."
            break;

            case 0:
                list.DestroyList(); // free all nodes before the program ends
                cout << "Goodbye!" << endl;
            break;

            default:
                cout << "Invalid choice. Try again." << endl;
        }
    } while (choice != 0);

    return 0;
}