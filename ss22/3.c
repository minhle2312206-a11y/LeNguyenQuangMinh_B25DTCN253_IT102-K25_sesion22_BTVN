#include <stdio.h>
#include <string.h>

#define MAX 100

// Date structure
typedef struct {
    int day;
    int month;
    int year;
} Date;

// Student structure
typedef struct {
    char studentID[20];
    char fullName[50];
    Date birthDate;
    char address[100];
    char phone[20];
} Student;

// Input one student
void inputStudent(Student *st) {
    printf("Enter student ID: ");
    fflush(stdin); fgets(st->studentID, sizeof(st->studentID), stdin);
    st->studentID[strcspn(st->studentID, "\n")] = 0;

    printf("Enter full name: ");
    fflush(stdin); fgets(st->fullName, sizeof(st->fullName), stdin);
    st->fullName[strcspn(st->fullName, "\n")] = 0;

    printf("Enter birth date (dd mm yyyy): ");
    scanf("%d %d %d", &st->birthDate.day, &st->birthDate.month, &st->birthDate.year);

    printf("Enter address: ");
    fflush(stdin); fgets(st->address, sizeof(st->address), stdin);
    st->address[strcspn(st->address, "\n")] = 0;

    printf("Enter phone: ");
    fflush(stdin); fgets(st->phone, sizeof(st->phone), stdin);
    st->phone[strcspn(st->phone, "\n")] = 0;
}

// Display one student
void displayStudent(Student st) {
    printf("\nID: %s\nName: %s\nBirth: %02d/%02d/%04d\nAddress: %s\nPhone: %s\n",
           st.studentID, st.fullName,
           st.birthDate.day, st.birthDate.month, st.birthDate.year,
           st.address, st.phone);
}

// Add student to the end of list
void addStudent(Student list[], int *n) {
    printf("\n--- Add Student ---\n");
    inputStudent(&list[*n]);
    (*n)++;
}

// Find position by student ID
int findByID(Student list[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(list[i].studentID, id) == 0)
            return i;
    }
    return -1;
}

// Delete student by ID
void deleteStudent(Student list[], int *n) {
    char id[20];
    printf("Enter student ID to delete: ");
    fflush(stdin); fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int pos = findByID(list, *n, id);
    if (pos == -1) {
        printf("Student not found!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++)
        list[i] = list[i + 1];

    (*n)--;
    printf("Deleted successfully!\n");
}

// Update student by ID
void updateStudent(Student list[], int n) {
    char id[20];
    printf("Enter student ID to update: ");
    fflush(stdin); fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int pos = findByID(list, n, id);
    if (pos == -1) {
        printf("Student not found!\n");
        return;
    }

    printf("\n--- Update Student ---\n");
    inputStudent(&list[pos]);
    printf("Updated successfully!\n");
}

// Sort students by name A–Z
void sortByName(Student list[], int n) {
    Student temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(list[i].fullName, list[j].fullName) > 0) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
    printf("Sorted successfully!\n");
}

// Search student by ID
void searchStudent(Student list[], int n) {
    char id[20];
    printf("Enter student ID to search: ");
    fflush(stdin); fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int pos = findByID(list, n, id);
    if (pos == -1)
        printf("Student not found!\n");
    else {
        printf("\n--- Student Found ---\n");
        displayStudent(list[pos]);
    }
}

// MAIN PROGRAM
int main() {
    Student list[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n=========== STUDENT MANAGEMENT MENU ===========\n");
        printf("1. Enter student list\n");
        printf("2. Display student list\n");
        printf("3. Add student to the end\n");
        printf("4. Delete student by ID\n");
        printf("5. Update student by ID\n");
        printf("6. Sort students by name (A-Z)\n");
        printf("7. Search student by ID\n");
        printf("8. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of students: ");
                scanf("%d", &n);
                for (int i = 0; i < n; i++) {
                    printf("\n--- Student %d ---\n", i + 1);
                    inputStudent(&list[i]);
                }
                break;

            case 2:
                printf("\n--- Student List ---\n");
                for (int i = 0; i < n; i++)
                    displayStudent(list[i]);
                break;

            case 3: addStudent(list, &n); break;
            case 4: deleteStudent(list, &n); break;
            case 5: updateStudent(list, n); break;
            case 6: sortByName(list, n); break;
            case 7: searchStudent(list, n); break;

            case 8:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 8);

    return 0;
}
