#ifndef SORT_SEARCH_H
#define SORT_SEARCH_H

#include <vector>
#include "structures.h"
using namespace std;

// Sorting algorithms for students and courses
// each one sorts by a different field to show how they work

// sorts students by attendance % (high to low) - O(n^2)
void bubbleSort(vector<Student*>& arr);

// sorts courses by credits (low to high) - O(n^2)
void selectionSort(vector<Course*>& arr);

// sorts courses by enrolled count (low to high) - O(n^2)
void insertionSort(vector<Course*>& arr);

// helper for quickSort - partitions array around a pivot
int partition(vector<Student*>& arr, int low, int high, bool descending);

// sorts students by CGPA - O(n log n)
void quickSort(vector<Student*>& arr, int low, int high, bool descending = true);

// helper for mergeSort - merges two sorted halves
void merge(vector<Student*>& arr, int left, int mid, int right);

// sorts students by name alphabetically - O(n log n)
void mergeSort(vector<Student*>& arr, int left, int right);

// helper for heapSort - maintains max-heap property
void heapify(vector<Student*>& arr, int n, int i);

// sorts students by semester - O(n log n)
void heapSort(vector<Student*>& arr);

// search for a student by ID in a sorted array - O(log n)
int binarySearch(vector<Student*>& arr, int id);

// search for a course by ID - O(n)
int linearSearch(vector<Course*>& arr, int id);

#endif
