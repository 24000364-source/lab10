#include <stdio.h>

void nhapMang(int a[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("a[%d] = ", i);
        scanf("%d", &a[i]);
    }
}

void inMang(int a[], int n) {
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

void sapXep(int a[], int n) {
    int duong[100], am[100], so0[100];
    int dCount = 0, aCount = 0, zCount = 0;
    int i, j, temp, k, idx;

    for (i = 0; i < n; i++) {
        if (a[i] > 0) duong[dCount++] = a[i];
        else if (a[i] < 0) am[aCount++] = a[i];
        else so0[zCount++] = a[i];
    }

    for (i = 0; i < dCount - 1; i++) {
        for (j = i + 1; j < dCount; j++) {
            if (duong[i] < duong[j]) {
                temp = duong[i];
                duong[i] = duong[j];
                duong[j] = temp;
            }
        }
    }

    for (i = 0; i < aCount - 1; i++) {
        for (j = i + 1; j < aCount; j++) {
            if (am[i] > am[j]) {
                temp = am[i];
                am[i] = am[j];
                am[j] = temp;
            }
        }
    }

    idx = 0;
    for (k = 0; k < dCount; k++)
        a[idx++] = duong[k];
    for (k = 0; k < zCount; k++)
        a[idx++] = so0[k];
    for (k = 0; k < aCount; k++)
        a[idx++] = am[k];
}

int main() {
    int n;
    int a[100];

    printf("Nhap so phan tu n: ");
    scanf("%d", &n);

    nhapMang(a, n);

    printf("\nMang ban dau: ");
    inMang(a, n);

    sapXep(a, n);

    printf("Mang sau khi sap xep: ");
    inMang(a, n);

    return 0;
}

