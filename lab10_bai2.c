#include <stdio.h>

void inMang(int a[], int n) {
    int i;
	for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

void merge(int a[], int left, int mid, int right, int n) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int L[n1], R[n2];
    int i,j;
	for (i = 0; i < n1; i++)
        L[i] = a[left + i];
    for (j = 0; j < n2; j++)
        R[j] = a[mid + 1 + j];
	int k;
    i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) a[k++] = L[i++];
        else a[k++] = R[j++];
    }
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
    printf("Tron [%d..%d]: ", left, right);
    inMang(a, n);
}

void mergeSort(int a[], int left, int right, int n) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(a, left, mid, n);
        mergeSort(a, mid + 1, right, n);
        merge(a, left, mid, right, n);
    }
}

int main() {
    int a[] = {3, 6, 1, -1, 0, 5, 8, 2, 4, 8, 29, 2};
    int n = sizeof(a) / sizeof(a[0]);

    printf("Mang ban dau: ");
    inMang(a, n);

    mergeSort(a, 0, n - 1, n);

    printf("\nMang sau khi sap xep: ");
    inMang(a, n);

    return 0;
}
