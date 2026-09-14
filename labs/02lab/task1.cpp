#include <iostream>
using namespace std;

int main(){
    int size;                                                 // take input
    cout << "Enter size of array: ";
    cin >> size;

    int *arr = new int[size];                                 // init array
    double sum = 0;                                           // init sum/avg var

    for(int i = 0; i<size; i++){                              // over the array
        *(arr+i) = i+1;                                       // fill array with values 1..N
        sum += *(arr+i);                                      // add element to sum
    }

    cout << "\nSum of all entries is " << sum << endl;        // output sum
    cout << "Average of all entries is " << sum/size << endl; // output avg

    delete[] arr;                                             // clean memory
}