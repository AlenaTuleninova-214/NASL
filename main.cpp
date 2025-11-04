#include <iostream>
#include <locale>
#include <algorithm> 

using namespace std;

class Array {
private:
    int* data;
    int size;

public:
    Array(int arraySize) {
        size = arraySize;
        data = new int[size];
        for (int i = 0; i < size; i += 1) {
            data[i] = 0;
        }
    }

    Array(const Array& other) {
        size = other.size;
        data = new int[size];
        for (int i = 0; i < size; i += 1) {
            data[i] = other.data[i];
        }
    }

    ~Array() {
        delete[] data;
    }

    void print() const {
        cout << "Массив: ";
        for (int i = 0; i < size; i += 1) {
            cout << data[i];
            if (i < size - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }

    void setValue(int index, int value) {
        if (value >= -100 && value <= 100 && index < size) {
            data[index] = value;
        }
    }

    int getValue(int index) const {
        if (index < size) {
            return data[index];
        }
        return 0;
    }

    void to_the_end(int value) {
        if (value < -100 || value > 100) {
            return;
        }

        int* newData = new int[size + 1];
        for (int i = 0; i < size; i += 1) {
            newData[i] = data[i];
        }
        newData[size] = value;
        delete[] data;
        data = newData;
        size += 1;
    }

    Array& add(const Array& other) {
        int minSize = size;
        if (other.size < minSize) {
            minSize = other.size;
        }
        for (int i = 0; i < minSize; i += 1) {
            data[i] += other.data[i];
        }
        return *this;
    }

    Array& subtract(const Array& other) {
        int minSize = (size < other.size) ? size : other.size;
        for (int i = 0; i < minSize; i += 1) {
            data[i] -= other.data[i];
        }
        return *this;
    }

    int getSize() const {
        return size;
    }
};

class ExtArray : public Array {
public:
    ExtArray(int arraySize) : Array(arraySize) {}
    ExtArray(const Array& other) : Array(other) {}

    double Average() const {
        if (getSize() == 0) return 0.0;

        double sum = 0.0;
        for (int i = 0; i < getSize(); i += 1) {
            sum += getValue(i);
        }
        return sum / getSize();
    }

    double Median() const {
        int size = getSize();
        if (size == 0) return 0.0;

        int* temp = new int[size];
        for (int i = 0; i < size; i += 1) {
            temp[i] = getValue(i);
        }

        sort(temp, temp + size);

        double median;
        if (size % 2 == 0) {
            median = (temp[size / 2 - 1] + temp[size / 2]) / 2.0;
        }
        else {
            median = temp[size / 2];
        }

        delete[] temp;
        return median;
    }

    int Min() const {
        if (getSize() == 0) return 0;

        int minVal = getValue(0);
        for (int i = 1; i < getSize(); i += 1) {
            if (getValue(i) < minVal) {
                minVal = getValue(i);
            }
        }
        return minVal;
    }

    int Max() const {
        if (getSize() == 0) return 0;

        int maxVal = getValue(0);
        for (int i = 1; i < getSize(); i += 1) {
            if (getValue(i) > maxVal) {
                maxVal = getValue(i);
            }
        }
        return maxVal;
    }
};

int main() {
    ExtArray arr(5);

    setlocale(LC_ALL, "RU");

    arr.setValue(0, 3);
    arr.setValue(1, 1);
    arr.setValue(2, 4);
    arr.setValue(3, 2);
    arr.setValue(4, 5);

    arr.print();

    cout << "Среднее значение: " << arr.Average() << endl;
    cout << "Медианное значение: " << arr.Median() << endl;
    cout << "Наименьший элемент: " << arr.Min() << endl;
    cout << "Наибольший элемент: " << arr.Max() << endl;

    return 0;
}