#include <iostream>
#include "lib.hpp"
using namespace std;

int main() {
    List<int> lst;

    lst.push_front(10);
    lst.push_front(20);
    lst.push_front(30);

    for (auto it = lst.begin(); it != lst.end(); it++) {
        cout << *it << endl;
    }
}