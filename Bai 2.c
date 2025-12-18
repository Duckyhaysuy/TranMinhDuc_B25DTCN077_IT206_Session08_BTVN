#include <stdio.h>

#define MAX_STUDENTS 5

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

int main() {
    Student students[MAX_STUDENTS];
    int n;

    // Nh?p s? lu?ng sinh vi?n, t?i da 5
    do {
        printf("Nhap so luong sinh vien (1 - %d): ", MAX_STUDENTS);
        scanf("%d", &n);
        if (n < 1 || n > MAX_STUDENTS) {
            printf("So luong khong hop le, vui long nhap lai!\n");
        }
    } while (n < 1 || n > MAX_STUDENTS);

    // Nh?p th?ng tin t?ng sinh vi?n
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien thu %d:\n", i + 1);

        printf("Nhap id: ");
        scanf("%d", &students[i].id);

        printf("Nhap ten: ");
        // B? qua k? t? xu?ng d?ng c?n l?i trong b? d?m
        getchar();
        // ??c c? d?ng cho t?n (c? th? c? kho?ng tr?ng)
        fgets(students[i].name, sizeof(students[i].name), stdin);
        // X?a k? t? '\n' ? cu?i chu?i n?u c?
        char *p = students[i].name;
        while (*p) {
            if (*p == '\n') {
                *p = '\0';
                break;
            }
            p++;
        }

        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);

        printf("Nhap GPA: ");
        scanf("%f", &students[i].gpa);
    }

    // In ti?u d? b?ng
    printf("\n%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("-------------------------------------------------\n");

    // In t?ng sinh vi?n
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    return 0;
}

