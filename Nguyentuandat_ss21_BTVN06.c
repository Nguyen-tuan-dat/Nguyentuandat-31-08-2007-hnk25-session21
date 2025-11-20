#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

void findStudentByName(struct Student students[], int n, char targetName[]) {
    int found = 0;
    for(int i = 0; i < n; i++) {
        if(strcmp(students[i].name, targetName) == 0) {
            printf("\nThong tin hoc sinh tim thay:\n");
            printf("Ten: %s\n", students[i].name);
            printf("Tuoi: %d\n", students[i].age);
            printf("Diem trung binh: %.2f\n", students[i].grade);
            found = 1;
            break;  
        }
    }
    if(!found) {
        printf("\nKhong tim thay hoc sinh voi ten \"%s\"\n", targetName);
    }
}

int main() {
    struct Student students[5];
    char searchName[50];

    for(int i = 0; i < 5; i++) {
        printf("Nhap ten hoc sinh %d: ", i + 1);
        getchar(); 
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = 0;

        printf("Nhap tuoi hoc sinh %d: ", i + 1);
        scanf("%d", &students[i].age);

        printf("Nhap diem trung binh hoc sinh %d: ", i + 1);
        scanf("%f", &students[i].grade);

        printf("\n");
    }

    printf("Nhap ten hoc sinh can tim: ");
    getchar();
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = 0;

    findStudentByName(students, 5, searchName);

    return 0;
}
