#include <stdio.h>
struct Student
{
    char name[50];
    int age;
    float grade;
};
void inputStudent(struct Student*s)
{
    printf("Enter name: ");
    fgets(s->name, sizeof(s->name), stdin);
    printf("Enter age: ");
    scanf("%d", &s->age);
    printf("Enter grade: ");
    scanf("%f", &s->grade);
    getchar();
}
float averageGrade(struct Student students[], int n)
{
    float sum = 0.0;
    for (int i = 0; i < n; i++)
    {
        sum += students[i].grade;
    }
    return (n > 0) ? (sum / n) : 0.0;
}
int main() {
    struct Student students[100];
    int n = 0;
    int choice;
    do {
        printf("\n======== Student Management ========\n");
        printf("1. Enter students\n");
        printf("2. Show student information\n");
        printf("3. Average grade of students\n");
        printf("0. Exit\n");
        printf("Your choice: ");
        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            choice = -1;
            continue;
        }
        getchar();
        switch (choice)
        {
        case 1:
            printf("Enter number of students: ");
            if (scanf("%d", &n) != 1 || n < 0 || n > 100) {
                printf("Invalid number of students.\n");
                n = 0;
            } else {
                getchar();
                for (int i = 0; i < n; i++)
                {
                    printf("\nStudent %d:\n", i + 1);
                    inputStudent(&students[i]);
                }
            }
            break;
            case 2:
            printf("students information:\n");
            for (int i = 0; i < n; i++)
            {
                printf("\nStudent %d:\n", i + 1);
                printf("Name: %s", students[i].name);
                printf("Age: %d\n", students[i].age);
                printf("Grade: %.2f\n", students[i].grade);
            }
            break;
        case 3:
            {
                float avg = averageGrade(students, n);
                printf("Average grade of students: %.2f\n", avg);
            }
            break;
        case 0:
            printf("Exiting the program.\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}