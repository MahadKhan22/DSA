#include <iostream>
using namespace std;

int main(){
    for(int i = 1; i < 11; i++){
        for (int c = 1; c < 11; c++){
            cout << i*c << ", ";
        }
        cout << endl;
    }
}