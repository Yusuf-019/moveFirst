#include <iostream>
#include "moduls.h"
using namespace std;

int main() {
    myString a("Hello");
    myString b("World");

    cout << a.print() << endl;
    cout << b.print() << endl;

    a.append(" ");
    a.append("World");

    cout << a.print() << endl;

    cout << "size: " << a.size() << endl;
    cout << "find o: " << a.find('o') << endl;
    cout << "compare: " << a.compare(b) << endl;

    return 0;
}