#include <iostream>
using namespace std;

int main(){
    cout << "Enter an integer: ";
    double x;
    cin >> x;

    cout << "Factorial of "<<x<<" is: ";

    if (x==0){cout<<1;}
    else{
        int i = x;
        while(i>1){
            i--;
            x=x*i;
        }
        cout<<x;
    }
}