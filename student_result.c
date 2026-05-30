#include <stdio.h>
#include <string.h>

#define MAX 100
#define SUBJECTS 10

struct Student {
    char name[50];
    int roll;
    int marks[SUBJECTS];
    int total;
    float average;
    char grade[10];
};

struct Student s[MAX];
int n = 0, subjects;

// Function declarations
void addStudents();
void calculate();
void sortStudents();
void display();
void searchStudent();
void showTopper();
void showFailed();
void saveToFile();

int main() {
    int choice;

    printf("===== STUDENT RESULT SYSTEM =====\n");

    printf("Enter number of subjects: ");
    scanf("%d", &subjects);

    while(1) {
        printf("\n------ MENU ------\n");
        printf("1. Add Students\n");
        printf("2. Calculate Result\n");
        printf("3. Display Results\n");
        printf("4. Search Student\n");
        printf("5. Show Topper\n");
        printf("6. Failed Students\n");
        printf("7. Save to File\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudents(); break;
            case 2: calculate(); break;
            case 3: display(); break;
            case 4: searchStudent(); break;
            case 5: showTopper(); break;
            case 6: showFailed(); break;
            case 7: saveToFile(); break;
            case 8: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}

// Add Students
void addStudents() {
    int i, j;

    printf("Enter number of students: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        printf("\nStudent %d\n", i + 1);

        printf("Name: ");
        scanf("%s", s[i].name);

        printf("Roll: ");
        scanf("%d", &s[i].roll);

        printf("Enter marks:\n");
        for(j = 0; j < subjects; j++) {
            printf("Subject %d: ", j + 1);
            scanf("%d", &s[i].marks[j]);
        }
    }
}

// Calculate Total, Average, Grade
void calculate() {
    int i, j;

    for(i = 0; i < n; i++) {
        s[i].total = 0;

        for(j = 0; j < subjects; j++) {
            s[i].total += s[i].marks[j];
        }

        s[i].average = (float)s[i].total / subjects;

        if(s[i].average >= 90)
            strcpy(s[i].grade, "A");
        else if(s[i].average >= 75)
            strcpy(s[i].grade, "B");
        else if(s[i].average >= 50)
            strcpy(s[i].grade, "C");
        else
            strcpy(s[i].grade, "Fail");
    }

    // Sort after calculation
    sortStudents();

    printf("Result calculated successfully!\n");
}

// Sorting (Descending by Total)
void sortStudents() {
    int i, j;
    struct Student temp;

    for(i = 0; i < n - 1; i++) {
        for(j = 0; j < n - i - 1; j++) {
            if(s[j].total < s[j + 1].total) {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }
}

// Display Results
void display() {
    int i, j;

    printf("\n===== RESULT SHEET =====\n");

    for(i = 0; i < n; i++) {
        printf("\nRank: %d\n", i + 1);
        printf("Name: %s\n", s[i].name);
        printf("Roll: %d\n", s[i].roll);

        printf("Marks: ");
        for(j = 0; j < subjects; j++) {
            printf("%d ", s[i].marks[j]);
        }

        printf("\nTotal: %d\n", s[i].total);
        printf("Average: %.2f\n", s[i].average);
        printf("Grade: %s\n", s[i].grade);
    }
}

// Search Student
void searchStudent() {
    int roll, i, found = 0;

    printf("Enter roll number to search: ");
    scanf("%d", &roll);

    for(i = 0; i < n; i++) {
        if(s[i].roll == roll) {
            printf("\nStudent Found:\n");
            printf("Name: %s\n", s[i].name);
            printf("Total: %d\n", s[i].total);
            printf("Grade: %s\n", s[i].grade);
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Student not found!\n");
}

// Show Topper
void showTopper() {
    if(n > 0) {
        printf("\nTopper: %s (Total: %d)\n", s[0].name, s[0].total);
    } else {
        printf("No data available!\n");
    }
}

// Show Failed Students
void showFailed() {
    int i, found = 0;

    printf("\nFailed Students:\n");

    for(i = 0; i < n; i++) {
        if(strcmp(s[i].grade, "Fail") == 0) {
            printf("%s (Total: %d)\n", s[i].name, s[i].total);
            found = 1;
        }
    }

    if(!found)
        printf("No failed students!\n");
}

// Save to File
void saveToFile() {
    FILE *fp = fopen("result.txt", "w");
    int i;

    if(fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "===== RESULT SHEET =====\n");

    for(i = 0; i < n; i++) {
        fprintf(fp, "\nRank %d\n", i + 1);
        fprintf(fp, "Name: %s\n", s[i].name);
        fprintf(fp, "Roll: %d\n", s[i].roll);
        fprintf(fp, "Total: %d\n", s[i].total);
        fprintf(fp, "Grade: %s\n", s[i].grade);
    }

    fclose(fp);

    printf("Results saved to result.txt\n");
}