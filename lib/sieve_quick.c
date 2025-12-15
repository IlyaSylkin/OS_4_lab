#include "contract.h"
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

// PrimeCount - Эратосфена
int PrimeCount(int A, int B) {
    if (A > B) {
        int temp = A;
        A = B;
        B = temp;
    }
    if (B < 2) return 0;
    if (A < 2) A = 2;

    char* sieve = (char*)malloc((B + 1) * sizeof(char));
    if (!sieve) return -1;
    
    memset(sieve, 1, B + 1);
    sieve[0] = sieve[1] = 0;
    
    for (int i = 2; i * i <= B; i++) {
        if (sieve[i]) {
            for (int j = i * i; j <= B; j += i) {
                sieve[j] = 0;
            }
        }
    }
    
    int count = 0;
    for (int i = A; i <= B; i++) {
        if (sieve[i]) {
            count++;
        }
    }
    
    free(sieve);
    return count;
}

//функции для быстрой сортировки
static void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static int partition(int* arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

static void quick_sort(int* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

// Сортировка Хоара
int* Sort(int* array) {
    int size = 0;
    while (array[size] != 0) {
        size++;
    }
    
    quick_sort(array, 0, size - 1);
    return array;
}