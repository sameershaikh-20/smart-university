#include "sort_search.h"
#include <algorithm>
using namespace std;

// Bubble Sort - O(n^2) time, O(1) space
// How it works:
//   1. Compare adjacent elements
//   2. Swap them if they are in wrong order
//   3. After each pass, the largest unsorted element is at its correct position
//   4. Repeat until no swaps needed
// Why O(n^2): two nested loops - outer loop runs n times, inner runs n-i times
// Stable sort: equal elements maintain their relative order
// Used here: sorting students by attendance (high to low)
void bubbleSort(vector<Student*>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // swap if current has less attendance than next
            // we want descending order (high attendance first)
            if (arr[j]->attendance < arr[j + 1]->attendance) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// Selection Sort - O(n^2) time, O(1) space
// How it works:
//   1. Find the minimum element from unsorted part
//   2. Swap it with the first unsorted element
//   3. Move the boundary of sorted part one step right
//   4. Repeat until all elements are sorted
// Why O(n^2): always does n*(n-1)/2 comparisons regardless of input
// NOT stable: equal elements may change relative order after swap
// Used here: sorting courses by credits (low to high)
void selectionSort(vector<Course*>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j]->credits < arr[minIndex]->credits)
                minIndex = j;
        }
        swap(arr[i], arr[minIndex]);
    }
}

// Insertion Sort - O(n^2) time, O(1) space
// How it works:
//   1. Pick next element from unsorted part (key)
//   2. Compare with elements in sorted part from right to left
//   3. Shift larger elements to the right to make space
//   4. Insert key at correct position
// Like arranging playing cards in your hand
// Best case O(n) when array is already sorted
// Used here: sorting courses by enrolled count (low to high)
void insertionSort(vector<Course*>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        Course* key = arr[i];
        int j = i - 1;
        // shift elements that are greater than key to right
        while (j >= 0 && arr[j]->enrolled > key->enrolled) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Partition - helper for QuickSort
// chooses last element as pivot and places it at correct position
// all smaller elements go left, larger go right
int partition(vector<Student*>& arr, int low, int high, bool descending) {
    double pivot = arr[high]->cgpa;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (descending ? arr[j]->cgpa > pivot : arr[j]->cgpa < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

// Quick Sort - O(n log n) average, O(n^2) worst case, O(1) space
// How it works (Divide and Conquer):
//   1. Pick a pivot element (we use last element)
//   2. Partition: rearrange so elements < pivot go left, > pivot go right
//   3. Pivot is now at its final sorted position
//   4. Recursively sort left and right sub-arrays
// Why O(n log n) avg: each partition splits array in half, log n levels
// Why O(n^2) worst: if pivot is always min/max (already sorted array)
// NOT stable: partitioning may change relative order
// Used here: sorting students by CGPA (high to low)
void quickSort(vector<Student*>& arr, int low, int high, bool descending) {
    if (low < high) {
        int pivotIndex = partition(arr, low, high, descending);
        quickSort(arr, low, pivotIndex - 1, descending);
        quickSort(arr, pivotIndex + 1, high, descending);
    }
}

// Merge - helper for MergeSort
// merges two sorted subarrays into one sorted array
void merge(vector<Student*>& arr, int left, int mid, int right) {
    // create copies of left and right halves
    vector<Student*> leftArr(arr.begin() + left, arr.begin() + mid + 1);
    vector<Student*> rightArr(arr.begin() + mid + 1, arr.begin() + right + 1);

    int i = 0, j = 0, k = left;

    // merge by comparing names alphabetically
    while (i < (int)leftArr.size() && j < (int)rightArr.size()) {
        if (leftArr[i]->name <= rightArr[j]->name)
            arr[k++] = leftArr[i++];
        else
            arr[k++] = rightArr[j++];
    }

    // copy remaining elements from left half
    while (i < (int)leftArr.size())
        arr[k++] = leftArr[i++];

    // copy remaining elements from right half
    while (j < (int)rightArr.size())
        arr[k++] = rightArr[j++];
}

// Merge Sort - O(n log n) time, O(n) space
// How it works (Divide and Conquer):
//   1. Split array into two halves
//   2. Recursively sort each half
//   3. Merge the two sorted halves into one sorted array
// Why O(n log n) always: always splits in half (log n levels), merge takes O(n)
// Stable sort: equal elements maintain their relative order
// Used here: sorting students by name alphabetically
void mergeSort(vector<Student*>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Heapify - helper for HeapSort
// ensures the subtree rooted at index i is a max-heap
void heapify(vector<Student*>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left]->semester > arr[largest]->semester)
        largest = left;

    if (right < n && arr[right]->semester > arr[largest]->semester)
        largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

// Heap Sort - O(n log n) time, O(1) space
// How it works:
//   1. Build a max-heap from the array (all parents >= children)
//   2. The最大 element is at root (index 0)
//   3. Swap root with last element, reduce heap size
//   4. Heapify root to maintain max-heap property
//   5. Repeat until heap size is 1
// Why O(n log n): building heap is O(n), extracting n elements is O(n log n)
// NOT stable: heapify may change relative order
// Used here: sorting students by semester
void heapSort(vector<Student*>& arr) {
    int n = arr.size();

    // build max-heap from the array
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // extract elements from heap one by one
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// Binary Search - O(log n) time, O(1) space
// How it works:
//   1. Compare target with middle element
//   2. If equal, found it!
//   3. If target < middle, search left half
//   4. If target > middle, search right half
//   5. Repeat until found or search space is empty
// IMPORTANT: array MUST be sorted by ID before calling this
// Why O(log n): each step eliminates half the remaining elements
int binarySearch(vector<Student*>& arr, int id) {
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid]->id == id)
            return mid;
        else if (arr[mid]->id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1; // not found
}

// Linear Search - O(n) time, O(1) space
// How it works:
//   1. Check each element from start to end
//   2. Return index when found
//   3. Return -1 if not found
// Simple but slow - checks every element one by one
// Works on unsorted data (unlike binary search)
int linearSearch(vector<Course*>& arr, int id) {
    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i]->id == id)
            return i;
    }
    return -1;
}
