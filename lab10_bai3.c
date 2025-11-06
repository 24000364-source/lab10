#include <stdio.h>

void inMang(int a[], int n) {
    int i;
	for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

int timMax(int a[], int n) {
    int max = a[0];
    int i;
	for (i = 1; i < n; i++)
        if (a[i] > max)
            max = a[i];
    return max;
}

void demTheoBac(int a[], int n, int exp, int step) {
    int output[n];
    int count[10] = {0};
	int i;
    for (i = 0; i < n; i++)
        count[(a[i] / exp) % 10]++;

    for (i = 1; i < 10; i++)
        count[i] += count[i - 1];

    for (i = n - 1; i >= 0; i--) {
        int index = (a[i] / exp) % 10;
        output[count[index] - 1] = a[i];
        count[index]--;
    }

    for (i = 0; i < n; i++)
        a[i] = output[i];

    printf("Buoc %d (exp=%d): ", step, exp);
    inMang(a, n);
}

void radixSort(int a[], int n) {
    int step = 1;
    int max = timMax(a, n);
    int exp;
    for (exp = 1; max / exp > 0; exp *= 10)
        demTheoBac(a, n, exp, step++);
}

int main() {
    int a[] = {3, 6, 1, 0, 5, 8, 2, 4, 8, 29, 2}; // B? -1
    int n = sizeof(a) / sizeof(a[0]);

    printf("Mang ban dau: ");
    inMang(a, n);

    radixSort(a, n);

    printf("\nMang sau khi sap xep: ");
    inMang(a, n);

    return 0;
}
