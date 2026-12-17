#include <iostream>
#include <iterator>
using namespace std;

template <class T> class List;
template <class T> class Iterator;
template <class T> class Node;

template <class T>
class Iterator {
private:
    Node<T>* current;
    friend class List<T>;
public:
    using __iterator_category = forward_iterator_tag;
    using value_type = T;
    using difference_type = ptrdiff_t;
    
    explicit Iterator(Node<T>* node = nullptr) : current(node) {}
    Iterator& operator++() {
        if (current) current = current->next;
        return *this;
    }
    Iterator operator++ (int) {
        Iterator tmp = *this; 
        ++(*this); 
        return tmp;
    }
    T& operator*() {return current->value;}
    bool operator==(const Iterator& other) const {return current == other.current;}
    bool operator!=(const Iterator& other) const {return current != other.current;}
};

template <class T>
class Node {
private:
    T value;
    Node<T>* next;

    friend class List<T>;
    friend class Iterator<T>;
public:
    Node(T val) : value(val), next(nullptr) {}
    ~Node() {}
};

template <class T>
class List {
private:
    Node<T>* head;
public:
    List() : head(nullptr) {}
    T front() const {
        return head->value;
    }
    void push_front(T val) {
        Node<T>* newy = new Node<T>(val);
        newy->next = head;
        head = newy;
    }
    void pop_front() {
        if (head == nullptr) throw runtime_error("List is empty!");
        Node<T>* tmp = head;
        head = head->next;
        delete tmp;
    }
    using iterator = Iterator<T>;
    void insert_after(iterator pos, const T& val) {
        Node<T>* newy = new Node<T>(val);
        newy->next = pos.current->next;
        pos.current->next = newy;
    }
    void erase_after(iterator pos) {
        Node<T>* tmp = pos.current->next;
        pos.current->next = tmp->next;
        delete tmp;
    }
    void clear() {
        while (head != nullptr) {
            pop_front();
        }
    }
    ~List() {clear();}

    iterator begin() {return iterator(head);}
    iterator end() {return iterator(nullptr);}
};
