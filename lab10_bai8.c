#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

void swap(uint64_t *a, uint64_t *b) {
    uint64_t t = *a;
    *a = *b;
    *b = t;
}

void heapifyDown(uint64_t a[], int n, int i, long *cmp, long *swp) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && (++(*cmp)) && a[left] > a[largest])
        largest = left;
    if (right < n && (++(*cmp)) && a[right] > a[largest])
        largest = right;
    if (largest != i) {
        swap(&a[i], &a[largest]);
        (*swp)++;
        heapifyDown(a, n, largest, cmp, swp);
    }
}

void buildMaxHeap(uint64_t a[], int n, long *cmp, long *swp) {
    int i;
    for (i = n / 2 - 1; i >= 0; i--)
        heapifyDown(a, n, i, cmp, swp);
}

void heapSort(uint64_t a[], int n, long *cmp, long *swp) {
    buildMaxHeap(a, n, cmp, swp);
    int i;
    for (i = n - 1; i > 0; i--) {
        swap(&a[0], &a[i]);
        (*swp)++;
        heapifyDown(a, i, 0, cmp, swp);
    }
}

void countingSortByDigit(uint64_t a[], int n, int exp10, long *cnt) {
    uint64_t *output = (uint64_t*) malloc(n * sizeof(uint64_t));
    int count[10] = {0};
    int i;

    for (i = 0; i < n; i++) {
        int digit = (a[i] / exp10) % 10;
        count[digit]++;
        (*cnt)++;
    }

    for (i = 1; i < 10; i++)
        count[i] += count[i - 1];

    for (i = n - 1; i >= 0; i--) {
        int digit = (a[i] / exp10) % 10;
        output[count[digit] - 1] = a[i];
        count[digit]--;
    }

    for (i = 0; i < n; i++)
        a[i] = output[i];

    free(output);
}

int getMaxDigitCount(uint64_t a[], int n) {
    uint64_t max = a[0];
    int digits = 0;
    int i;
    for (i = 1; i < n; i++)
        if (a[i] > max) max = a[i];
    while (max > 0) {
        digits++;
        max /= 10;
    }
    return digits;
}

void radixSortLSD(uint64_t a[], int n, long *cnt) {
    int maxDigits = getMaxDigitCount(a, n);
    uint64_t exp10 = 1;
    int i;
    for (i = 0; i < maxDigits; i++) {
        countingSortByDigit(a, n, exp10, cnt);
        exp10 *= 10;
    }
}

void radixSortLSD_base256(uint64_t a[], int n, long *cnt) {
    uint64_t *output = (uint64_t*) malloc(n * sizeof(uint64_t));
    int count[256];
    int shift;
    int i, j;

    for (shift = 0; shift < 64; shift += 8) {
        for (i = 0; i < 256; i++) count[i] = 0;
        for (i = 0; i < n; i++) {
            int byte = (a[i] >> shift) & 0xFF;
            count[byte]++;
            (*cnt)++;
        }
        for (i = 1; i < 256; i++)
            count[i] += count[i - 1];
        for (i = n - 1; i >= 0; i--) {
            int byte = (a[i] >> shift) & 0xFF;
            output[count[byte] - 1] = a[i];
            count[byte]--;
        }
        for (j = 0; j < n; j++)
            a[j] = output[j];
    }
    free(output);
}

void printArray(uint64_t a[], int n) {
    int i;
    for (i = 0; i < n; i++)
        printf("%llu ", (unsigned long long)a[i]);
    printf("\n");
}

int main() {
    uint64_t a[] = {
        123456789012, 987654321098, 555555555555, 111111111111, 222222222222,
        999999999999, 333333333333, 777777777777, 888888888888, 444444444444
    };
    int n = sizeof(a) / sizeof(a[0]);
    long cnt = 0, cmp = 0, swp = 0;
    int i;

    uint64_t *b = (uint64_t*) malloc(n * sizeof(uint64_t));
    for (i = 0; i < n; i++) b[i] = a[i];

    printf("Mang ban dau:\n");
    printArray(a, n);

    clock_t t1 = clock();
    radixSortLSD(a, n, &cnt);
    clock_t t2 = clock();

    printf("\nSau khi RadixSort (co so 10):\n");
    printArray(a, n);
    printf("So phep dem: %ld\n", cnt);
    printf("Thoi gian: %.6f s\n", (double)(t2 - t1) / CLOCKS_PER_SEC);

    cnt = 0;
    for (i = 0; i < n; i++) b[i] = a[i];
    clock_t t3 = clock();
    radixSortLSD_base256(b, n, &cnt);
    clock_t t4 = clock();

    printf("\nSau khi RadixSort (co so 256):\n");
    printArray(b, n);
    printf("So phep dem: %ld\n", cnt);
    printf("Thoi gian: %.6f s\n", (double)(t4 - t3) / CLOCKS_PER_SEC);

    for (i = 0; i < n; i++) b[i] = a[i];
    cmp = swp = 0;
    clock_t t5 = clock();
    heapSort(b, n, &cmp, &swp);
    clock_t t6 = clock();

    printf("\nSau khi HeapSort:\n");
    printArray(b, n);
    printf("So so sanh: %ld, hoan doi: %ld\n", cmp, swp);
    printf("Thoi gian: %.6f s\n", (double)(t6 - t5) / CLOCKS_PER_SEC);

    free(b);
    return 0;
}
