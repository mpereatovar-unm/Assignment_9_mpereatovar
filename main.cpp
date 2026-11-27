#include <iostream>  // For cout and endl
using namespace std;

// Template class that manages a dynamically allocated array of any numeric type
template <typename T>
class GenericArray {
private:
    T *data;     // Pointer to the dynamic array
    int length;  // Number of elements currently stored

public:
    // Default constructor: starts with an empty array
    GenericArray() : data(nullptr), length(0) {}

    // Copy constructor: makes a new array with the same elements (deep copy)
    GenericArray(const GenericArray& other) : data(nullptr), length(other.length) {
        if (length > 0) {
            data = new T[length];
            for (int i = 0; i < length; i++) data[i] = other.data[i];
        }
    }

    // Copy assignment: replaces this array's contents with a copy of the other's
    GenericArray& operator=(const GenericArray& other) {
        if (this != &other) {
            delete[] data;
            length = other.length;
            data = nullptr;
            if (length > 0) {
                data = new T[length];
                for (int i = 0; i < length; i++) data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Destructor: frees the array
    ~GenericArray() { delete[] data; }

    // Adds an element to the end: allocate a bigger array, copy, delete the old one
    void addElement(T param) {
        T *newData = new T[length + 1];
        for (int i = 0; i < length; i++) newData[i] = data[i];
        newData[length] = param;
        delete[] data;
        data = newData;
        length++;
    }

    // Returns the value at the given index (prints an error if out of range)
    T at(int param) const {
        if (param < 0 || param >= length) {
            cout << "Error: index " << param << " is out of bounds" << endl;
            return T();
        }
        return data[param];
    }

    // Returns the number of elements
    int size() const { return length; }

    // Returns the sum of all elements
    T sum() const {
        T total = T();
        for (int i = 0; i < length; i++) total += data[i];
        return total;
    }

    // Returns the largest element
    T max() const {
        if (length == 0) {
            cout << "Error: array is empty" << endl;
            return T();
        }
        T result = data[0];
        for (int i = 1; i < length; i++) {
            if (data[i] > result) result = data[i];
        }
        return result;
    }

    // Returns the smallest element
    T min() const {
        if (length == 0) {
            cout << "Error: array is empty" << endl;
            return T();
        }
        T result = data[0];
        for (int i = 1; i < length; i++) {
            if (data[i] < result) result = data[i];
        }
        return result;
    }

    // Returns a NEW array holding elements begin through end (inclusive).
    // Returns nullptr if the bounds are invalid.
    // The caller must delete[] the returned array.
    T* slice(int begin, int end) const {
        if (begin < 0 || end >= length || begin > end) {
            cout << "Error: invalid slice bounds (" << begin << ", " << end << ")" << endl;
            return nullptr;
        }
        int sliceLength = end - begin + 1;
        T *result = new T[sliceLength];
        for (int i = 0; i < sliceLength; i++) result[i] = data[begin + i];
        return result;
    }
};

int main() {

    // ----- Integer array -----
    GenericArray<int> int_array;
    for (int i = 1; i <= 12; i++) {
        int_array.addElement(i * 10);  // 10, 20, ..., 120
    }

    cout << "size of array is " << int_array.size() << endl;
    cout << "sum of the array is " << int_array.sum() << endl;
    cout << "maximum and minimum of array is " << int_array.max() << "\t" << int_array.min() << endl;
    cout << "element at index 3 is " << int_array.at(3) << endl;

    // Slice indices 5 through 10 (6 elements)
    int *sliced_array = int_array.slice(5, 10);
    if (sliced_array != nullptr) {
        cout << "slice(5, 10): ";
        for (int i = 0; i < 10 - 5 + 1; i++) {
            cout << sliced_array[i] << " ";
        }
        cout << endl;
        delete[] sliced_array;  // slice returns a new array, so we free it
    }

    // Bounds checking
    int *bad_slice = int_array.slice(5, 20);
    if (bad_slice == nullptr) {
        cout << "slice(5, 20) was rejected" << endl;
    }
    cout << endl;

    // ----- Double array (shows the template works for other types) -----
    GenericArray<double> double_array;
    double_array.addElement(1.5);
    double_array.addElement(-2.25);
    double_array.addElement(4.0);

    cout << "double array size is " << double_array.size() << endl;
    cout << "double array sum is " << double_array.sum() << endl;
    cout << "double array max and min are " << double_array.max() << "\t" << double_array.min() << endl;

    return 0;
}