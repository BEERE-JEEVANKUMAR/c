#include <stdio.h>
#include <string.h>

#define MAX 100

// Define a structure for Student
typedef struct {
    int rollNo;
    char name[50];
    float marks;
} Student;

Student students[MAX];
int n = 0; // current number of students

// Function prototypes
void insertStudent();
void deleteStudent();
void updateStudent();
void displayStudents();
int linearSearch(int rollNo);
void bubbleSortByMarks();
void selectionSortByRollNo();
void filterStudents(float threshold);
int binarySearch(int rollNo);
int interpolationSearch(int rollNo);

int main() {
    int choice;
    while(1) {
        printf("\n=== Student Record Manager ===\n");
        printf("1. Insert Student\n");
        printf("2. Delete Student\n");
        printf("3. Update Student\n");
        printf("4. Display Students\n");
        printf("5. Search by Roll No (Linear)\n");
        printf("6. Search by Roll No (Binary)\n");
        printf("7. Search by Roll No (Interpolation)\n");
        printf("8. Sort by Marks (Bubble Sort)\n");
        printf("9. Sort by Roll No (Selection Sort)\n");
        printf("10. Filter by Marks Threshold\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: insertStudent(); break;
            case 2: deleteStudent(); break;
            case 3: updateStudent(); break;
            case 4: displayStudents(); break;
            case 5: {
                int r;
                printf("Enter Roll No to search: ");
                scanf("%d", &r);
                int index = linearSearch(r);
                if(index != -1) printf("Found: %s, Marks: %.2f\n", students[index].name, students[index].marks);
                else printf("Student not found!\n");
                break;
            }
            case 6: {
                int r;
                printf("Enter Roll No to search: ");
                scanf("%d", &r);
                selectionSortByRollNo(); // Binary search requires sorted array
                int index = binarySearch(r);
                if(index != -1) printf("Found: %s, Marks: %.2f\n", students[index].name, students[index].marks);
                else printf("Student not found!\n");
                break;
            }
            case 7: {
                int r;
                printf("Enter Roll No to search: ");
                scanf("%d", &r);
                selectionSortByRollNo(); // Interpolation search requires sorted array
                int index = interpolationSearch(r);
                if(index != -1) printf("Found: %s, Marks: %.2f\n", students[index].name, students[index].marks);
                else printf("Student not found!\n");
                break;
            }
            case 8: bubbleSortByMarks(); displayStudents(); break;
            case 9: selectionSortByRollNo(); displayStudents(); break;
            case 10: {
                float threshold;
                printf("Enter marks threshold: ");
                scanf("%f", &threshold);
                filterStudents(threshold);
                break;
            }
            case 0: return 0;
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

// Function implementations

void insertStudent() {
    if(n >= MAX) {
        printf("Array is full!\n");
        return;
    }
    printf("Enter Roll No: "); scanf("%d", &students[n].rollNo);
    printf("Enter Name: "); scanf(" %[^\n]%*c", students[n].name); // allows spaces
    printf("Enter Marks: "); scanf("%f", &students[n].marks);
    n++;
    printf("Student added successfully!\n");
}

void deleteStudent() {
    int roll;
    printf("Enter Roll No to delete: ");
    scanf("%d", &roll);
    int index = linearSearch(roll);
    if(index == -1) {
        printf("Student not found!\n");
        return;
    }
    for(int i = index; i < n-1; i++) {
        students[i] = students[i+1];
    }
    n--;
    printf("Student deleted successfully!\n");
}

void updateStudent() {
    int roll;
    printf("Enter Roll No to update: ");
    scanf("%d", &roll);
    int index = linearSearch(roll);
    if(index == -1) {
        printf("Student not found!\n");
        return;
    }
    printf("Enter new Name: "); scanf(" %[^\n]%*c", students[index].name);
    printf("Enter new Marks: "); scanf("%f", &students[index].marks);
    printf("Student updated successfully!\n");
}

void displayStudents() {
    if(n == 0) {
        printf("No students to display!\n");
        return;
    }
    printf("\nRollNo\tName\t\tMarks\n");
    printf("-------------------------------\n");
    for(int i = 0; i < n; i++) {
        printf("%d\t%s\t\t%.2f\n", students[i].rollNo, students[i].name, students[i].marks);
    }
}

int linearSearch(int rollNo) {
    for(int i = 0; i < n; i++) {
        if(students[i].rollNo == rollNo) return i;
    }
    return -1;
}

void bubbleSortByMarks() {
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(students[j].marks < students[j+1].marks) { // descending
                Student temp = students[j];
                students[j] = students[j+1];
                students[j+1] = temp;
            }
        }
    }
    printf("Students sorted by marks (descending)!\n");
}

void selectionSortByRollNo() {
    for(int i = 0; i < n-1; i++) {
        int minIndex = i;
        for(int j = i+1; j < n; j++) {
            if(students[j].rollNo < students[minIndex].rollNo) minIndex = j;
        }
        if(minIndex != i) {
            Student temp = students[i];
            students[i] = students[minIndex];
            students[minIndex] = temp;
        }
    }
    printf("Students sorted by roll number!\n");
}

void filterStudents(float threshold) {
    int found = 0;
    printf("\nStudents with marks >= %.2f:\n", threshold);
    for(int i = 0; i < n; i++) {
        if(students[i].marks >= threshold) {
            printf("%d\t%s\t\t%.2f\n", students[i].rollNo, students[i].name, students[i].marks);
            found = 1;
        }
    }
    if(!found) printf("No students found above this threshold.\n");
}

int binarySearch(int rollNo) {
    int low = 0, high = n-1;
    while(low <= high) {
        int mid = low + (high - low) / 2;
        if(students[mid].rollNo == rollNo) return mid;
        else if(students[mid].rollNo < rollNo) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int interpolationSearch(int rollNo) {
    int low = 0, high = n-1;
    while(low <= high && rollNo >= students[low].rollNo && rollNo <= students[high].rollNo) {
        if(low == high) {
            if(students[low].rollNo == rollNo) return low;
            return -1;
        }
        int pos = low + ((float)(high - low) / (students[high].rollNo - students[low].rollNo)) * (rollNo - students[low].rollNo);
        if(students[pos].rollNo == rollNo) return pos;
        if(students[pos].rollNo < rollNo) low = pos + 1;
        else high = pos - 1;
    }
    return -1;
}
