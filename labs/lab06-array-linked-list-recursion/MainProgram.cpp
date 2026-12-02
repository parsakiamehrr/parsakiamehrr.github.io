/************************************************************
 CMP2003 - Data Structures
 LAB 6 - Array-Based Linked List + Recursion
 ------------------------------------------------------------
 THIS IS THE ONLY FILE YOU EDIT AND SUBMIT.

 Build & run:
     make run

 or:
     g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main
************************************************************/

#include <iostream>
#include <string>
#include <cassert>
#include <stdexcept>

using namespace std;

// ##########################################################
// PART 1 - ARRAY-BASED LINKED LIST
// ##########################################################

template <class Type>
struct cellType {
    Type info;
    int next;
};

template <class Type>
class arrayLinkedList {
public:
    arrayLinkedList(int capacity = 100);
    ~arrayLinkedList();

    arrayLinkedList(const arrayLinkedList&) = delete;
    arrayLinkedList& operator=(const arrayLinkedList&) = delete;

    // Given functions
    bool isEmptyList() const;
    bool isFullList() const;
    int length() const;
    void print() const;
    void printCells() const;
    void reversePrint() const;

    // Part 1 tasks
    int search(const Type& item) const;
    void insertFirst(const Type& newItem);
    void insertLast(const Type& newItem);
    void deleteNode(const Type& item);

protected:
    int getNode();
    void freeNode(int index);

    // Part 2 task
    void reversePrintFrom(int index) const;

    cellType<Type>* cells;
    int capacity;
    int head;
    int freeHead;
    int count;
};

// ==========================================================
// PROVIDED IMPLEMENTATIONS
// ==========================================================

template <class Type>
arrayLinkedList<Type>::arrayLinkedList(int cap) {
    capacity = (cap > 0) ? cap : 100;

    cells = new cellType<Type>[capacity]();

    for (int i = 0; i < capacity - 1; i++)
        cells[i].next = i + 1;

    cells[capacity - 1].next = -1;

    freeHead = 0;
    head = -1;
    count = 0;
}

template <class Type>
arrayLinkedList<Type>::~arrayLinkedList() {
    delete[] cells;
}

template <class Type>
bool arrayLinkedList<Type>::isEmptyList() const {
    return head == -1;
}

template <class Type>
bool arrayLinkedList<Type>::isFullList() const {
    return freeHead == -1;
}

template <class Type>
int arrayLinkedList<Type>::length() const {
    return count;
}

template <class Type>
void arrayLinkedList<Type>::print() const {
    for (int i = head; i != -1; i = cells[i].next)
        cout << cells[i].info << " ";
}

template <class Type>
void arrayLinkedList<Type>::printCells() const {
    cout << "   head = " << head
         << ", freeHead = " << freeHead
         << ", count = " << count << endl;

    for (int i = 0; i < capacity; i++)
        cout << "   [" << i << "]  info = "
             << cells[i].info
             << "\tnext = " << cells[i].next << endl;
}

template <class Type>
int arrayLinkedList<Type>::getNode() {
    if (freeHead == -1)
        return -1;

    int index = freeHead;

    freeHead = cells[index].next;
    cells[index].next = -1;

    return index;
}

template <class Type>
void arrayLinkedList<Type>::freeNode(int index) {
    cells[index].next = freeHead;
    freeHead = index;
}

template <class Type>
void arrayLinkedList<Type>::reversePrint() const {
    reversePrintFrom(head);
}

// ##########################################################
// PART 1 - YOUR IMPLEMENTATIONS
// ##########################################################

// ==========================================================
// Q1 - search (15 points)
// ==========================================================
// Return the index of the first cell containing item.
// Return -1 if the item is not found.

template <class Type>
int arrayLinkedList<Type>::search(const Type& item) const {

    for (int i = head; i != -1; i = cells[i].next) {

        if (cells[i].info == item) {
            return i;
        }

    }

    return -1;
}

// ==========================================================
// Q2 - insertFirst (15 points)
// ==========================================================
// Insert a new item at the beginning of the list.

template <class Type>
void arrayLinkedList<Type>::insertFirst(const Type& newItem) {

    int i = getNode();

    if (i == -1) {
        cerr << "Cannot insert: list is full." << endl;
        return;
    }

    cells[i].info = newItem;

    cells[i].next = head;

    head = i;

    ++count;
}

// ==========================================================
// Q3 - insertLast (15 points)
// ==========================================================
// Insert a new item at the end of the list.

template <class Type>
void arrayLinkedList<Type>::insertLast(const Type& newItem) {

    int i = getNode();

    if (i == -1) {
        cerr << "Cannot insert: list is full." << endl;
        return;
    }

    cells[i].info = newItem;
    cells[i].next = -1;

    if (head == -1) {

        head = i;

    } else {

        int current = head;

        while (cells[current].next != -1) {
            current = cells[current].next;
        }

        cells[current].next = i;
    }

    ++count;
}

