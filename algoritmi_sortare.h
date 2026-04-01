#include "stdio.h"
#include "stdlib.h"

void insertionSort(int x[], int n);

void selectionSort(int x[], int n);

void bubbleSort(int x[], int n);

void merge(int arr[], int l, int m, int r);
void mergeSort(int arr[], int l, int r);

int partition(int arr[], int low, int high);
void quickSort(int arr[], int low, int high);

void heapify(int x[], int n, int i);
void heapSort(int x[], int n);

void swap(int *x, int *y);
