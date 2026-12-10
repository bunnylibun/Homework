#include <iostream>
#include "lib.hpp"
#include <algorithm>

using namespace std;

int main() {
    List<int> lst;
    forward_list<int> list1 = {25, 10, 60};
    lst.push_front(10);
    lst.push_front(20);
    lst.push_front(30);
    lst.push_front(20);

    for_each(lst.begin(), lst.end(), [](int val) {
        cout << val << " ";
    });
    cout << "\n";
    cout << count(lst.begin(), lst.end(), 20) << endl;
    auto it = find(lst.begin(), lst.end(), 10);
    if (it != lst.end()) {cout << "We have 10" << endl;
    else {cout << "We don't have 10" << endl;
    transform(lst.begin(), lst.end(), [](int val) {
        return val*2;
    });
    for_each(lst.begin(), lst.end(), [](int val) {
        cout << val << " ";
    });

    lst.clear();
}
