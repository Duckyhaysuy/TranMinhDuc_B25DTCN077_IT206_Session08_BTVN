#include <stdio.h>

#define MAX_STUDENTS 5

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm in tiêu d? b?ng (dùng chung cho màn hình và file)
void printHeader(FILE *out) {
    fprintf(out, "\n%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    fprintf(out, "---------------------------------------------\n");
}

// Hàm in 1 sinh viên (dùng chung cho màn hình và file)
void printStudent(FILE *out, Student s) {
    fprintf(out, "%-5d %-20s %-5d %-5.2f\n",
            s.id, s.name, s.age, s.gpa);
}

// Hàm luu danh sách sinh viên vào file
void saveToFile(Student students[], int n, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Khong mo duoc file %s de ghi!\n", filename);
        return;
    }

    printHeader(f);
    for (int i = 0; i < n; i++) {
        printStudent(f, students[i]);
    }

    fclose(f);
    printf("\nDa luu danh sach sinh vien vao file %s\n", filename);
}

int main() {
    Student students[MAX_STUDENTS];
    int n;

    // Nhap so luong sinh vien, toi da 5
    do {
        printf("Nhap so luong sinh vien (1 - %d): ", MAX_STUDENTS);
        scanf("%d", &n);
        if (n < 1 || n > MAX_STUDENTS) {
            printf("So luong khong hop le, vui long nhap lai!\n");
        }
    } while (n < 1 || n > MAX_STUDENTS);

    // Nhap thong tin tung sinh vien
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien thu %d:\n", i + 1);

        printf("Nhap id: ");
        scanf("%d", &students[i].id);

        printf("Nhap ten: ");
        getchar(); // bo ky tu xuong dong con lai
        fgets(students[i].name, sizeof(students[i].name), stdin);
        // Xoa ky tu '\n' o cuoi chuoi neu co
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

    // In danh sach ra man hinh
    printHeader(stdout);
    for (int i = 0; i < n; i++) {
        printStudent(stdout, students[i]);
    }

    // Luu danh sach vao file students.txt
    saveToFile(students, n, "students.txt");

    return 0;
}
