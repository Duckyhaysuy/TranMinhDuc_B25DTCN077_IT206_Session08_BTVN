#include <stdio.h>

#define MAX_STUDENTS 5

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// In tiêu d? b?ng
void printHeader(FILE *out) {
    fprintf(out, "\n%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    fprintf(out, "---------------------------------------------\n");
}

// In 1 sinh viên
void printStudent(FILE *out, Student s) {
    fprintf(out, "%-5d %-20s %-5d %-5.2f\n",
            s.id, s.name, s.age, s.gpa);
}

// Hàm lo?i b? '\n' ? cu?i chu?i n?u có
void trimNewline(char *s) {
    while (*s) {
        if (*s == '\n') {
            *s = '\0';
            break;
        }
        s++;
    }
}

// Luu danh sách sinh viên vào file (d?ng d? d?c l?i)
void saveToFile(Student students[], int n, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Khong mo duoc file %s de ghi!\n", filename);
        return;
    }

    // Ghi s? lu?ng sinh viên
    fprintf(f, "%d\n", n);

    // Ghi t?ng sinh viên (m?i SV 4 dòng)
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d\n", students[i].id);
        fprintf(f, "%s\n", students[i].name);
        fprintf(f, "%d\n", students[i].age);
        fprintf(f, "%.2f\n", students[i].gpa);
    }

    fclose(f);
    printf("\nDa luu danh sach sinh vien vao file %s\n", filename);
}

// Ð?c danh sách sinh viên t? file vào m?ng, tr? v? s? SV d?c du?c
int loadFromFile(Student students[], int max, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong mo duoc file %s de doc!\n", filename);
        return 0;
    }

    int n;
    if (fscanf(f, "%d\n", &n) != 1) {
        printf("Du lieu trong file khong hop le!\n");
        fclose(f);
        return 0;
    }

    if (n > max) {
        printf("File co %d sinh vien, vuot qua gioi han %d. Chi doc %d sinh vien.\n",
               n, max, max);
        n = max;
    }

    for (int i = 0; i < n; i++) {
        // Ð?c id
        if (fscanf(f, "%d\n", &students[i].id) != 1) {
            n = i;
            break;
        }

        // Ð?c name (dùng fgets d? gi? kho?ng tr?ng)
        if (fgets(students[i].name, sizeof(students[i].name), f) == NULL) {
            n = i;
            break;
        }
        trimNewline(students[i].name);

        // Ð?c age
        if (fscanf(f, "%d\n", &students[i].age) != 1) {
            n = i;
            break;
        }

        // Ð?c gpa
        if (fscanf(f, "%f\n", &students[i].gpa) != 1) {
            n = i;
            break;
        }
    }

    fclose(f);
    return n;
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
        trimNewline(students[i].name);

        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);

        printf("Nhap GPA: ");
        scanf("%f", &students[i].gpa);
    }

    // In danh sach vua nhap ra man hinh
    printf("\nDanh sach vua nhap:\n");
    printHeader(stdout);
    for (int i = 0; i < n; i++) {
        printStudent(stdout, students[i]);
    }

    // Luu danh sach vao file students.txt
    saveToFile(students, n, "students.txt");

    // Doc lai tu file vao mang khac va in ra man hinh
    Student loaded[MAX_STUDENTS];
    int m = loadFromFile(loaded, MAX_STUDENTS, "students.txt");

    printf("\nDanh sach doc tu file:\n");
    printHeader(stdout);
    for (int i = 0; i < m; i++) {
        printStudent(stdout, loaded[i]);
    }

    return 0;
}
