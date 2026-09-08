#include <iostream>
using namespace std;

int main(){
    cout << "enter  first number: ";
    double x;
    cin >> x;
    cout << "enter second number: ";
    double y;
    cin >> y;

    if(x==y){cout<<"Both numbers are equal.";}
    else if(x>y){cout<<"First number is greater than the second.";}
    else{cout<<"Second number is greater than the first.";}
}

