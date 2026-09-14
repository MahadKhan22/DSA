#include <iostream>
using namespace std;

int main(){
    int size;
    cout << "Enter size of array: ";
    cin >> size;

    int *arr = new int[size];
    int temp;
    double sum = 0;
    for(int i = 0; i<size; i++){
        cout << "Enter value number "<<i+1<<": ";
        cin >> temp;
        *(arr+i) = temp;
        sum += *(arr+i);
    }

    cout << "\nSum of all entries is " << sum << endl;
    cout << "Average of all entries is " << sum/size << endl;

    delete[] arr; 
}