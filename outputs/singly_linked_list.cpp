#include <iostream>
#include <new>

using ElemType = int;

struct LNode {
    ElemType data;
    LNode* next;
};

using LinkList = LNode*;

bool InitList(LinkList& L) {
    L = new (std::nothrow) LNode{0, nullptr};
    return L != nullptr;
}

bool Empty(LinkList L) {
    return L == nullptr || L->next == nullptr;
}

int Length(LinkList L) {
    if (L == nullptr) {
        return 0;
    }

    int length = 0;
    for (LNode* p = L->next; p != nullptr; p = p->next) {
        ++length;
    }
    return length;
}

bool GetElem(LinkList L, int i, ElemType& e) {
    if (L == nullptr || i < 1) {
        return false;
    }

    LNode* p = L->next;
    int position = 1;

    while (p != nullptr && position < i) {
        p = p->next;
        ++position;
    }

    if (p == nullptr) {
        return false;
    }

    e = p->data;
    return true;
}

int LocateElem(LinkList L, ElemType e) {
    if (L == nullptr) {
        return 0;
    }

    int position = 1;
    for (LNode* p = L->next; p != nullptr; p = p->next) {
        if (p->data == e) {
            return position;
        }
        ++position;
    }

    return 0;
}

bool ListInsert(LinkList L, int i, ElemType e) {
    if (L == nullptr || i < 1) {
        return false;
    }

    LNode* predecessor = L;
    int position = 0;

    while (predecessor != nullptr && position < i - 1) {
        predecessor = predecessor->next;
        ++position;
    }

    if (predecessor == nullptr) {
        return false;
    }

    LNode* newNode =
        new (std::nothrow) LNode{e, predecessor->next};
    if (newNode == nullptr) {
        return false;
    }

    predecessor->next = newNode;
    return true;
}

bool ListDelete(LinkList L, int i, ElemType& e) {
    if (L == nullptr || i < 1) {
        return false;
    }

    LNode* predecessor = L;
    int position = 0;

    while (predecessor != nullptr && position < i - 1) {
        predecessor = predecessor->next;
        ++position;
    }

    if (predecessor == nullptr || predecessor->next == nullptr) {
        return false;
    }

    LNode* deletedNode = predecessor->next;
    predecessor->next = deletedNode->next;
    e = deletedNode->data;
    delete deletedNode;
    return true;
}

void PrintList(LinkList L) {
    if (L == nullptr) {
        std::cout << '\n';
        return;
    }

    for (LNode* p = L->next; p != nullptr; p = p->next) {
        std::cout << p->data << ' ';
    }
    std::cout << '\n';
}

void DestroyList(LinkList& L) {
    while (L != nullptr) {
        LNode* node = L;
        L = L->next;
        delete node;
    }
}

int main() {
    LinkList list = nullptr;
    if (!InitList(list)) {
        std::cerr << "Initialization failed.\n";
        return 1;
    }

    ListInsert(list, 1, 10);
    ListInsert(list, 2, 20);
    ListInsert(list, 2, 15);
    ListInsert(list, 4, 30);

    std::cout << "Singly linked list: ";
    PrintList(list);
    std::cout << "Length: " << Length(list) << '\n';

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
