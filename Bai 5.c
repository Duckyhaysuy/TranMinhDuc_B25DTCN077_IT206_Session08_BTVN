#include <stdio.h>
#include <string.h>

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

// Lo?i b? '\n' ? cu?i chu?i n?u có
void trimNewline(char *s) {
    while (*s) {
        if (*s == '\n') {
            *s = '\0';
            break;
        }
        s++;
    }
}

// Nh?p s? nguyên trong kho?ng [min, max]
int inputIntInRange(const char *msg, int min, int max) {
    int x;
    do {
        printf("%s", msg);
        scanf("%d", &x);
        if (x < min || x > max) {
            printf("Gia tri khong hop le. Vui long nhap trong khoang [%d, %d]\n", min, max);
        }
    } while (x < min || x > max);
    return x;
}

// Nh?p s? nguyên v?i giá tr? t?i thi?u min (vd: tu?i = 0)
int inputIntMin(const char *msg, int min) {
    int x;
    do {
        printf("%s", msg);
        scanf("%d", &x);
        if (x < min) {
            printf("Gia tri khong hop le. Vui long nhap so >= %d\n", min);
        }
    } while (x < min);
    return x;
}

// Nh?p s? th?c v?i giá tr? t?i thi?u min (vd: GPA = 0)
float inputFloatMin(const char *msg, float min) {
    float x;
    do {
        printf("%s", msg);
        scanf("%f", &x);
        if (x < min) {
            printf("Gia tri khong hop le. Vui long nhap so >= %.2f\n", min);
        }
    } while (x < min);
    return x;
}

// Nh?p chu?i không r?ng (tên)
void inputNonEmptyString(const char *msg, char *buf, int size) {
    int len;
    do {
        printf("%s", msg);
        getchar(); // b? \n còn l?i trong b? d?m
        fgets(buf, size, stdin);
        trimNewline(buf);
        len = (int)strlen(buf);
        if (len == 0) {
            printf("Chuoi khong duoc de trong. Vui long nhap lai.\n");
        }
    } while (len == 0);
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
        if (fscanf(f, "%d\n", &students[i].id) != 1) {
            n = i;
            break;
        }
        if (fgets(students[i].name, sizeof(students[i].name), f) == NULL) {
            n = i;
            break;
        }
        trimNewline(students[i].name);
        if (fscanf(f, "%d\n", &students[i].age) != 1) {
            n = i;
            break;
        }
        if (fscanf(f, "%f\n", &students[i].gpa) != 1) {
            n = i;
            break;
        }
    }

    fclose(f);
    return n;
}

/**
 * Tim kiem sinh vien theo ID trong mang.
 *
 * Tham so:
 *   students[] - mang sinh vien
 *   n          - so luong sinh vien trong mang
 *   id         - ma so sinh vien can tim
 *
 * Tra ve:
 *   - Vi tri (index) cua sinh vien trong mang neu tim thay (0..n-1)
 *   - -1 neu khong tim thay sinh vien co ID tuong ung
 */
int findStudentById(Student students[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Ch?y các test case: ID t?n t?i, không t?n t?i, âm
void runSearchTests(Student students[], int n) {
    int testIds[3];

    if (n > 0) {
        testIds[0] = students[0].id;  // ID t?n t?i
    } else {
        testIds[0] = 1;
    }
    testIds[1] = 999; // ID không t?n t?i
    testIds[2] = -5;  // ID âm

    printf("\n=== Test ham tim kiem theo ID ===\n");
    for (int i = 0; i < 3; i++) {
        int id = testIds[i];
        int pos = findStudentById(students, n, id);
        printf("Test %d: Tim ID = %d -> ", i + 1, id);
        if (pos != -1) {
            printf("TIM THAY tai vi tri %d\n", pos);
        } else {
            printf("KHONG TIM THAY\n");
        }
    }
    printf("=== Ket thuc test ===\n");
}

int main() {
    Student students[MAX_STUDENTS];
    int n;

    // Nhap so luong sinh vien (1..MAX_STUDENTS)
    n = inputIntInRange("Nhap so luong sinh vien (1 - 5): ", 1, MAX_STUDENTS);

    // Nhap thong tin tung sinh vien
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien thu %d:\n", i + 1);

        printf("Nhap id: ");
        scanf("%d", &students[i].id);

        inputNonEmptyString("Nhap ten: ", students[i].name, sizeof(students[i].name));

        students[i].age = inputIntMin("Nhap tuoi: ", 0);

        students[i].gpa = inputFloatMin("Nhap GPA: ", 0.0f);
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

    // Cho phep nguoi dung tim kiem ID tren mang da doc tu file
    int searchId;
    printf("\nNhap ID sinh vien can tim: ");
    scanf("%d", &searchId);

    int pos = findStudentById(loaded, m, searchId);
    if (pos != -1) {
        printf("Tim thay sinh vien co ID %d:\n", searchId);
        printHeader(stdout);
        printStudent(stdout, loaded[pos]);
    } else {
        printf("Khong tim thay sinh vien co ID %d\n", searchId);
    }

    // Chay cac test case: ID ton tai, khong ton tai, am
    runSearchTests(loaded, m);

    return 0;
}
