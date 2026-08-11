#include <stdio.h>
#include <string.h>

#define FILENAME "students.dat"

typedef struct
{
    int id;
    char name[50];
    int age;
    float marks;
} Student;

void addStudent()
{
    FILE *fp = fopen(FILENAME, "ab");
    if (!fp)
    {
        printf("Error opening file.\n");
        return;
    }

    Student s;
    printf("Enter Student ID: ");
    scanf("%d", &s.id);
    printf("Enter Name: ");
    scanf(" %49[^\n]", s.name);
    printf("Enter Age: ");
    scanf("%d", &s.age);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    printf("Student record added successfully!\n");
}

void displayStudents()
{
    FILE *fp = fopen(FILENAME, "rb");
    if (!fp)
    {
        printf("No records found yet.\n");
        return;
    }

    Student s;
    int found = 0;
    printf("\n%-6s %-20s %-6s %-6s\n", "ID", "Name", "Age", "Marks");
    printf("---------------------------------------------\n");
    while (fread(&s, sizeof(Student), 1, fp))
    {
        printf("%-6d %-20s %-6d %-6.2f\n", s.id, s.name, s.age, s.marks);
        found = 1;
    }
    if (!found)
        printf("No records found.\n");
    fclose(fp);
}

void searchStudent()
{
    FILE *fp = fopen(FILENAME, "rb");
    if (!fp)
    {
        printf("No records found yet.\n");
        return;
    }

    int id, found = 0;
    Student s;
    printf("Enter Student ID to search: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(Student), 1, fp))
    {
        if (s.id == id)
        {
            printf("Found -> ID: %d, Name: %s, Age: %d, Marks: %.2f\n",
                   s.id, s.name, s.age, s.marks);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Student with ID %d not found.\n", id);
    fclose(fp);
}

void updateStudent()
{
    FILE *fp = fopen(FILENAME, "rb+");
    if (!fp)
    {
        printf("No records found yet.\n");
        return;
    }

    int id, found = 0;
    Student s;
    printf("Enter Student ID to update: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(Student), 1, fp))
    {
        if (s.id == id)
        {
            printf("Enter new Name: ");
            scanf(" %49[^\n]", s.name);
            printf("Enter new Age: ");
            scanf("%d", &s.age);
            printf("Enter new Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -(long)sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);
            found = 1;
            printf("Record updated successfully!\n");
            break;
        }
    }
    if (!found)
        printf("Student with ID %d not found.\n", id);
    fclose(fp);
}

void deleteStudent()
{
    FILE *fp = fopen(FILENAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!fp || !temp)
    {
        printf("No records found yet.\n");
        return;
    }

    int id, found = 0;
    Student s;
    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(Student), 1, fp))
    {
        if (s.id != id)
        {
            fwrite(&s, sizeof(Student), 1, temp);
        }
        else
        {
            found = 1;
        }
    }
    fclose(fp);
    fclose(temp);

    remove(FILENAME);
    rename("temp.dat", FILENAME);

    if (found)
        printf("Record deleted successfully!\n");
    else
        printf("Student with ID %d not found.\n", id);
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n===== Student Management System =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addStudent();
            break;
        case 2:
            displayStudents();
            break;
        case 3:
            searchStudent();
            break;
        case 4:
            updateStudent();
            break;
        case 5:
            deleteStudent();
            break;
        case 6:
            printf("Exiting program. Goodbye!\n");
            return 0;
        default:
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}