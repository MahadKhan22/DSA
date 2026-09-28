#include <iostream>
using namespace std;

// node
class ListNode {
    public:
        int data;       // value stored at node
        ListNode* next = nullptr; // addy of next node
};


// list
class LinkedList {
    public:
        ListNode* start; // addy of first node
        ListNode* end;   // addy of last node
        ListNode* loc;   // node that holds the value
        ListNode* ploc;  // node previous to loc

    LinkedList(){
        start = nullptr;
        end = nullptr;
        loc = nullptr;
        ploc = nullptr;
    }

    bool IsEmpty(){
        if (start == nullptr){
            return true;
        }
        return false;   
    }

    void InsertAtFront(int value){
        ListNode* newnode = new ListNode();
        newnode->data = value; // put data in
        newnode->next = start; // point to the old first elem
        start = newnode;       // this is the new first elem
        if (end == nullptr){   // if no other nodes already there:
            end = newnode;         // this elem is also the tail.
        }
    }

    void PrintList(){
        if (start == nullptr){    // if empty
            cout << "List is empty.\n";
        }
        else{
            ListNode* temp = start;
            while(temp != nullptr){
                cout << temp->data << " -> ";
                temp = temp->next;
            }
            cout << "NULL" << endl;
        }
    }

    void InsertAtEnd(int value){
        ListNode* newnode = new ListNode();
        newnode->data = value;

        if(start == nullptr){   // if empty
            start = newnode;    // its the start node
            end = newnode;      // and the end node as well
        }
        else{
            end->next = newnode;
            end = newnode;
        }

    }

    void Search(int value){
        loc = start;    // start at first node
        ploc = nullptr; // no node before start

        while ((loc != nullptr) && (loc->data < value)){
            ploc = loc;         // ploc moves where loc is
            loc = loc->next;    // loc moves on
        }

        if ((loc != nullptr) && (loc->data != value)){
            loc = nullptr;  // stop search, couldnt find it
        }
    }

    void InsertSorted(int value){
        ListNode* newnode = new ListNode();
        newnode->data = value;
        Search(value);
        if(loc!=nullptr){
            cout<<value<<" already in list. not inserted.\n";
            return;
        }
        if(ploc==nullptr){InsertAtFront(value);} // didnt even move past start
        else if(ploc==end){InsertAtEnd(value);}  // reached end
        else{
            newnode->next = ploc->next; // new points to the one after ploc
            ploc->next = newnode;       // ploc points to new
        }

    }

    void Delete(int value){
        // task 6
    }

    void DestroyList(){
        // task 7
    }
};


void ShowSearch(LinkedList& list, int value){
    list.Search(value);

    cout << "Search(" << value << "): ";
    if(list.loc != nullptr)
        {cout << "found     ";}
    else
        {cout << "not found ";}

    cout << " loc = ";
    if(list.loc != nullptr) 
        {cout << list.loc->data;}
    else 
        {cout << "NULL";}
    
    cout << "  ploc = ";
    if (list.ploc != nullptr)
        { cout << list.ploc->data; }
    else
        {cout << "NULL";}
    cout << endl;
}


int main() {
    LinkedList list;
    list.InsertSorted(40);   // empty list
    list.InsertSorted(10);   // goes to the front
    list.InsertSorted(30);   // goes in the middle
    list.InsertSorted(20);   // goes in the middle
    list.InsertSorted(50);   // goes to the end
    list.InsertSorted(30);   // duplicate
    list.PrintList();
    cout << "First value: " << list.start->data << endl;
    cout << "Last value: " << list.end->data << endl;
    return 0;
}
