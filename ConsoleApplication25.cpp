// ConsoleApplication25.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
using namespace std;

template <typename T>
class Array {
private:
    T* data;
    int size;  
    int count;  
    int grow;
public:
    Array(int size = 0, int grow = 1) {
        this->size = size;
        this->grow = grow;
        count = 0;
        data = (size > 0) ? new T[size] : nullptr;
    }
    ~Array() {
        delete[] data;
    }
    int GetSize() const {
        return size;
    }
    void SetSize(int newSize, int newGrow = 1) {
        grow = newGrow;
        T* newData = new T[newSize];
        int elementsToCopy = (count < newSize) ? count : newSize;
        for (int i = 0; i < elementsToCopy; i++)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        size = newSize;
        if (count > size)
            count = size;
    }
    //  GetUpperBound
    int GetUpperBound() const {
        return count - 1;
    }
    //  IsEmpty
    bool IsEmpty() const {
        return count == 0;
    }
    //  FreeExtra
    void FreeExtra() {
        if (count < size) {
            T* newData = new T[count];

            for (int i = 0; i < count; i++)
                newData[i] = data[i];

            delete[] data;
            data = newData;
            size = count;
        }
    }
    //  RemoveAll
    void RemoveAll() {
        delete[] data;
        data = nullptr;
        size = 0;
        count = 0;
    }
    //  GetAt
    T GetAt(int index) const {
        if (index >= 0 && index < count)
            return data[index];
        throw out_of_range("Index error");
    }
    //  SetAt
    void SetAt(int index, T value) {
        if (index >= 0 && index < count)
            data[index] = value;
    }
    //  operator[]
    T& operator[](int index) {
        return data[index];
    }
    //  Add
    void Add(T value) {
        if (count >= size) {
            SetSize(size + grow, grow);
        }
        data[count++] = value;
    }
    //  Append
    void Append(const Array<T>& other) {
        for (int i = 0; i < other.count; i++)
            Add(other.data[i]);
    }
    //  operator =
    Array<T>& operator=(const Array<T>& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            count = other.count;
            grow = other.grow;
            data = new T[size];
            for (int i = 0; i < count; i++)
                data[i] = other.data[i];
        }
        return *this;
    }
    //  GetData
    T* GetData() const {
        return data;
    }
    //  InsertAt
    void InsertAt(int index, T value) {
        if (index < 0 || index > count)
            return;
        if (count >= size)
            SetSize(size + grow, grow);
        for (int i = count; i > index; i--)
            data[i] = data[i - 1];
        data[index] = value;
        count++;
    }

    //  RemoveAt
    void RemoveAt(int index) {
        if (index < 0 || index >= count)
            return;
        for (int i = index; i < count - 1; i++)
            data[i] = data[i + 1];
        count--;
    }
    void Print() const {
        for (int i = 0; i < count; i++)
            cout << data[i] << " ";
        cout << endl;
    }
};
int main() {
    Array<int> arr(5, 5);
    arr.Add(10);
    arr.Add(20);
    arr.Add(30);
    arr.Print();
    arr.InsertAt(1, 15);
    arr.Print();
    arr.RemoveAt(2);
    arr.Print();
    cout << "Size: " << arr.GetSize() << endl;
    cout << "UpperBound: " << arr.GetUpperBound() << endl;
    Array<int> arr2;
    arr2.Add(100);
    arr2.Add(200);
    arr.Append(arr2);
    arr.Print();
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
