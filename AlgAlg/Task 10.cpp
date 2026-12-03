#include <iostream>
using namespace std;

#define eps 1e-9

enum planet {
    Earth = 3,
    Mars = 4,
    Jupiter = 5,
    Venus = 2,
    Saturn = 6,
    Uranus = 7,
    Neptune = 8,
    Mercury = 1
};

class Bunny {
public:
    planet id;

    Bunny(planet index = Mercury) : id(index) {}
    ~Bunny() {}
};

class cmp1 {
public:
    static bool gt(const Bunny&b1, const Bunny&b2) {
        return (b1.id < b2.id);
    }
};

class cmp2 {
public:
    static bool gt(const int&b1, const int&b2) {
        return (b1 < b2);
    }
};

template <class T, class cmp>
class Heap {
private:
    T* arr;
    int size, capacity;
    void sift_up(int i);
    void sift_down(int i);
public:
    explicit Heap(int n) : size(0), capacity(n) {arr = new T[n];}
    ~Heap() {delete[] arr;}
    T pop();
    void push(T val);
    int get_size() {return size;}
    bool is_empty() {return size == 0;}
};

template <class cmp>
class Heap<Bunny, cmp> {
private:
    Bunny* arr;
    int size, capacity;
    void sift_up(int i);
    void sift_down(int i);
public:
    explicit Heap(int n) : size(0), capacity(n) {arr = new Bunny[n];}
    ~Heap() {delete[] arr;}
    Bunny pop();
    void push(Bunny val);
    int get_size() {return size;}
    bool is_empty() {return size == 0;}
    int smallest() {return arr[0].id;}
};

template <class T, class cmp>
void Heap<T, cmp>::sift_up(int i) {
    while (i > 0 && cmp::gt(arr[i], arr[(i - 1) / 2])) {
        T tmp = arr[i];
        arr[i] = arr[(i - 1) / 2];
        arr[(i - 1) / 2] = tmp;
        i = (i - 1) / 2;
    }
}

template <class T, class cmp>
void Heap<T, cmp>::sift_down(int i) {
    int fl = 1;
    while (fl) {
        int left  = 2 * i + 1, right = 2 * i + 2, mini  = i;

        if (left  < size && cmp::gt(arr[left],  arr[mini])) mini = left;
        if (right < size && cmp::gt(arr[right], arr[mini])) mini = right;

        if (mini == i) fl = 0;
        T tmp = arr[i];
        arr[i] = arr[mini];
        arr[mini] = tmp;
    
        i = mini;
    }
}

template <class T, class cmp>
T Heap<T, cmp>::pop() {
    if (is_empty()) throw runtime_error("Heap is empty!");
    T top = arr[0];
    arr[0] = arr[--size];
    if (size > 0) sift_down(0);
    return top;
}

template <class T, class cmp>
void Heap<T, cmp>::push(T val) {
    if (size == capacity) throw runtime_error("Heap is overflowed!");
    arr[size++] = val;
    sift_up(size - 1);
}

template <class cmp>
void Heap<Bunny, cmp>::sift_up(int i) {
    while (i > 0 && cmp::gt(arr[i], arr[(i - 1) / 2])) {
        Bunny tmp = arr[i];
        arr[i] = arr[(i - 1) / 2];
        arr[(i - 1) / 2] = tmp;
        i = (i - 1) / 2;
    }
}

template <class cmp>
void Heap<Bunny, cmp>::sift_down(int i) {
    int fl = 1;
    while (fl) {
        int left  = 2 * i + 1, right = 2 * i + 2, mini  = i;

        if (left  < size && cmp::gt(arr[left],  arr[mini])) mini = left;
        if (right < size && cmp::gt(arr[right], arr[mini])) mini = right;

        if (mini == i) fl = 0;
        Bunny tmp = arr[i];
        arr[i] = arr[mini];
        arr[mini] = tmp;
    
        i = mini;
    }
}

template <class cmp>
Bunny Heap<Bunny, cmp>::pop() {
    if (is_empty()) throw runtime_error("Heap is empty!");
    Bunny top = arr[0];
    arr[0] = arr[--size];
    if (size > 0) sift_down(0);
    return top;
}

template <class cmp>
void Heap<Bunny, cmp>::push(Bunny val) {
    if (size == capacity) throw runtime_error("Heap is overflowed!");
    arr[size++] = val;
    sift_up(size - 1);
}

int main() {
    Heap<Bunny, cmp1> h(1200);
    
    for (int i = 0; i < 1000; i++) {
        h.push(Earth);
        cout << h.get_size() << endl;
    }

    cout << "The smallest planet id is " << h.pop().id << endl;

    for (int i = 0; i < 999; i++) {
        cout << "This bunny is from planet " << h.pop().id << endl;
    }

    Heap<int, cmp2> h2(10);

    h2.push(1);
    h2.push(10);
    h2.push(-1);
    h2.push(8);
    h2.push(3);

    while (!h2.is_empty()) {
        cout << h2.pop() << endl;
    }

    return 0;
}
