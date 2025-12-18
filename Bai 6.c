#include <stdio.h>

#define MAX_STUDENTS 100

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * Tinh diem GPA trung binh cua danh sach sinh vien.
 *
 * Tham so:
 *   students[] - mang sinh vien
 *   n          - so luong sinh vien trong mang
 *
 * Tra ve:
 *   - Gia tri GPA trung binh (float)
 *   - Neu danh sach rong (n == 0) thi tra ve 0.0
 */
float calcAverageGPA(Student students[], int n) {
    if (n == 0) {
        // Danh sach rong
        return 0.0f;
    }

    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

// In 1 sinh vien
void printStudent(Student s) {
    printf("%-5d %-20s %-5d %-5.2f\n",
           s.id, s.name, s.age, s.gpa);
}

// In danh sach sinh vien
void printStudents(Student students[], int n) {
    printf("\n%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("---------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
}

int main() {
    // 10 sinh vien mau voi GPA khac nhau de kiem thu
    Student sampleStudents[10] = {
        {1, "Nguyen Van A", 20, 2.5f},
        {2, "Tran Thi B",   21, 3.0f},
        {3, "Le Van C",     19, 3.5f},
        {4, "Pham Thi D",   22, 2.0f},
        {5, "Hoang Van E",  20, 3.8f},
        {6, "Do Thi F",     21, 1.9f},
        {7, "Vu Van G",     23, 4.0f},
        {8, "Bui Thi H",    18, 2.7f},
        {9, "Phan Van I",   19, 3.2f},
        {10,"Dang Thi K",   20, 2.9f}
    };
    int nSample = 10;

    // In danh sach mau
    printf("Danh sach 10 sinh vien mau:\n");
    printStudents(sampleStudents, nSample);

    // TEST CASE 1: Danh sach 10 sinh vien (binh thuong)
    float avg1 = calcAverageGPA(sampleStudents, nSample);
    printf("\nTest case 1 - Danh sach co %d sinh vien:\n", nSample);
    printf("GPA trung binh = %.2f\n", avg1);

    return 0;
}