// ==========================================================
// Q4 - deleteNode (15 points)
// ==========================================================
// Delete the first cell containing item.
// Return the removed cell to the free list.

template <class Type>
void arrayLinkedList<Type>::deleteNode(const Type& item) {

    if (head == -1) {
        cerr << "Cannot delete: list is empty." << endl;
        return;
    }

    int prev = -1;
    int current = head;

    while (current != -1 && cells[current].info != item) {

        prev = current;

        current = cells[current].next;
    }

    if (current == -1) {
        cerr << "Cannot delete: item not found." << endl;
        return;
    }

    if (prev == -1) {

        head = cells[current].next;

    } else {

        cells[prev].next = cells[current].next;
    }

    freeNode(current);

    --count;
}

// ##########################################################
// PART 2 - RECURSION
// ##########################################################

// ==========================================================
// R1 - isPalindrome (20 points)
// ==========================================================
// Check whether a string is a palindrome using recursion.
// No loops are used.

bool isPalindrome(const string& s, int left, int right) {

    // Base case
    if (left >= right) {
        return true;
    }

    // Recursive case
    return s[left] == s[right] &&
           isPalindrome(s, left + 1, right - 1);
}

// Given starting function
bool isPalindrome(const string& s) {
    return isPalindrome(s, 0, (int)s.length() - 1);
}

// ==========================================================
// R2 - reversePrintFrom (20 points)
// ==========================================================
// Print the list in reverse order using recursion.
// No loops are used.

template <class Type>
void arrayLinkedList<Type>::reversePrintFrom(int index) const {

    // Base case
    if (index == -1) {
        return;
    }

    // Recursive call
    reversePrintFrom(cells[index].next);

    // Print after recursion
    cout << cells[index].info << " ";
}

// ##########################################################
// MAIN FUNCTION
// ##########################################################

#ifndef AUTOGRADING

int main() {

    cout << "=== Part 1: array-based linked list (capacity 5) ==="
         << endl;

    arrayLinkedList<int> list(5);

    cout << "empty list, every cell is free:" << endl;

    list.printCells();

    // ======================================================
    // Q2 - insertFirst
    // ======================================================

    try {

        list.insertFirst(20);
        list.insertFirst(10);

        cout << "\nQ2 insertFirst 20, 10 : ";

        list.print();

        cout << endl;

    } catch (const exception& e) {

        cout << "\n" << e.what() << endl;
    }

    // ======================================================
    // Q3 - insertLast
    // ======================================================

    try {

        list.insertLast(30);
        list.insertLast(40);

        cout << "Q3 insertLast 30, 40  : ";

        list.print();

        cout << endl;

    } catch (const exception& e) {

        cout << e.what() << endl;
    }

    // ======================================================
    // Q1 - search
    // ======================================================

    try {

        int found = list.search(30);

        int missing = list.search(99);

        cout << "Q1 search(30) = cell " << found
             << ",  search(99) = " << missing
             << "  (-1 = not found)" << endl;

    } catch (const exception& e) {

        cout << e.what() << endl;
    }

    // ======================================================
    // Q4 - deleteNode
    // ======================================================

    try {

        list.deleteNode(20);

        cout << "Q4 deleteNode(20)     : ";

        list.print();

        cout << endl;

        list.insertFirst(5);

        cout << "insertFirst(5)        : ";

        list.print();

        cout << "  <- look: 5 is stored in the cell that 20 used"
             << endl;

    } catch (const exception& e) {

        cout << e.what() << endl;
    }

    cout << "the array now:" << endl;

    list.printCells();

    // ======================================================
    // PART 2 - RECURSION
    // ======================================================

    cout << "\n=== Part 2: recursion ===" << endl;

    // R1 - isPalindrome

    try {

        for (string w : {
            "racecar",
            "abba",
            "a",
            "",
            "abca",
            "recursion"
        }) {

            bool result = isPalindrome(w);

            cout << "R1 isPalindrome(\"" << w << "\") = "
                 << (result ? "true" : "false") << endl;
        }

    } catch (const exception& e) {

        cout << e.what() << endl;
    }

    // R2 - reversePrintFrom

    try {

        cout << "R2 print()        : ";

        list.print();

        cout << "\nR2 reversePrint() : ";

        list.reversePrint();

        cout << endl;

    } catch (const exception& e) {

        cout << e.what() << endl;
    }

    cout << "\n=== DONE ===  (push to GitHub to get your score)"
         << endl;

    return 0;
}

#endif
