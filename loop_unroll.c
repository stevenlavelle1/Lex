#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define SIZE 1000000

long long sum_regular(int arr[], int size) {
    long long sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}
//proccesses more iterations per loop 
long long sum_unrolled(int arr[], int size) {
    long long sum = 0;
    int i = 0;
    int limit = size - (size % 4);
    for (; i < limit; i += 4) {
        sum += arr[i] 
             + arr[i+1] 
             + arr[i+2] 
             + arr[i+3];
    }

    for (; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

int main(void) {
    int *arr = malloc(sizeof(int) * SIZE);
    if (!arr) {
        perror("malloc");
        return 1;
    }
    for (int i = 0; i < SIZE; i++) {
        arr[i] = 1;
    }

    clock_t start, end;
    double time_regular, time_unrolled;
    long long sum1, sum2;

    // Regular loop
    start = clock();
    sum1 = sum_regular(arr, SIZE);
    end = clock();
    time_regular = (double)(end - start) / CLOCKS_PER_SEC;

    // Unrolled loop
    start = clock();
    sum2 = sum_unrolled(arr, SIZE);
    end = clock();
    time_unrolled = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Regular loop: Sum = %lld\n", sum1);
    printf("Time taken by regular loop: %.6f seconds\n\n", time_regular);

    printf("Unrolled loop: Sum = %lld\n", sum2);
    printf("Time taken by loop unrolling: %.6f seconds\n", time_unrolled);

    free(arr);
    return 0;
}