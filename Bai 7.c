#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

int cmpGPA(const void *a, const void *b) {
    const Student *sa = (const Student *)a;
    const Student *sb = (const Student *)b;

    if (sa->gpa < sb->gpa) return 1;   // sa d?ng sau sb
    if (sa->gpa > sb->gpa) return -1;  // sa d?ng tru?c sb
    return 0;
}

int main() {
    int n;

    printf("Nhap so luong sinh vien: ");
    scanf("%d", &n);

    Student *arr = (Student *)malloc(n * sizeof(Student));
    if (!arr) {
        printf("Khong du bo nho!\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\nSinh vien thu %d:\n", i + 1);
        printf("  ID: ");
        scanf("%d", &arr[i].id);

        printf("  Name (khong dau cach): ");
        scanf("%s", arr[i].name);

        printf("  Age: ");
        scanf("%d", &arr[i].age);

        printf("  GPA: ");
        scanf("%f", &arr[i].gpa);
    }

    qsort(arr, n, sizeof(Student), cmpGPA);

    printf("\nDanh sach sinh vien sau khi sap xep theo GPA giam dan:\n");
    for (int i = 0; i < n; i++) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.2f\n",
               arr[i].id, arr[i].name, arr[i].age, arr[i].gpa);
    }

    free(arr);
    return 0;
}
