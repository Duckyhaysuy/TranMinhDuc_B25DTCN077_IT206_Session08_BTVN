#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/* ====== DANH SACH SINH VIEN GIA LAP (AI SINH) ====== */
Student students[MAX] = {
    {1, "An", 20, 8.0},
    {2, "Binh", 21, 7.5},
    {3, "Chi", 19, 9.0},
    {4, "Dung", 22, 6.5},
    {5, "Hanh", 20, 8.2},
    {6, "Khanh", 21, 7.8},
    {7, "Lam", 19, 6.9},
    {8, "Minh", 22, 8.6},
    {9, "Nga", 20, 9.1},
    {10, "Phong", 21, 7.0}
};
int count = 10;

/**
 * inputStudent
 * Nhap thong tin sinh vien tu ban phim
 */
void inputStudent(Student *st) {
    printf("ID: ");
    scanf("%d", &st->id);
    getchar();

    printf("Ten: ");
    fgets(st->name, 50, stdin);
    st->name[strcspn(st->name, "\n")] = '\0';

    printf("Tuoi: ");
    scanf("%d", &st->age);

    printf("GPA: ");
    scanf("%f", &st->gpa);
}

/**
 * printStudents
 * In danh sach sinh vien
 */
void printStudents() {
    printf("\nID   Ten     Tuoi   GPA\n");
    for (int i = 0; i < count; i++) {
        printf("%-4d %-7s %-6d %.1f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
}

/**
 * addStudent
 * Them sinh vien moi
 */
void addStudent() {
    Student st;
    inputStudent(&st);

    students[count++] = st;
}

/**
 * deleteStudent
 * Xoa sinh vien theo ID
 */
void deleteStudent() {
    int id;
    printf("Nhap ID can xoa: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                students[j] = students[j + 1];
            }
            count--;
            printf("Da xoa sinh vien!\n");
            return;
        }
    }
    printf("Khong tim thay ID!\n");
}

/**
 * searchStudent
 * Tim sinh vien theo ID
 */
void searchStudent() {
    int id;
    printf("Nhap ID can tim: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("Tim thay: %s - GPA %.1f\n",
                   students[i].name,
                   students[i].gpa);
            return;
        }
    }
    printf("Khong tim thay sinh vien!\n");
}

/**
 * sortByGPA
 * Sap xep sinh vien theo GPA tang dan
 */
void sortByGPA() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j].gpa > students[j + 1].gpa) {
                Student tmp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = tmp;
            }
        }
    }
    printf("Da sap xep theo GPA!\n");
}

/**
 * saveToFile
 * Ghi danh sach sinh vien ra file
 */
void saveToFile() {
    FILE *f = fopen("students.txt", "w");
    for (int i = 0; i < count; i++) {
        fprintf(f, "%d %s %d %.1f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    fclose(f);
    printf("Da ghi file students.txt\n");
}

/**
 * readFromFile
 * Doc danh sach sinh vien tu file
 */
void readFromFile() {
    FILE *f = fopen("students.txt", "r");
    if (!f) {
        printf("Khong mo duoc file!\n");
        return;
    }

    count = 0;
    while (fscanf(f, "%d %s %d %f",
                  &students[count].id,
                  students[count].name,
                  &students[count].age,
                  &students[count].gpa) == 4) {
        count++;
    }
    fclose(f);
    printf("Da doc file!\n");
}

/* ===== MENU ===== */
void showMenu() {
    printf("\n===== Student Manager =====\n");
    printf("1. Nhap sinh vien\n");
    printf("2. In danh sach\n");
    printf("3. Ghi file\n");
    printf("4. Doc file\n");
    printf("5. Tim kiem\n");
    printf("6. Sap xep\n");
    printf("7. Them sinh vien\n");
    printf("8. Xoa sinh vien\n");
    printf("0. Thoat\n");
    printf("===========================\n");
    printf("Chon chuc nang: ");
}

int main() {
    int choice;

    do {
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: inputStudent(&students[count++]); break;
            case 2: printStudents(); break;
            case 3: saveToFile(); break;
            case 4: readFromFile(); break;
            case 5: searchStudent(); break;
            case 6: sortByGPA(); break;
            case 7: addStudent(); break;
            case 8: deleteStudent(); break;
            case 0: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (choice != 0);

    return 0;
}

