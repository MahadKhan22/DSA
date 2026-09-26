#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;


void merge(int* arr, int left, int mid, int right){
    // find sizes for temp arrays
    int Lsize = mid - left + 1;
    int Rsize = right - mid;

    // make temp arrays to hold data while we work
    int* Larr = new int[Lsize];
    int* Rarr = new int[Rsize];

    // fill the temp arrays
    for(int i = 0; i < Lsize; i++){
        *(Larr+i) = *(arr+left+i);
    }
    for(int i = 0; i < Rsize; i++){
        *(Rarr+i) = *(arr+mid+1+i);
    }

    // init trackers
    int l = 0; // tracks Larr index
    int r = 0; // tracks Rarr index
    int k = left; // tracks main array index

    // while there's still elements to compare:
    while(l < Lsize && r < Rsize){

        // if current left elem is smaller than current right elem:
        if(Larr[l] <= Rarr[r]){ 
            // put the left elem in current main arr index 
            arr[k] = Larr[l];
            l++; // inc left array index
        }

        // if current right elem is smaller than current left elem:
        else{
            // put the right elem in current main arr index 
            arr[k] = Rarr[r];
            r++; // inc right array index
        }

        // inc main arr index
        k++;
    }


    // whatever remains in either array, put in main array
    while(l < Lsize){
        arr[k] = Larr[l];
        k++;
        l++;
    }
    while(r < Rsize){
        arr[k] = Rarr[r];
        k++;
        r++;
    }

    // free temp arr memory
    delete[] Larr;
    delete[] Rarr;
}


void mergeSort(int* arr, int left, int right){
    if (left>=right){ // if just 1 element, base case, ignore
        return;
    }

    int mid = left + (right-left)/2; // find mid val

    // sort left and right halves recursively
    mergeSort(arr, left, mid);
    mergeSort(arr, mid+1, right);

    // merge sorted halves back
    merge(arr, left, mid, right);
}


int main(){
    // init array
    cout << "Enter size of array: ";
    int n;
    cin >> n;
    int* arr = new int[n];

    // fill array
    srand(time(0));
    cout << "\nUnsorted Array:\n";
    for(int i = 0; i < n; i++){
        *(arr+i) = rand() % 101; // fills arr with random ints from 1..100
        cout << *(arr+i) << " ";
    }

    mergeSort(arr, 0, n-1);

    cout << "\nSortedArray:\n";
    for(int i = 0; i < n; i++){
        cout << *(arr+i) << " ";
    }

    delete[] arr;
}
