
/************************************************************
 CMP2003 - Data Structures
 LAB 9 - Sorting
 Completed Solution
************************************************************/

#include <iostream>
#include <string>
#include <stdexcept>
#include <chrono>

using namespace std;

// ==========================================================
// GIVEN HELPERS
// ==========================================================

// Swap two elements in the array.
void swapItems(int list[], int i, int j) {
    int temp = list[i];
    list[i] = list[j];
    list[j] = temp;
}

// Print all elements of the array.
void printList(const int list[], int length) {
    cout << "{";

    for (int i = 0; i < length; i++) {
        if (i > 0)
            cout << ", ";

        cout << list[i];
    }

    cout << "}" << endl;
}

// ==========================================================
// Q1 - SELECTION SORT (20 POINTS)
// ==========================================================
// Best:  O(n^2)
// Worst: O(n^2)
// Extra space: O(1)

void selectionSort(int list[], int length) {

    // Perform length - 1 passes.
    for (int i = 0; i < length - 1; i++) {

        // Assume the first unsorted element is the smallest.
        int smallest = i;

        // Search the remaining unsorted elements.
        for (int j = i + 1; j < length; j++) {

            // Update the index of the smallest element.
            if (list[j] < list[smallest]) {
                smallest = j;
            }
        }

        // Move the smallest element to the correct position.
        swapItems(list, i, smallest);
    }
}

// ==========================================================
// Q2 - INSERTION SORT (20 POINTS)
// ==========================================================
// Best:  O(n)
// Worst: O(n^2)
// Extra space: O(1)

void insertionSort(int list[], int length) {

    // The first element is already considered sorted.
    for (int i = 1; i < length; i++) {

        // Save the element that we want to insert.
        int key = list[i];

        // Start checking from the previous element.
        int j = i - 1;

        // Shift larger elements one position to the right.
        // Check j >= 0 before accessing list[j].
        while (j >= 0 && list[j] > key) {

            list[j + 1] = list[j];
            j--;
        }

        // Insert the key into the correct position.
        list[j + 1] = key;
    }
}

// ==========================================================
// Q3 - MERGE (30 POINTS)
// ==========================================================
// Time complexity: O(n)
// Extra space: O(n)

void merge(int list[], int first, int mid, int last) {

    // Calculate the size of the temporary array.
    int size = last - first + 1;

    // Allocate temporary memory.
    int* temp = new int[size];

    // Index of the current element in the left half.
    int i = first;

    // Index of the current element in the right half.
    int j = mid + 1;

    // Index of the next available position in temp.
    int k = 0;

    // Compare elements while both halves contain items.
    while (i <= mid && j <= last) {

        if (list[i] <= list[j]) {

            temp[k] = list[i];
            i++;
        }
        else {

            temp[k] = list[j];
            j++;
        }

        k++;
    }

    // Copy any remaining elements from the left half.
    while (i <= mid) {

        temp[k] = list[i];
        i++;
        k++;
    }

    // Copy any remaining elements from the right half.
    while (j <= last) {

        temp[k] = list[j];
        j++;
        k++;
    }

    // Copy the sorted elements back to the original array.
    // Use first + k to avoid modifying other positions.
    for (k = 0; k < size; k++) {

        list[first + k] = temp[k];
    }

    // Free dynamically allocated memory.
    delete[] temp;
}

// ==========================================================
// GIVEN MERGE SORT
// ==========================================================
// Best, average and worst: O(n log n)

void mergeSort(int list[], int first, int last) {

    // Base case: zero or one element.
    if (first >= last)
        return;

    // Find the middle index.
    int mid = (first + last) / 2;

    // Sort the left half.
    mergeSort(list, first, mid);

    // Sort the right half.
    mergeSort(list, mid + 1, last);

    // Combine the sorted halves.
    merge(list, first, mid, last);
}

// Overloaded function for sorting the complete array.
void mergeSort(int list[], int length) {

    mergeSort(list, 0, length - 1);
}

// ==========================================================
// Q4 - PARTITION (30 POINTS)
// ==========================================================
// Time complexity: O(n)
// Extra space: O(1)

int partition(int list[], int first, int last) {

    // Select the last element as the pivot.
    int pivot = list[last];

    // Initially, the smaller-elements zone is empty.
    int i = first - 1;

    // Examine all elements except the pivot.
    for (int j = first; j < last; j++) {

        // Move elements smaller than or equal to the pivot
        // into the left part of the array.
        if (list[j] <= pivot) {

            i++;
            swapItems(list, i, j);
        }
    }

    // Move the pivot into its final position.
    swapItems(list, i + 1, last);

    // Return the final index of the pivot.
    return i + 1;
}

// ==========================================================
// GIVEN QUICK SORT
// ==========================================================
// Best:    O(n log n)
// Average: O(n log n)
// Worst:   O(n^2)

