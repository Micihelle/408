#include <iostream>
#include <new>

using ElemType = int;

struct SeqList {
    ElemType* data = nullptr;
    int length = 0;
    int capacity = 0;
};

bool InitList(SeqList& L, int initialCapacity = 8) {
    if (initialCapacity <= 0) {
        return false;
    }

    L.data = new (std::nothrow) ElemType[initialCapacity];
    if (L.data == nullptr) {
        return false;
    }

    L.length = 0;
    L.capacity = initialCapacity;
    return true;
}

bool EnsureCapacity(SeqList& L, int requiredCapacity) {
    if (requiredCapacity <= L.capacity) {
        return true;
    }

    int newCapacity = (L.capacity == 0 ? 1 : L.capacity * 2);
    while (newCapacity < requiredCapacity) {
        newCapacity *= 2;
    }

    ElemType* newData =
        new (std::nothrow) ElemType[newCapacity];
    if (newData == nullptr) {
        return false;
    }

    for (int i = 0; i < L.length; ++i) {
        newData[i] = L.data[i];
    }

    delete[] L.data;
    L.data = newData;
    L.capacity = newCapacity;
    return true;
}

int Length(const SeqList& L) {
    return L.length;
}

bool Empty(const SeqList& L) {
    return L.length == 0;
}

bool GetElem(const SeqList& L, int i, ElemType& e) {
    if (i < 1 || i > L.length) {
        return false;
    }

    e = L.data[i - 1];
    return true;
}

int LocateElem(const SeqList& L, ElemType e) {
    for (int index = 0; index < L.length; ++index) {
        if (L.data[index] == e) {
            return index + 1;
        }
    }
    return 0;
}

bool ListInsert(SeqList& L, int i, ElemType e) {
    if (i < 1 || i > L.length + 1) {
        return false;
    }

    if (!EnsureCapacity(L, L.length + 1)) {
        return false;
    }

    for (int index = L.length; index >= i; --index) {
        L.data[index] = L.data[index - 1];
    }

    L.data[i - 1] = e;
    ++L.length;
    return true;
}

bool ListDelete(SeqList& L, int i, ElemType& e) {
    if (i < 1 || i > L.length) {
        return false;
    }

    e = L.data[i - 1];

    for (int index = i; index < L.length; ++index) {
        L.data[index - 1] = L.data[index];
    }

    --L.length;
    return true;
}

void PrintList(const SeqList& L) {
    for (int i = 0; i < L.length; ++i) {
        std::cout << L.data[i] << ' ';
    }
    std::cout << '\n';
}

void DestroyList(SeqList& L) {
    delete[] L.data;
    L.data = nullptr;
    L.length = 0;
    L.capacity = 0;
}

int main() {
    SeqList list;
    if (!InitList(list, 2)) {
        std::cerr << "Initialization failed.\n";
        return 1;
    }

    ListInsert(list, 1, 10);
    ListInsert(list, 2, 20);
    ListInsert(list, 2, 15);
    ListInsert(list, 4, 30);

    std::cout << "Sequence list: ";
    PrintList(list);
    std::cout << "Length: " << Length(list)
              << ", capacity: " << list.capacity << '\n';

    ElemType value = 0;
    if (GetElem(list, 3, value)) {
        std::cout << "Element at position 3: " << value << '\n';
    }

    std::cout << "Position of 20: " << LocateElem(list, 20) << '\n';

    if (ListDelete(list, 2, value)) {
        std::cout << "Deleted element: " << value << '\n';
    }

    std::cout << "After deletion: ";
    PrintList(list);

    DestroyList(list);
    return 0;
}
