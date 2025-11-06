#include <stdio.h>
#include <string.h>
#include <time.h>

#define FIRST 0
#define LAST 1
#define MEDIAN_OF_THREE 2

typedef struct {
    char id[16];
    char name[64];
    float gpa;
} Student;

void inStudent(Student s) {
    printf("%-10s | %-25s | %4.2f\n", s.id, s.name, s.gpa);
}

void inDanhSach(Student a[], int n) {
    int i;
    for (i = 0; i < n; i++)
        inStudent(a[i]);
}

int cmpStudent(const Student* a, const Student* b, long *cmp) {
    int res;
    (*cmp)++;
    res = strcmp(a->name, b->name);
    if (res < 0) return -1;
    if (res > 0) return 1;

    (*cmp)++;
    if (a->gpa > b->gpa) return -1;
    if (a->gpa < b->gpa) return 1;

    (*cmp)++;
    res = strcmp(a->id, b->id);
    if (res < 0) return -1;
    if (res > 0) return 1;

    return 0;
}

void swap(Student *x, Student *y) {
    Student temp = *x;
    *x = *y;
    *y = temp;
}

int chonPivot(Student arr[], int l, int r, int pivotMode, long *cmp) {
    int mid;
    if (pivotMode == FIRST) return l;
    if (pivotMode == LAST) return r;
    mid = (l + r) / 2;

    Student *a = &arr[l], *b = &arr[mid], *c = &arr[r];
    if (cmpStudent(a, b, cmp) > 0) swap(a, b);
    if (cmpStudent(a, c, cmp) > 0) swap(a, c);
    if (cmpStudent(b, c, cmp) > 0) swap(b, c);
    return mid;
}

int partition(Student arr[], int l, int r, int pivotMode, long *cmp) {
    int pivotIndex, i, j;
    Student pivot;

    pivotIndex = chonPivot(arr, l, r, pivotMode, cmp);
    pivot = arr[pivotIndex];
    swap(&arr[pivotIndex], &arr[r]);

    i = l - 1;
    for (j = l; j < r; j++) {
        if (cmpStudent(&arr[j], &pivot, cmp) <= 0) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[r]);
    return i + 1;
}

void quickSort(Student arr[], int l, int r, int pivotMode, long *cmp) {
    if (l < r) {
        int pi = partition(arr, l, r, pivotMode, cmp);
        quickSort(arr, l, pi - 1, pivotMode, cmp);
        quickSort(arr, pi + 1, r, pivotMode, cmp);
    }
}

int main() {
    Student a[] = {
        {"S01", "Nguyen Van A", 8.5},
        {"S02", "Tran Thi B", 9.0},
        {"S03", "Nguyen Van A", 7.0},
        {"S04", "Le Thi C", 8.0},
        {"S05", "Nguyen Van A", 8.5},
        {"S06", "Hoang Van D", 6.5},
        {"S07", "Le Thi C", 8.0},
        {"S08", "Pham Van E", 9.5},
        {"S09", "Nguyen Van F", 7.5},
        {"S10", "Nguyen Van A", 8.5}
    };

    int n = sizeof(a) / sizeof(a[0]);
    long cmp = 0;
    clock_t start, end;
    double time_used;
    int pivotMode;

    printf("Chon che do pivot (0=FIRST, 1=LAST, 2=MEDIAN_OF_THREE): ");
    scanf("%d", &pivotMode);

    start = clock();
    quickSort(a, 0, n - 1, pivotMode, &cmp);
    end = clock();
    time_used = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nDanh sach sau khi sap xep:\n");
    inDanhSach(a, n);

    printf("\nTong phep so sanh: %ld\n", cmp);
    printf("Thoi gian thuc thi: %.6f giay\n", time_used);

    printf("\nNhan xet: Quick Sort KHONG on dinh, vi khi co cac khoa bang nhau (name & gpa & id),\n"
           "vi?c trao doi phan tu trong partition co the lam thay doi thu tu ban dau.\n");

    return 0;
}
