#include <stdio.h>
#include <stdlib.h>

void swap(int *x, int *y, long *swp) {
    int tmp = *x;
    *x = *y;
    *y = tmp;
    (*swp)++;
}

void heapifyDown(int a[], int n, int i, long *cmp, long *swp) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        (*cmp)++;
        if (a[left] > a[largest])
            largest = left;
    }

    if (right < n) {
        (*cmp)++;
        if (a[right] > a[largest])
            largest = right;
    }

    if (largest != i) {
        swap(&a[i], &a[largest], swp);
        heapifyDown(a, n, largest, cmp, swp);
    }
}

void buildMaxHeap(int a[], int n, long *cmp, long *swp) {
    int i;
    for (i = n / 2 - 1; i >= 0; i--)
        heapifyDown(a, n, i, cmp, swp);
}

void heapSortDesc(int a[], int n, long *cmp, long *swp) {
    int i;
    buildMaxHeap(a, n, cmp, swp);

    for (i = n - 1; i > 0; i--) {
        swap(&a[0], &a[i], swp);
        heapifyDown(a, i, 0, cmp, swp);
    }
}

int extractMax(int a[], int *n, long *cmp, long *swp) {
    if (*n <= 0) return -1;
    int max = a[0];
    a[0] = a[*n - 1];
    (*n)--;
    heapifyDown(a, *n, 0, cmp, swp);
    return max;
}

int* topK(const int a[], int n, int K, long *cmp, long *swp) {
    int *copy = (int*) malloc(n * sizeof(int));
    int *res = (int*) malloc(K * sizeof(int));
    int i, size, val;

    for (i = 0; i < n; i++)
        copy[i] = a[i];

    size = n;
    buildMaxHeap(copy, size, cmp, swp);

    for (i = 0; i < K && size > 0; i++) {
        val = extractMax(copy, &size, cmp, swp);
        res[i] = val;
    }

    free(copy);
    return res;
}

void inMang(int a[], int n) {
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

int main() {
    int a[] = {7, 2, 9, 4, 9, 5, 10, 3};
    int n = sizeof(a) / sizeof(a[0]);
    int K;
    long cmp = 0, swp = 0;
    int *top;
    int i;

    printf("Mang ban dau: ");
    inMang(a, n);

    heapSortDesc(a, n, &cmp, &swp);
    printf("\nMang sau khi sap xep giam dan: ");
    inMang(a, n);
    printf("So phep so sanh: %ld\n", cmp);
    printf("So phep hoan doi: %ld\n", swp);

    printf("\nNhap K: ");
    scanf("%d", &K);

    cmp = 0; swp = 0;
    top = topK(a, n, K, &cmp, &swp);

    printf("Top-%d diem cao nhat: ", K);
    for (i = 0; i < K; i++)
        printf("%d ", top[i]);
    printf("\n");

    free(top);
    return 0;
}
