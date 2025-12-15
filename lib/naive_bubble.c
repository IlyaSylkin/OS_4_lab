#include "contract.h"
#include <stdlib.h>
#include <stddef.h>

// Наивный алгоритм
static int is_prime_naive(int n) {
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int PrimeCount(int A, int B) {
    if (A > B) {
        int temp = A;
        A = B;
        B = temp;
    }
    
    int count = 0;
    for (int i = A; i <= B; i++) {
        if (is_prime_naive(i)) {
            count++;
        }
    }
    return count;
}

// Пузырьковая сортировка
int* Sort(int* array) {
    int size = 0;
    while (array[size] != 0) {
        size++;
    }
    
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    
    return array;
}