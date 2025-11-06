#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define FIRST 0

void genRandom(int *a, int n, int maxVal) {
    int i;
    for (i = 0; i < n; i++) a[i] = rand() % maxVal;
}
void genSorted(int *a, int n) {
    int i;
    for (i = 0; i < n; i++) a[i] = i;
}
void genNearlySorted(int *a, int n) {
    genSorted(a, n);
    int i;
    for (i = 0; i < n / 10; i++) {
        int x = rand() % n, y = rand() % n, tmp = a[x];
        a[x] = a[y]; a[y] = tmp;
    }
}
void genReverse(int *a, int n) {
    int i;
    for (i = 0; i < n; i++) a[i] = n - i;
}
void genManyDuplicates(int *a, int n) {
    int i;
    for (i = 0; i < n; i++) a[i] = rand() % 100; // nhi?u trùng
}

void swapInt(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}
void heapifyDown(int a[], int n, int i, long *cmp, long *swp) {
    int largest = i, l = 2*i+1, r = 2*i+2;
    if (l < n && (++(*cmp)) && a[l] > a[largest]) largest = l;
    if (r < n && (++(*cmp)) && a[r] > a[largest]) largest = r;
    if (largest != i) {
        swapInt(&a[i], &a[largest]);
        (*swp)++;
        heapifyDown(a, n, largest, cmp, swp);
    }
}
void buildMaxHeap(int a[], int n, long *cmp, long *swp) {
    int i;
    for (i = n/2 - 1; i >= 0; i--) heapifyDown(a, n, i, cmp, swp);
}
void heapSort(int a[], int n, long *cmp, long *swp) {
    buildMaxHeap(a, n, cmp, swp);
    int i;
    for (i = n-1; i > 0; i--) {
        swapInt(&a[0], &a[i]);
        (*swp)++;
        heapifyDown(a, i, 0, cmp, swp);
    }
}

int partitionQS(int a[], int l, int r, long *cmp, long *swp) {
    int pivot = a[r], i = l - 1, j;
    for (j = l; j < r; j++) {
        (*cmp)++;
        if (a[j] <= pivot) {
            i++;
            swapInt(&a[i], &a[j]);
            (*swp)++;
        }
    }
    swapInt(&a[i+1], &a[r]);
    (*swp)++;
    return i + 1;
}
void quickSort(int a[], int l, int r, long *cmp, long *swp) {
    if (l < r) {
        int pi = partitionQS(a, l, r, cmp, swp);
        quickSort(a, l, pi - 1, cmp, swp);
        quickSort(a, pi + 1, r, cmp, swp);
    }
}

void merge(int a[], int l, int m, int r, long *cmp) {
    int n1 = m - l + 1, n2 = r - m;
    int *L = (int*) malloc(n1 * sizeof(int));
    int *R = (int*) malloc(n2 * sizeof(int));
    int i, j, k;
    for (i = 0; i < n1; i++) L[i] = a[l + i];
    for (j = 0; j < n2; j++) R[j] = a[m + 1 + j];
    i = j = 0;
    k = l;
    while (i < n1 && j < n2) {
        (*cmp)++;
        if (L[i] <= R[j]) a[k++] = L[i++];
        else a[k++] = R[j++];
    }
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
    free(L); free(R);
}
void mergeSort(int a[], int l, int r, long *cmp) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(a, l, m, cmp);
        mergeSort(a, m + 1, r, cmp);
        merge(a, l, m, r, cmp);
    }
}

void countingSortByDigit(int a[], int n, int exp10) {
    int *output = (int*) malloc(n * sizeof(int));
    int count[10] = {0};
    int i;
    for (i = 0; i < n; i++) count[(a[i]/exp10)%10]++;
    for (i = 1; i < 10; i++) count[i] += count[i-1];
    for (i = n - 1; i >= 0; i--) {
        int digit = (a[i]/exp10)%10;
        output[count[digit]-1] = a[i];
        count[digit]--;
    }
    for (i = 0; i < n; i++) a[i] = output[i];
    free(output);
}
void radixSort(int a[], int n) {
    int max = a[0], exp10 = 1;
    int i;
    for (i = 1; i < n; i++) if (a[i] > max) max = a[i];
    while (max / exp10 > 0) {
        countingSortByDigit(a, n, exp10);
        exp10 *= 10;
    }
}

void runTest(const char *alg, const char *dist, int n, int *src) {
    int *a = (int*) malloc(n * sizeof(int));
    long cmp = 0, swp = 0;
    int i;
    for (i = 0; i < n; i++) a[i] = src[i];

    clock_t t1 = clock();

    if (strcmp(alg, "Heap") == 0)
        heapSort(a, n, &cmp, &swp);
    else if (strcmp(alg, "Quick") == 0)
        quickSort(a, 0, n-1, &cmp, &swp);
    else if (strcmp(alg, "Merge") == 0)
        mergeSort(a, 0, n-1, &cmp);
    else if (strcmp(alg, "Radix") == 0)
        radixSort(a, n);

    clock_t t2 = clock();
    double time_ms = (double)(t2 - t1) * 1000.0 / CLOCKS_PER_SEC;

    printf("%-6s | %-6s | %-7d | %10.3f | %-11ld | %-6ld\n",
           alg, dist, n, time_ms, cmp, swp);

    free(a);
}

int main() {
    srand(time(NULL));
    int sizes[] = {10000, 50000, 100000};
    const char *algs[] = {"Heap", "Quick", "Merge", "Radix"};
    const char *dists[] = {"R", "S", "D", "M"};
    int nSize = 3, nAlg = 4, nDist = 4;
    int i, j, k;

    printf("Alg   | Dist  | n       | Time(ms)  | Comparisons | Swaps\n");
    printf("-------------------------------------------------------------\n");

    for (i = 0; i < nAlg; i++) {
        for (j = 0; j < nDist; j++) {
            for (k = 0; k < nSize; k++) {
                int n = sizes[k];
                int *src = (int*) malloc(n * sizeof(int));

                if (strcmp(dists[j], "R") == 0) genRandom(src, n, n*10);
                else if (strcmp(dists[j], "S") == 0) genNearlySorted(src, n);
                else if (strcmp(dists[j], "D") == 0) genReverse(src, n);
                else genManyDuplicates(src, n);

                runTest(algs[i], dists[j], n, src);
                free(src);
            }
        }
    }

    printf("\nNhan xet:\n");
    printf("- Quick Sort bi cham nhat o phan bo giam dan hoan toan (pivot cuoi lam mat can bang, O(n^2)).\n");
    printf("- Radix Sort vuot troi voi du lieu so nguyen va nhieu phan tu trung lap (vi khong so sanh truc tiep).\n");
    printf("- Merge Sort on dinh, huu ich khi can giu thu tu cac phan tu bang nhau, va toc do on dinh o moi phan bo.\n");
    printf("- Heap Sort it bi anh huong boi phan bo du lieu, hieu nang on dinh nhung cham hon Quick o trung binh.\n");

    return 0;
}
