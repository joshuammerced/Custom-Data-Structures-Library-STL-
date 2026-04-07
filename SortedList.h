#ifndef SORTED_LIST_H
#define SORTED_LIST_H

#include <ArrayList.h>

template <typename T> class SortedList : public ArrayList<T> {
    void append(T value) {}
    void prepend(T value) {}
public:
    void insert(T value) {
        // Your code goes here...
        ArrayList<T>::append(value);
        int curr = this->count - 1;

        while (curr > 0 && this->data[curr - 1] > this->data[curr]) {
            T temp = this->data[curr];
            this->data[curr] = this->data[curr - 1];
            this->data[curr - 1] = temp;
            curr--;
        }
    }

    bool search(T value) const {
        // Your code goes here...
        int left = 0;
        int right = this->count - 1;

        while (left <= right) {
            int mid = (left + right) / 2;

            if (this->data[mid] == value) {
                return true;
            } else {
                if (this->data[mid] > value) {
                    right = mid - 1;
                } else {
                    left = mid + 1;
                }
            }
        }
        return false;
    }

    void merge(const SortedList<T> &other) {
        // Your code goes here...
        int ours = 0;
        int theirs = 0;

        int newCount = this->count + other.count;

        int newCap = 1;
        while (newCap < newCount) {
            newCap *= 2;
        }

        T *t = new T[newCap];
        int curr = 0;

        while (ours < (this->count) && theirs < (other.count)) {
            if (this->data[ours] < other.data[theirs]) {
                t[curr] = this->data[ours];
                ours++;
            } else {
                t[curr] = other.data[theirs];
                theirs++;
            }
            curr++;
        }

        if (ours < (this->count)) {
            // We have more elements to put
            for (int i = ours; i < this->count; i++) {
                t[curr] = this->data[i];
                curr++;
            }
        } else {
            // They have more
            for (int i = theirs; i < other.count; i++) {
                t[curr] = other.data[i];
                curr++;
            }
        }

        delete[] this->data;
        this->data = t;

        this->count = newCount;
        this->capacity = newCap;
    }

    T findMin() const {
        return this->data[0];
    }

    // Friendship declaration for unit testing (we want access to everything
    // when testing).
    friend struct TestSortedList;
};

#endif