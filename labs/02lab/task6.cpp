#include <iostream>
using namespace std;

int main(){
    int n = 5;

    int* scores = new int[n];
    for (int i = 0; i < n; i++){   // for n entries
        scores[i] = i*10;
    }

    int* backup = new int[n];

    for(int i = 0; i < n; i++){
        *(backup+i) = *(scores+i); // copy all data
    }

    // output before freeing memory
    cout << "First score: " << scores [0] << endl;

    delete[] scores;               // delete array
    delete[] backup;

    return 0;
}