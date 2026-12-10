#include <iostream>
#include "lib.hpp"
#include <forward_list>
#include <list>
using namespace std;

int main() {
    List<int> lst;
    forward_list<int> list1 = {25, 10, 60};

    lst.push_front(10);
    lst.push_front(20);
    lst.push_front(30);

    for (auto val : lst) {
        cout << val << ' ';
    }
    cout << " " << endl;

    list1.sort();
    for (auto it = list1.begin(); it != list1.end(); it++) {
        cout << *it << ' ';
    }
    cout << " " << endl;

    forward_list<int> list2 = {13, 15, 17};
    list1.merge(list2);
    for (auto val : list1) {
        cout << val << ' ';
    }
    cout << " " << endl;

    list2.reverse();
    for (auto val : list2) {
        cout << val << ' ';
    }
}
