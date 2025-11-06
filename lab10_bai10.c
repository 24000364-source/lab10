#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    uint64_t regId;
    uint64_t studentId;
    char courseCode[32];
    char timeSlot[20]; 
    int classGroup;
} Record;

typedef long long ll;

void merge(Record a[], int l, int m, int r, int mode) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int i, j, k;
    Record *L = (Record*)malloc(n1 * sizeof(Record));
    Record *R = (Record*)malloc(n2 * sizeof(Record));

    for (i = 0; i < n1; i++) L[i] = a[l + i];
    for (j = 0; j < n2; j++) R[j] = a[m + 1 + j];

    i = 0;
    j = 0;
    k = l;

    while (i < n1 && j < n2) {
        int cmp = 0;
        if (mode == 1)
            cmp = strcmp(L[i].timeSlot, R[j].timeSlot);
        else if (mode == 2)
            cmp = strcmp(L[i].courseCode, R[j].courseCode);
        else if (mode == 3) {
            if (L[i].studentId < R[j].studentId) cmp = -1;
            else if (L[i].studentId > R[j].studentId) cmp = 1;
            else cmp = 0;
        }

        if (cmp <= 0)
            a[k++] = L[i++];
        else
            a[k++] = R[j++];
    }

    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];

    free(L);
    free(R);
}

void mergeSort(Record a[], int l, int r, int mode) {
    int m;
    if (l < r) {
        m = (l + r) / 2;
        mergeSort(a, l, m, mode);
        mergeSort(a, m + 1, r, mode);
        merge(a, l, m, r, mode);
    }
}

int getMaxDigit(uint64_t arr[], int n) {
    uint64_t max = arr[0];
    int i;
    for (i = 1; i < n; i++)
        if (arr[i] > max) max = arr[i];
    int digits = 0;
    while (max > 0) { digits++; max /= 10; }
    return digits;
}

void countingSortByDigit(Record a[], int n, int exp10) {
    Record *output = (Record*)malloc(n * sizeof(Record));
    int count[10];
    int i;
    for (i = 0; i < 10; i++) count[i] = 0;

    for (i = 0; i < n; i++)
        count[(a[i].studentId / exp10) % 10]++;

    for (i = 1; i < 10; i++)
        count[i] += count[i - 1];

    for (i = n - 1; i >= 0; i--) {
        int idx = (a[i].studentId / exp10) % 10;
        output[count[idx] - 1] = a[i];
        count[idx]--;
    }

    for (i = 0; i < n; i++)
        a[i] = output[i];

    free(output);
}

void radixSortByStudentId(Record a[], int n) {
    uint64_t *ids = (uint64_t*)malloc(n * sizeof(uint64_t));
    int i;
    for (i = 0; i < n; i++) ids[i] = a[i].studentId;
    int digits = getMaxDigit(ids, n);
    int exp = 1;
    for (i = 0; i < digits; i++) {
        countingSortByDigit(a, n, exp);
        exp *= 10;
    }
    free(ids);
}

void stableSortByStudentId(Record a[], int n) {
    radixSortByStudentId(a, n);
}

void stableSortByCourseCode(Record a[], int n) {
    mergeSort(a, 0, n - 1, 2);
}

void stableSortByTimeSlot(Record a[], int n) {
    mergeSort(a, 0, n - 1, 1);
}

void printRecords(Record a[], int n, int limit) {
    int i;
    for (i = 0; i < n && i < limit; i++) {
        printf("%-10llu %-10llu %-10s %-10d %-16s\n",
               a[i].regId, a[i].studentId, a[i].courseCode,
               a[i].classGroup, a[i].timeSlot);
    }
}

int main() {
    Record a[] = {
        {1001, 22003, "IT101", 1, "2024-06-02 08:00"},
        {1002, 22001, "IT101", 1, "2024-06-02 08:00"},
        {1003, 22002, "IT102", 2, "2024-06-01 09:00"},
        {1004, 22003, "IT102", 2, "2024-06-01 09:00"},
        {1005, 22002, "IT101", 1, "2024-06-02 08:00"},
        {1006, 22005, "IT101", 1, "2024-06-02 08:00"},
        {1007, 22004, "IT103", 3, "2024-06-03 10:00"},
        {1008, 22001, "IT103", 3, "2024-06-03 10:00"},
        {1009, 22005, "IT102", 2, "2024-06-01 09:00"}
    };

    int n = sizeof(a) / sizeof(a[0]);

    stableSortByStudentId(a, n);
    stableSortByCourseCode(a, n);
    stableSortByTimeSlot(a, n);

    printf("Danh sach sau khi sap xep da khoa (20 dong dau):\n");
    printf("RegID     StuID      Course     Group      TimeSlot\n");
    printf("----------------------------------------------------------\n");
    printRecords(a, n, 20);

    return 0;
}
