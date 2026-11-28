#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

/*
### Day1 - Dynamic Array:
#### 1- Implement Your Own Vector Class in C++
- Your implementation must satisfy the following requirements:
  - Implement dynamic memory allocation using new and delete[].
  - Implement automatic capacity doubling (2 → 4 → 8 → 16).
  - Implement dynamic resizing by allocating new memory and copying existing elements.
  - Overload operator[] to access and modify elements using indexing.
  - Implement push_back() to add new elements and handle capacity expansion.
  - Implement pop_back() to remove the last element.
  - Implement clear() to remove all elements while keeping allocated capacity.
  - **Bonus Challenge:** Test your MyVector implementation with both primitive data types (int, double) and user-defined classes such as Customer.
*/

template <typename T>
class MyVector{
private:
    T* arr;
    int size;
    int capacity;

    void doubleArrSize(){
        int newCapacity = capacity * 2;
        T* newArr = new T[newCapacity];
        for (int i = 0; i< size; i++){
            newArr[i] = arr[i];
        }
        delete[] arr;
        arr = newArr;
        capacity = newCapacity;
    }


public:
    MyVector(){
        capacity = 2;
        size = 0;
        arr = new T[capacity];
    }

    ~MyVector(){
        delete[] arr;
    }

    void push_back(const T& value) {
        if (size == capacity)
            doubleArrSize();
        arr[size++] = value;
    }

    void pop_back() {
        if (size == 0)
            throw out_of_range("Vector is empty");
        size--;
    }


    void clear() { size = 0; }


    T& operator[](int i) {
        if (i < 0 || i >= size)
            throw out_of_range("Index out of range");
        return arr[i];
    }

    const T& operator[](int i) const {
        if (i < 0 || i >= size)
            throw out_of_range("Index out of range");
        return arr[i];
    }

    int Size() const { return size; }
    int Capacity() const { return capacity; }
};

/// **********************************************

class Customer {
public:
    string name;
    int id;
    Customer() : name(""), id(0) {}
    Customer(string n, int i) : name(n), id(i) {}
};


int main() {
    MyVector<int> v;
    for (int i = 1; i <= 9; i++) {
        v.push_back(i);
        cout << "size=" << v.Size() << " capacity=" << v.Capacity() << endl;
    }
    // capacity: 2 2 4 4 8 8 8 8 16

    v[0] = 100;                       // modify through operator[]
    cout << v[0] << endl;

    v.pop_back();
    cout << "after pop: " << v.Size() << endl;   // 8

    v.clear();
    cout << "after clear: size=" << v.Size()
         << " capacity=" << v.Capacity() << endl; // 0 and 16

    /// **********************************************

    MyVector<double> d;
    d.push_back(1.5);
    d.push_back(2.5);
    d.push_back(3.5);
    cout << d[2] << " cap=" << d.Capacity() << endl;      // 3.5 cap=4

    MyVector<Customer> c;
    c.push_back(Customer("Ali", 1));
    c.push_back(Customer("Sara", 2));
    c.push_back(Customer("Omar", 3));
    cout << c[1].name << " cap=" << c.Capacity() << endl; // Sara cap=4

    return 0;
}
