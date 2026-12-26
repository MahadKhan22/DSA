# include <iostream>

struct stack{
    int data[5];
    int next;
};

void push(stack s, int datum){
    s.data[++s.next] = datum; 
}

int main(){
    stack s1;
    s1.next = -1;
    push(s1, 10);
    push(s1, 20);
    std::cout << s1.next;
}