#include <iostream>
using namespace std;

int main(){
    int rows, cols;                   // take inputs for size
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;

    int **matrix = new int*[rows];   // init matrix

    for(int r = 0; r < rows; r++){   // for r rows
        *(matrix+r) = new int[cols]; // init row
    }

    int temp;                        // fill matrix
    for (int r = 0; r < rows; r++){
        for (int c = 0; c < cols; c++){
            cout << "Entry ("<<r+1<<","<<c+1<<"): ";
            cin >> temp;
            *(*(matrix+r)+c) = temp;
        }
    }

    cout << "\nROW-WISE TRAVERSAL:\n";
    for (int r = 0; r < rows; r++){  // row wise traversal
        for (int c = 0; c < cols; c++){
            cout << *(*(matrix+r)+c) << "  ";
        }
        cout << endl;
    }

    cout << "\nCOLUMN-WISE TRAVERSAL:\n";
    for (int c = 0; c < cols; c++){  // column wise traversal
        for (int r = 0; r < rows; r++){
            cout << *(*(matrix+r)+c) << "  ";
        }
        cout << endl;
    }

}