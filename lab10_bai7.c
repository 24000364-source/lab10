#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char id[16];
    char name[64];
    char group[16];
} Student;

void inStudent(Student s) {
    printf("%-8s | %-25s | %-8s\n", s.id, s.name, s.group);
}

void inDanhSach(Student a[], int n) {
    int i;
    for (i = 0; i < n; i++)
        inStudent(a[i]);
}

int cmpStudentByGroup(const Student *a, const Student *b, long *cmp) {
    int res;
    (*cmp)++;
    res = strcmp(a->group, b->group);
    if (res < 0) return -1;
    if (res > 0) return 1;
    (*cmp)++;
    return strcmp(a->name, b->name);
}

void merge(Student a[], int l, int m, int r, long *cmp) {
    int n1 = m - l + 1;
    int n2 = r - m;
    Student *L = (Student*) malloc(n1 * sizeof(Student));
    Student *R = (Student*) malloc(n2 * sizeof(Student));
    int i, j, k;

    for (i = 0; i < n1; i++)
        L[i] = a[l + i];
    for (j = 0; j < n2; j++)
        R[j] = a[m + 1 + j];

    i = 0;
    j = 0;
    k = l;

    while (i < n1 && j < n2) {
        if (cmpStudentByGroup(&L[i], &R[j], cmp) <= 0) {
            a[k++] = L[i++];
        } else {
            a[k++] = R[j++];
        }
    }
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];

    free(L);
    free(R);
}

void mergeSort(Student a[], int l, int r, long *cmp) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(a, l, m, cmp);
        mergeSort(a, m + 1, r, cmp);
        merge(a, l, m, r, cmp);
    }
}

void mergeTwoSortedFiles(const char *fileA, const char *fileB, const char *outFile) {
    FILE *fa, *fb, *fo;
    Student sa, sb;
    int hasA, hasB;
    char line[256];

    fa = fopen(fileA, "r");
    fb = fopen(fileB, "r");
    fo = fopen(outFile, "w");
    if (!fa || !fb || !fo) {
        printf("Khong the mo tep.\n");
        return;
    }

    hasA = fscanf(fa, "%15[^,],%63[^,],%15[^\n]\n", sa.id, sa.name, sa.group);
    hasB = fscanf(fb, "%15[^,],%63[^,],%15[^\n]\n", sb.id, sb.name, sb.group);

    while (hasA == 3 && hasB == 3) {
        if (strcmp(sa.id, sb.id) <= 0) {
            fprintf(fo, "%s,%s,%s\n", sa.id, sa.name, sa.group);
            hasA = fscanf(fa, "%15[^,],%63[^,],%15[^\n]\n", sa.id, sa.name, sa.group);
        } else {
            fprintf(fo, "%s,%s,%s\n", sb.id, sb.name, sb.group);
            hasB = fscanf(fb, "%15[^,],%63[^,],%15[^\n]\n", sb.id, sb.name, sb.group);
        }
    }

    while (hasA == 3) {
        fprintf(fo, "%s,%s,%s\n", sa.id, sa.name, sa.group);
        hasA = fscanf(fa, "%15[^,],%63[^,],%15[^\n]\n", sa.id, sa.name, sa.group);
    }

    while (hasB == 3) {
        fprintf(fo, "%s,%s,%s\n", sb.id, sb.name, sb.group);
        hasB = fscanf(fb, "%15[^,],%63[^,],%15[^\n]\n", sb.id, sb.name, sb.group);
    }

    fclose(fa);
    fclose(fb);
    fclose(fo);
    printf("Da gop 2 tep thanh cong vao tep: %s\n", outFile);
}

int main() {
    Student a[] = {
        {"S03", "Nguyen Van C", "G2"},
        {"S01", "Le Thi A", "G1"},
        {"S02", "Tran Van B", "G1"},
        {"S04", "Nguyen Van D", "G2"},
        {"S05", "Le Van E", "G3"},
        {"S06", "Le Thi A", "G1"}
    };
    int n = sizeof(a) / sizeof(a[0]);
    long cmp = 0;

    printf("Danh sach truoc khi sap xep:\n");
    inDanhSach(a, n);

    mergeSort(a, 0, n - 1, &cmp);

    printf("\nDanh sach sau khi sap xep (theo group tang, name tang):\n");
    inDanhSach(a, n);
    printf("\nSo phep so sanh: %ld\n", cmp);

    printf("\n=> Vi du tinh on dinh:\n");
    printf("Truoc khi sap: 'Le Thi A' (S01) truoc 'Le Thi A' (S06)\n");
    printf("Sau khi sap: van giu thu tu nay => Merge Sort on dinh.\n");
    return 0;
}
