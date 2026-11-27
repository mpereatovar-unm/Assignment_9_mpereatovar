/*Sources: https://www.w3schools.com/cpp/cpp_templates.asp, https://en.cppreference.com/cpp/language/new,
https://cplusplus.com/reference/vector/vector/
AI assistance: ChatGPT, claude AI
*/

#include <iostream>
using namespace std;

// T allows me to use different number types with the same class
template <typename T>
class GenericArray {
private:
    T* data;
    int length;

public:
    // Start with an empty array
    GenericArray() {
        data = nullptr;
        length = 0;
    }

    // Making a separate copy so objects don't share memory
    GenericArray(const GenericArray& other) {
        length = other.length;
        data = new T[length];

        for (int i = 0; i < length; i++) {
            data[i] = other.data[i];
        }
    }

    // Copy values from another array into this one
    GenericArray& operator=(const GenericArray& other) {
        if (this != &other) {
            T* copy = new T[other.length];

            for (int i = 0; i < other.length; i++) {
                copy[i] = other.data[i];
            }

            delete[] data;
            data = copy;
            length = other.length;
        }
        return *this;
    }

    // Free the memory when the object is no longer needed
    ~GenericArray() {
        delete[] data;
    }

    // Make a bigger array to add another number
    void addElement(T number) {
        T* bigger = new T[length + 1];

        // Keeping the old values before adding the new one
        for (int i = 0; i < length; i++) {
            bigger[i] = data[i];
        }

        bigger[length] = number;

        // Replaceing the old array with the bigger one
        delete[] data;
        data = bigger;
        length++;
    }

    // Get a number from a specific index starting at 0
    T at(int index) const {
        if (index < 0 || index >= length) {
            cout << "Error: Invalid index" << endl;
            return T();
        }
        return data[index];
    }

    // Keep track of how many numbers are stored
    int size() const {
        return length;
    }

    T sum() const {
        T total = 0;

        for (int i = 0; i < length; i++) {
            total += data[i];
        }
        return total;
    }

    // Find the largest value
    T max() const {
        if (length == 0) {
            cout << "Error: Array is empty" << endl;
            return T();
        }

        T largest = data[0];

        for (int i = 1; i < length; i++) {
            if (data[i] > largest) {
                largest = data[i];
            }
        }
        return largest;
    }

    // Find the smallest value
    T min() const {
        if (length == 0) {
            cout << "Error: Array is empty" << endl;
            return T();
        }

        T smallest = data[0];

        for (int i = 1; i < length; i++) {
            if (data[i] < smallest) {
                smallest = data[i];
            }
        }
        return smallest;
    }

    // Take part of the array and make a new copy
        T* slice(int begin, int end) const {

        // Check the positions before copying
        if (begin < 1 || end > length || begin > end) {
            cout << "Error: Invalid slice" << endl;
            return nullptr;
        }

        int n = end - begin + 1;
        T* piece = new T[n];

            for (int i = 0; i < n; i++) {
            piece[i] = data[begin - 1 + i];
        }

        return piece;
    }
};

int main() {

    // Test the class using integers
    GenericArray<int> numbers;

    // Add numbers from 10 to 120
    for (int i = 1; i <= 12; i++) {
        numbers.addElement(i * 10);
    }

    // Check the basic functions
    cout << "Size: " << numbers.size() << endl;
    cout << "At index 3: " << numbers.at(3) << endl;
    cout << "Sum: " << numbers.sum() << endl;
    cout << "Max: " << numbers.max() << endl;
    cout << "Min: " << numbers.min() << endl;

    // Test slice using positions 5 through 10
    int* part = numbers.slice(5, 10);

    if (part != nullptr) {
        cout << "Slice (5 to 10): ";

        for (int i = 0; i < 6; i++) {
            cout << part[i] << " ";
        }
        cout << endl;

        // The slice has its own memory
        delete[] part;
    }

    // Test the exact example from the assignment
    GenericArray<int> example;

    example.addElement(0);
    example.addElement(2);
    example.addElement(4);
    example.addElement(6);
    example.addElement(8);

    int* sliced = example.slice(2, 4);

    if (sliced != nullptr) {
        cout << "Professor example slice (2, 4): ";

        for (int i = 0; i < 3; i++) {
            cout << sliced[i] << " ";
        }
        cout << endl;

        delete[] sliced;
    }

    // Testing if the template also works with decimal numbers
    GenericArray<double> decimals;

    decimals.addElement(1.5);
    decimals.addElement(-2.25);
    decimals.addElement(4.0);

    cout << "Double sum: " << decimals.sum() << endl;

    //An invalid slice is rejected
    int* bad = numbers.slice(5, 20);

    if (bad == nullptr) {
        cout << "The invalid slice was rejected" << endl;
    }

    delete[] bad;

    return 0;
}

/*
Personal Notes for this assignment:

A class called GenericArray allows me to use the same class with
different types of numbers, like int, float, and double,
without having to write separate classes.

The array starts empty, and every time I add a number, the
program creates a bigger array, copies the old values, and
deletes the previous array. This is how It manages the memory
using new and delete[].

It also adds functions to access a number at a specific index,
check the size of the array, add all the values, and find the
largest and smallest numbers.

Important: The slice() function allows me to select part of the array
and make a separate copy. It uses positions starting at 1. 
It also check the positions to prevent going outside the array.

The copy constructor and assignment operator allow to
copy arrays without having two objects share the same memory.
The destructor frees the memory when the object is destroyed.

In the main() function, It tests the class using integers and
decimal numbers. It also test the slice function with valid
and invalid positions to make sure its working correctly.
*/