#include <iostream>
using namespace std;

int main(){
    string stra, strb;
    cout << "Enter first string: ";
    cin >> stra;
    cout << "Enter second string: ";
    cin >> strb;

    int lena = stra.length();
    int lenb = strb.length();

    char *a = new char[lena];
    char *b = new char[lenb];

    for(int i = 0; i < lena; i++){
        *(a+i) = stra[i];
    }
    for(int i = 0; i < lenb; i++){
        *(b+i) = strb[i];
    }

    char *ab = new char[lena+lenb];
    for(int i = 0; i < lena; i++){
        *(ab+i) = *(a+i);
    }
    for(int i = 0; i < lenb; i++){
        *(ab+lena+i) = *(b+i);
    }

    cout << "\nString  a: ";
    for(int i = 0; i < lena; i++){
        cout << *(a+i);
    }

    cout << "\nString  b: ";
    for(int i = 0; i < lenb; i++){
        cout << *(b+i);
    }

    cout << "\nString ab: ";
    for(int i = 0; i < lena+lenb; i++){
        cout << *(ab+i);
    }

    delete[] a;
    delete[] b;
    delete[] ab;
}