void quickSort(int list[], int first, int last) {

    // Base case: zero or one element.
    if (first >= last)
        return;

    // Partition and find the final pivot position.
    int p = partition(list, first, last);

    // Recursively sort the left part.
    quickSort(list, first, p - 1);

    // Recursively sort the right part.
    quickSort(list, p + 1, last);
}

// Overloaded function for sorting the complete array.
void quickSort(int list[], int length) {

    quickSort(list, 0, length - 1);
}

// ==========================================================
// TESTING AND MAIN PROGRAM
// ==========================================================

#ifndef AUTOGRADING

// Fill the array with pseudo-random numbers.
static void fillRandom(
    int list[], int length, unsigned seed
) {
    for (int i = 0; i < length; i++) {

        seed = seed * 1103515245u + 12345u;

        list[i] = (int)((seed / 65536u) % 100000u);
    }
}

// Check whether an array is correctly sorted.
static bool isSorted(const int list[], int length) {

    for (int i = 1; i < length; i++) {

        if (list[i - 1] > list[i])
            return false;
    }

    return true;
}

// Demonstrate a sorting algorithm on a small array.
static void demo(
    const char* name,
    void (*sortFunction)(int[], int)
) {
    int list[] = {29, 10, 14, 37, 13, 5, 22, 10};
    const int n = 8;

    cout << name << endl;

    cout << "  before: ";
    printList(list, n);

    try {

        sortFunction(list, n);

        cout << "  after : ";
        printList(list, n);

    } catch (const exception& e) {

        cout << "  " << e.what() << endl;
    }
}

// Measure sorting time using 20,000 random numbers.
static void timeIt(
    const char* name,
    void (*sortFunction)(int[], int)
) {
    const int N = 20000;

    int* list = new int[N];

    fillRandom(list, N, 2024);

    cout << "  " << name << ": ";

    try {

        // Record the starting time.
        auto start = chrono::steady_clock::now();

        // Execute the sorting algorithm.
        sortFunction(list, N);

        // Record the finishing time.
        auto stop = chrono::steady_clock::now();

        // Convert elapsed time into milliseconds.
        long ms = (long)
            chrono::duration_cast<chrono::milliseconds>(
                stop - start
            ).count();

        cout << ms << " ms   (sorted: "
             << (isSorted(list, N) ? "yes" : "NO")
             << ")" << endl;

    } catch (const exception& e) {

        cout << e.what() << endl;
    }

    delete[] list;
}

// ==========================================================
// MAIN FUNCTION
// ==========================================================

int main() {

    // ------------------------------------------------------
    // Q1 AND Q2: SELECTION AND INSERTION SORT
    // ------------------------------------------------------

    cout << "=== Q1-Q2: simple sorts on a small list ==="
         << endl;

    demo("selectionSort", selectionSort);
    demo("insertionSort", insertionSort);

    // ------------------------------------------------------
    // Q3: MERGE AND MERGE SORT
    // ------------------------------------------------------

    cout << "\n=== Q3: merge two sorted halves ==="
         << endl;

    try {

        int a[] = {2, 8, 15, 3, 9, 20};

        cout << "before (halves {2, 8, 15} and {3, 9, 20}): ";
        printList(a, 6);

        merge(a, 0, 2, 5);

        cout << "after merge(a, 0, 2, 5)                  : ";
        printList(a, 6);

        int b[] = {29, 10, 14, 37, 13, 5, 22, 10};

        mergeSort(b, 8);

        cout << "mergeSort of {29, 10, 14, 37, 13, 5, 22, 10}: ";
        printList(b, 8);

    } catch (const exception& e) {

        cout << e.what() << endl;
    }

    // ------------------------------------------------------
    // Q4: PARTITION AND QUICK SORT
    // ------------------------------------------------------

    cout << "\n=== Q4: partition around the last item ==="
         << endl;

    try {

        int p[] = {8, 3, 9, 1, 7, 5};

        cout << "before (pivot = 5): ";
        printList(p, 6);

        int where = partition(p, 0, 5);

        cout << "after partition   : ";
        printList(p, 6);

        cout << "the pivot is at index "
             << where << endl;

        int q[] = {29, 10, 14, 37, 13, 5, 22, 10};

        quickSort(q, 8);

        cout << "quickSort of {29, 10, 14, 37, 13, 5, 22, 10}: ";
        printList(q, 8);

    } catch (const exception& e) {

        cout << e.what() << endl;
    }

    // ------------------------------------------------------
    // PERFORMANCE COMPARISON
    // ------------------------------------------------------

    cout << "\n=== Speed: 20000 random numbers "
         << "(your times will differ) ===" << endl;

    timeIt("selectionSort", selectionSort);
    timeIt("insertionSort", insertionSort);
    timeIt("mergeSort    ", mergeSort);
    timeIt("quickSort    ", quickSort);

    cout << "\n=== DONE ===  "
         << "(push to GitHub to see your score)" << endl;

    return 0;
}

#endif
