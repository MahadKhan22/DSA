#include <iostream>
using namespace std;

int main(){
    cout << "enter  first integer: ";
    int x;
    cin >> x;
    cout << "enter second integer: ";
    int y;
    cin >> y;

    bool mult = !(x%y);

    cout << "First integer is ";
    if(!mult){cout<<"NOT ";}
    cout << "a multiple of the second";
}