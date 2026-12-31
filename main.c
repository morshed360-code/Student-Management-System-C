#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    float cgpa;
};

void addStudent();
void viewStudents();
void searchStudent();

int main() {
    int choice;

    while (1) {
        printf("\n=== Student Management System ===\n");
        printf("1. Add New Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
void addStudent() {
    FILE *file = fopen("students.dat", "ab");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    struct Student s;
    printf("\nEnter Student ID: ");
    scanf("%d", &s.id);
    getchar(); 

    printf("Enter Student Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0; 

    printf("Enter Student CGPA: ");
    scanf("%f", &s.cgpa);

    fwrite(&s, sizeof(struct Student), 1, file); 
    fclose(file);

    printf("Student added successfully!\n");
}

void viewStudents() {
    FILE *file = fopen("students.dat", "rb"); 
    if (file == NULL) {
        printf("\nNo records found! Add a student first.\n");
        return;
    }

    struct Student s;
    printf("\n--- All Student Records ---\n");
    printf("%-10s %-25s %-10s\n", "ID", "Name", "CGPA");
    printf("-----------------------------------------------\n");

    while (fread(&s, sizeof(struct Student), 1, file)) {
        printf("%-10d %-25s %-10.2f\n", s.id, s.name, s.cgpa);
    }

    fclose(file);
}

void searchStudent() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    int searchId, found = 0;
    struct Student s;

    printf("\nEnter Student ID to search: ");
    scanf("%d", &searchId);

    while (fread(&s, sizeof(struct Student), 1, file)) {
        if (s.id == searchId) {
            printf("\n--- Student Found ---\n");
            printf("ID   : %d\n", s.id);
            printf("Name : %s\n", s.name);
            printf("CGPA : %.2f\n", s.cgpa);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with ID %d not found!\n", searchId);
    }

    fclose(file);
}