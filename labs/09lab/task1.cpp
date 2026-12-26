#include <iostream>
using namespace std;

struct node {                           // one node of the tree
    int data;                           // the value
    int count;                          // number of children (we add this)
    node* next;                         // ARRAY of child nodes
};

int main() {                            // program starts here
    node* root = new node;              // the root node
    root->data = 91;                    // root stores 91
    root->count = 3;                    // root has 3 children
    root->next = new node[3];           // one array holds the 3 children
    root->next[0].data = 4;             // first child
    root->next[1].data = 8;             // second child
    root->next[2].data = 12;            // third child

    root->next[0].count = 2;            // node 4 has 2 children
    root->next[0].next = new node[2];   // array for 4's children
    root->next[0].next[0].data = 20;    // first child of 4
    root->next[0].next[1].data = 50;    // second child of 4

    root->next[1].count = 1;            // 8 has 1 child
    root->next[1].next = new node[1];   // 1 child
    root->next[1].next[0].data = 30;    // leaf node    
    root->next[1].next[0].count = 0;    // 0 children
    root->next[1].next[0].next = nullptr; // no child array

    root->next[2].count = 0;            // 12 is a leaf
    root->next[2].next = nullptr;       // no child array
    root->next[0].next[0].count = 0;    // 20 is a leaf
    root->next[0].next[0].next = nullptr; // no child array
    root->next[0].next[1].count = 0;    // 50 is a leaf
    root->next[0].next[1].next = nullptr; // no child array

    cout << "Root: " << root->data << endl; // print the root
    cout << root->data << " has children:"; // label
    for (int i = 0; i < root->count; i++) // each child of the root
        cout << " " << root->next[i].data; // print it
    cout << endl;                       // end the line
    for (int i = 0; i < root->count; i++) { // each child of the root
        node* c = &root->next[i];       // address of that child
        cout << c->data << " has " << c->count << " children:"; // label
        for (int j = 0; j < c->count; j++) // each grandchild
            cout << " " << c->next[j].data; // print it
        cout << endl;                   // end the line
    }

    delete[] root->next[1].next;        // free 8's child array
    delete[] root->next[0].next;        // free 4's child array
    delete[] root->next;                // free the root's child array
    delete root;                        // free the root
    return 0;                           // program ended normally
}
