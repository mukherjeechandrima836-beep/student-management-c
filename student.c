#include <stdio.h>
#include <stdlib.h>

struct Student {
    int id;
    char name[50];
    int age;
    float marks;
};

void add();
void show();
void search();
void update();
void delete();

int main() {
    int choice;

    while (1) {
        printf("\n--- STUDENT MENU ---\n");
        printf("1. Add\n2. Show\n3. Search\n4. Update\n5. Delete\n6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: add(); break;
            case 2: show(); break;
            case 3: search(); break;
            case 4: update(); break;
            case 5: delete(); break;
            case 6: exit(0);
            default: printf("Wrong choice!\n");
        }
    }

    return 0;
}

/* ---------- ADD ---------- */
void add() {
    FILE *fp = fopen("stud.dat", "ab");
    struct Student s;

    printf("Enter id: ");
    scanf("%d", &s.id);

    printf("Enter name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter age: ");
    scanf("%d", &s.age);

    printf("Enter marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Added successfully!\n");
}

/* ---------- SHOW ---------- */
void show() {
    FILE *fp = fopen("stud.dat", "rb");
    struct Student s;

    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("\nID: %d | Name: %s | Age: %d | Marks: %.2f\n",
               s.id, s.name, s.age, s.marks);
    }

    fclose(fp);
}

/* ---------- SEARCH ---------- */
void search() {
    FILE *fp = fopen("stud.dat", "rb");
    struct Student s;
    int id, found = 0;

    printf("Enter id to search: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            printf("Found -> %d %s %d %.2f\n",
                   s.id, s.name, s.age, s.marks);
            found = 1;
        }
    }

    if (!found)
        printf("Not found!\n");

    fclose(fp);
}

/* ---------- UPDATE ---------- */
void update() {
    FILE *fp = fopen("stud.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    struct Student s;
    int id, found = 0;

    printf("Enter id to update: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            printf("Enter new name: ");
            scanf(" %[^\n]", s.name);

            printf("Enter new age: ");
            scanf("%d", &s.age);

            printf("Enter new marks: ");
            scanf("%f", &s.marks);

            found = 1;
        }

        fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("stud.dat");
    rename("temp.dat", "stud.dat");

    if (found)
        printf("Updated!\n");
    else
        printf("Not found!\n");
}

/* ---------- DELETE ---------- */
void delete() {
    FILE *fp = fopen("stud.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    struct Student s;
    int id, found = 0;

    printf("Enter id to delete: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            found = 1;
            continue;
        }
        fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("stud.dat");
    rename("temp.dat", "stud.dat");

    if (found)
        printf("Deleted!\n");
    else
        printf("Not found!\n");
}