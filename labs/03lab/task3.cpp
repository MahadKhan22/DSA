#include <iostream>
using namespace std;
const int MAXSIZE = 100;
 
class ArrayList
{
    int List[MAXSIZE];
    int Size;
public:
    ArrayList() { Size = 0; }          // constructor sets the list empty
 
    int size() { return Size; }
 
    int Insert(int p, int x)
    {
        if (Size == MAXSIZE)
            return -1;                 // list full
        if (p < 0 || p > Size)
            return -2;                 // index out of bound
        for (int i = Size; i > p; i--)
            List[i] = List[i - 1];     // shift the tail up
        List[p] = x;
        Size++;
        return 0;
    }
 
    int Delete(int p)
    {
        if (Size == 0)
            return -1;                 // list empty
        if (p < 0 || p > Size - 1)
            return -2;                 // index out of bound
        for (int i = p; i < Size - 1; i++)
            List[i] = List[i + 1];     // shift the tail down
        Size--;
        return 0;
    }
 
    void Display()
    {
        for (int i = 0; i < Size; i++)
            cout << List[i] << " ";
        cout << endl;
    }
};

int main()
{
    ArrayList testList;
    testList.Display();
    testList.Insert(0, 1);    testList.Display();
    testList.Insert(1, 2);    testList.Display();
    testList.Insert(0, 3);    testList.Display();
    testList.Insert(1, -5);   testList.Display();
    testList.Insert(3, 7);    testList.Display();
    testList.Delete(3);       testList.Display();
    testList.Delete(0);       testList.Display();
    return 0;
}
