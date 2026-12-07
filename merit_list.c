#include <stdio.h>

#define MAX 100

struct Student {
    int roll;
    char name[50];
    float marks;
};

struct Student s[MAX];
int n = 0;

void inputStudents() {
    printf("\nEnter number of students: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of students!\n");
        n = 0;
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("\nEnter details of Student %d\n", i + 1);

        printf("Roll Number: ");
        scanf("%d", &s[i].roll);

        printf("Name: ");
        scanf(" %49[^\n]", s[i].name);

        printf("Marks: ");
        scanf("%f", &s[i].marks);
    }
}

void displayStudents() {
    printf("\n========== STUDENT MERIT LIST ==========\n");

    printf("\nRoll No.\tName\t\tMarks\n");

    for (int i = 0; i < n; i++) {
        printf("%d\t\t%-15s %.2f\n",
               s[i].roll, s[i].name, s[i].marks);
    }
}

void swap(struct Student *a, struct Student *b) {
    struct Student temp = *a;
    *a = *b;
    *b = temp;
}

// Bubble Sort
void bubbleSort() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (s[j].marks < s[j + 1].marks) {
                swap(&s[j], &s[j + 1]);
            }
        }
    }
}

// Selection Sort
void selectionSort() {
    for (int i = 0; i < n - 1; i++) {
        int max = i;

        for (int j = i + 1; j < n; j++) {
            if (s[j].marks > s[max].marks) {
                max = j;
            }
        }

        swap(&s[i], &s[max]);
    }
}

// Insertion Sort
void insertionSort() {
    for (int i = 1; i < n; i++) {
        struct Student key = s[i];
        int j = i - 1;

        while (j >= 0 && s[j].marks < key.marks) {
            s[j + 1] = s[j];
            j--;
        }

        s[j + 1] = key;
    }
}

// Heap Sort
void heapify(int size, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && s[left].marks > s[largest].marks)
        largest = left;

    if (right < size && s[right].marks > s[largest].marks)
        largest = right;

    if (largest != i) {
        swap(&s[i], &s[largest]);
        heapify(size, largest);
    }
}

void heapSort() {
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(n, i);
    }

    for (int i = n - 1; i > 0; i--) {
        swap(&s[0], &s[i]);
        heapify(i, 0);
    }

    // Reverse for descending order
    for (int i = 0; i < n / 2; i++) {
        swap(&s[i], &s[n - i - 1]);
    }
}

int main() {
    int choice;

    printf("====================================\n");
    printf("     STUDENT MERIT LIST GENERATOR\n");
    printf("====================================\n");

    inputStudents();

    if (n == 0)
        return 0;

    do {
        printf("\n========== SORTING MENU ==========\n");
        printf("1. Bubble Sort\n");
        printf("2. Selection Sort\n");
        printf("3. Insertion Sort\n");
        printf("4. Heap Sort\n");
        printf("5. Display Merit List\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bubbleSort();
                printf("\nSorted using Bubble Sort.\n");
                displayStudents();
                break;

            case 2:
                selectionSort();
                printf("\nSorted using Selection Sort.\n");
                displayStudents();
                break;

            case 3:
                insertionSort();
                printf("\nSorted using Insertion Sort.\n");
                displayStudents();
                break;

            case 4:
                heapSort();
                printf("\nSorted using Heap Sort.\n");
                displayStudents();
                break;

            case 5:
                displayStudents();
                break;

            case 6:
                printf("\nProgram Closed Successfully!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 6);

    return 0;
}
