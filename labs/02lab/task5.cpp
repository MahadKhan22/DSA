#include <iostream>
using namespace std;

int main(){
    int rows, cols;
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;

    int **columns = new int*[rows];

    for(int r = 0; r < rows; r++){
        int* (*column+r) = new int*[cols]; // idfk
    }
}