#include <stdio.h>
#include <string.h>

#define MAX 50

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * inputStudent
 * ----------------------------------
 * Nhap thong tin cho mot sinh vien tu ban phim.
 */
void inputStudent(Student *st) {
    printf("Nhap ID: ");
    scanf("%d", &st->id);

    getchar(); // clear buffer
    printf("Nhap ten: ");
    fgets(st->name, sizeof(st->name), stdin);
    st->name[strcspn(st->name, "\n")] = '\0';

    printf("Nhap tuoi: ");
    scanf("%d", &st->age);

    printf("Nhap GPA: ");
    scanf("%f", &st->gpa);
}

/**
 * addStudent
 * ----------------------------------
 * Them sinh vien moi vao danh sach.
 *
 * @return 1 neu thanh cong, 0 neu trung ID hoac mang day
 */
int addStudent(Student students[], int *count, int maxSize, Student newSt) {
    if (*count >= maxSize) return 0;

    for (int i = 0; i < *count; i++) {
        if (students[i].id == newSt.id)
            return 0;
    }

    students[*count] = newSt;
    (*count)++;
    return 1;
}

/**
 * editStudentByID
 * ----------------------------------
 * Chinh sua thong tin sinh vien dua tren ID.
 *
 * @return 1 neu thanh cong, 0 neu khong tim thay ID
 */
int editStudentByID(Student students[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("Nhap thong tin moi cho sinh vien ID %d:\n", id);

            getchar();
            printf("Nhap ten moi: ");
            fgets(students[i].name, sizeof(students[i].name), stdin);
            students[i].name[strcspn(students[i].name, "\n")] = '\0';

            printf("Nhap tuoi moi: ");
            scanf("%d", &students[i].age);

            printf("Nhap GPA moi: ");
            scanf("%f", &students[i].gpa);

            return 1;
        }
    }
    return 0;
}

/**
 * deleteStudentByID
 * ----------------------------------
 * Xoa sinh vien dua tren ID.
 *
 * @return 1 neu xoa thanh cong, 0 neu khong tim thay ID
 */
int deleteStudentByID(Student students[], int *count, int id) {
    int pos = -1;

    for (int i = 0; i < *count; i++) {
        if (students[i].id == id) {
            pos = i;
            break;
        }
    }

    if (pos == -1) return 0;

    for (int i = pos; i < *count - 1; i++) {
        students[i] = students[i + 1];
    }

    (*count)--;
    return 1;
}

/* In danh sach sinh vien */
void printStudents(Student students[], int count) {
    printf("\nDANH SACH SINH VIEN:\n");
    for (int i = 0; i < count; i++) {
        printf("%d %s %d %.1f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
}

int main() {
    Student students[MAX];
    int count = 0;
    int choice;

    printf("Nhap so luong sinh vien ban dau: ");
    scanf("%d", &count);

    if (count > MAX) count = MAX;

    for (int i = 0; i < count; i++) {
        printf("\nNhap thong tin sinh vien thu %d:\n", i + 1);
        inputStudent(&students[i]);
    }

    do {
        printf("\n=== MENU QUAN LY SINH VIEN ===\n");
        printf("1. Them sinh vien\n");
        printf("2. Sua sinh vien theo ID\n");
        printf("3. Xoa sinh vien theo ID\n");
        printf("4. Hien thi danh sach\n");
        printf("0. Thoat\n");
        printf("Lua chon: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Student st;
            printf("\nNhap thong tin sinh vien can THEM:\n");
            inputStudent(&st);

            if (addStudent(students, &count, MAX, st))
                printf("Them thanh cong!\n");
            else
                printf("Them that bai (trung ID hoac mang day)!\n");
        }
        else if (choice == 2) {
            int id;
            printf("Nhap ID can SUA: ");
            scanf("%d", &id);

            if (editStudentByID(students, count, id))
                printf("Sua thanh cong!\n");
            else
                printf("Khong tim thay ID!\n");
        }
        else if (choice == 3) {
            int id;
            printf("Nhap ID can XOA: ");
            scanf("%d", &id);

            if (deleteStudentByID(students, &count, id))
                printf("Xoa thanh cong!\n");
            else
                printf("Khong tim thay ID!\n");
        }
        else if (choice == 4) {
            printStudents(students, count);
        }

    } while (choice != 0);

    return 0;
}

