#include <iostream>
using namespace std;

int main(){
    string stra, strb;              // take inputs
    cout << "Enter first string: ";
    cin >> stra;
    cout << "Enter second string: ";
    cin >> strb;

    int lena = stra.length();       // find lengths
    int lenb = strb.length();

    char *a = new char[lena];       // init char arrs
    char *b = new char[lenb];

    for(int i = 0; i < lena; i++){  // copy str to char arr
        *(a+i) = stra[i];           // for string a
    }
    for(int i = 0; i < lenb; i++){  // copy str to char arr 
        *(b+i) = strb[i];           // for string b
    }

    char *ab = new char[lena+lenb]; // init concat char arr
    for(int i = 0; i < lena; i++){  // for length of a:
        *(ab+i) = *(a+i);           // append a to concat
    }
    for(int i = 0; i < lenb; i++){  // for length of b
        *(ab+lena+i) = *(b+i);      // append b to concat
    }

    cout << "\nString  a: ";        // output a
    for(int i = 0; i < lena; i++){
        cout << *(a+i);
    }

    cout << "\nString  b: ";        // output b
    for(int i = 0; i < lenb; i++){
        cout << *(b+i);
    }

    cout << "\nString ab: ";        // output concat
    for(int i = 0; i < lena+lenb; i++){
        cout << *(ab+i);
    }

    delete[] a; // free memory
    delete[] b;
    delete[] ab;
}