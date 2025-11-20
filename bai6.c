#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

void findStudent(struct Student students[], int n, char searchName[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].name, searchName) == 0) {
            printf("\nThong tin hoc sinh tim thay:\n");
            printf("Ten: %s", students[i].name);
            printf("Tuoi: %d\n", students[i].age);
            printf("Diem trung binh: %.2f\n", students[i].grade);
            return;
        }
    }
    printf("\nKhong tim thay hoc sinh.\n");
}

int main() {
    struct Student students[5];
    char searchName[50];

    for (int i = 0; i < 5; i++) {
        printf("Nhap ten hoc sinh %d: ", i + 1);
        fgets(students[i].name, sizeof(students[i].name), stdin);

        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);

        printf("Nhap diem trung binh: ");
        scanf("%f", &students[i].grade);
        getchar();
    }

    printf("\nNhap ten hoc sinh can tim: ");
    fgets(searchName, sizeof(searchName), stdin);

    findStudent(students, 5, searchName);

    return 0;
}

