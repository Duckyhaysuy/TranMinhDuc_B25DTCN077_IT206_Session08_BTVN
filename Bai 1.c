#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

int main() {
    // Kh?i t?o s?n 3 sinh viên
    Student students[3] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B",   19, 3.8},
        {3, "Le Van C",     21, 3.2}
    };

    int n = 3;

    // In tiêu d? b?ng
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("-------------------------------------------------\n");

    // In t?ng sinh viên
    for (int i = 0; i < n; i++) {

        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    return 0;
}
