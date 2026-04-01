#include "algoritmi_sortare.h"

void swap(int *x, int *y)
{
    int aux = *x;
    *x = *y;
    *y = aux;
}

void insertionSort(int x[], int n) {

    for (int i = 1; i < n; i++) {
        int aux = x[i];
        int j = i - 1;

        while (j >= 0 && aux < x[j]) {
            x[j + 1] = x[j];
            j--;
        }

        x[j+1] = aux;
    }

}

void selectionSort(int x[], int n) {

    for (int i = 0; i < n - 1; i++) {

        int min_idx = i;

        // to find the actual minimum
        for (int j = i + 1; j < n; j++) {
            if (x[j] < x[min_idx]) {

                // Update min_idx if a smaller element is found
                min_idx = j;
            }
        }

        // Move minimum element to its correct position
        swap(&x[i],&x[min_idx]);
    }
}

void bubbleSort(int x[], int n){

    int i, j;
    int swapped;
    for (i = 0; i <= n - 2; i++) {
        swapped = 0;
        for (j = 0; j <= n - i - 2; j++) {
            if (x[j] > x[j + 1]) {
                swap(&x[j], &x[j + 1]);
                swapped = 1;
            }
        }

        // Dacă NU s-a făcut nicio schimbare, lista e gata sortată
        if (swapped == 0)
            break;
    }
}

void merge(int arr[], int l, int m, int r){

    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    int L[n1], R[n2];

    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0;
    j = 0;
    k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// l is for left index and r is right index of the
// sub-array of arr to be sorted
void mergeSort(int arr[], int l, int r){

    if (l < r) {
        int m = l + (r - l) / 2;

        // Sort first and second halves
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);

        merge(arr, l, m, r);
    }
}

int partition(int arr[], int low, int high) {

    // Alege ultimul element ca pivot
    int pivot = arr[high];

    // Index of smaller element
    int i = low - 1;

    // Traverse arr[low..high] and move all smaller elements to the left side.
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    // Move pivot after smaller elements
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {

    if (low < high) {

        // pi is the partition return index of pivot
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void heapify(int x[], int n, int i){

    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && x[l] > x[largest])
        largest = l;

    if (r < n && x[r] > x[largest])
        largest = r;

    if (largest != i) {
        int temp = x[i];
        x[i] = x[largest];
        x[largest] = temp;

        heapify(x, n, largest);
    }
}

void heapSort(int x[], int n){

    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(x, n, i);

    for (int i = n - 1; i > 0; i--) {

        // Move current root to end
        swap(&x[0],&x[i]);

        heapify(x, i, 0);
    }
}
