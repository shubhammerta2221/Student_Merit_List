# Student Merit List Generator

A simple **console-based Student Merit List Generator** written in the C
programming language. The program accepts student details and marks,
sorts students in descending order of marks, and displays the merit
list.

## Project Details

-   **Project Name:** Student Merit List Generator
-   **Project ID:** 25EACAD099
-   **Language:** C
-   **Application Type:** Console-based (no GUI)

## Features

-   Enter student roll number, name, and marks.
-   Display the student merit list.
-   Sort students by marks in descending order using four sorting
    algorithms:
    1.  Bubble Sort
    2.  Selection Sort
    3.  Insertion Sort
    4.  Heap Sort

## Requirements

-   A C compiler such as GCC, or an online C compiler.
-   For local compilation, GCC must be installed and available in PATH.

## How to Run

### Option 1: Online compiler

1.  Open an online C compiler such as OnlineGDB.
2.  Select **C** as the language.
3.  Copy the complete source code from the section below into the
    editor.
4.  Click **Run**.

### Option 2: VS Code / Terminal (Windows)

Save the code in a file named `merit_list.c`, open the terminal in that
folder, and run:

``` bash
gcc merit_list.c -o merit_list
```

Then run the program:

``` powershell
.\merit_list.exe
```

> If `gcc` is not recognized, install a C compiler and configure its
> `bin` folder in the Windows PATH. If your computer's Application
> Control policy blocks the generated `.exe`, use an approved
> compiler/environment or an online C compiler.

## Complete Source Code

``` c
#include <stdio.h>

#define MAX 100

struct Student {
    int roll;
    char name[50];
    float marks;
};

void inputStudents(struct Student s[], int n) {
    int i;

    for (i = 0; i < n; i++) {
        printf("\\nEnter details of student %d\\n", i + 1);

        printf("Enter roll number: ");
        scanf("%d", &s[i].roll);

        printf("Enter name (without spaces): ");
        scanf("%49s", s[i].name);

        printf("Enter marks: ");
        scanf("%f", &s[i].marks);
    }
}

void displayStudents(struct Student s[], int n) {
    int i;

    printf("\\n========== STUDENT MERIT LIST ==========\\n");
    printf("%-10s %-20s %-10s\\n", "Roll No.", "Name", "Marks");
    printf("----------------------------------------\\n");

    for (i = 0; i < n; i++) {
        printf("%-10d %-20s %-10.2f\\n",
               s[i].roll, s[i].name, s[i].marks);
    }
}

void swap(struct Student *a, struct Student *b) {
    struct Student temp = *a;
    *a = *b;
    *b = temp;
}

/* Bubble Sort: descending order */
void bubbleSort(struct Student s[], int n) {
    int i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (s[j].marks < s[j + 1].marks) {
                swap(&s[j], &s[j + 1]);
            }
        }
    }
}

/* Selection Sort: descending order */
void selectionSort(struct Student s[], int n) {
    int i, j, maxIndex;

    for (i = 0; i < n - 1; i++) {
        maxIndex = i;

        for (j = i + 1; j < n; j++) {
            if (s[j].marks > s[maxIndex].marks) {
                maxIndex = j;
            }
        }

        if (maxIndex != i) {
            swap(&s[i], &s[maxIndex]);
        }
    }
}

/* Insertion Sort: descending order */
void insertionSort(struct Student s[], int n) {
    int i, j;
    struct Student key;

    for (i = 1; i < n; i++) {
        key = s[i];
        j = i - 1;

        while (j >= 0 && s[j].marks < key.marks) {
            s[j + 1] = s[j];
            j--;
        }

        s[j + 1] = key;
    }
}

/* Min-heap helper used by Heap Sort to get descending order */
void heapify(struct Student s[], int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && s[left].marks < s[smallest].marks) {
        smallest = left;
    }

    if (right < n && s[right].marks < s[smallest].marks) {
        smallest = right;
    }

    if (smallest != i) {
        swap(&s[i], &s[smallest]);
        heapify(s, n, smallest);
    }
}

/* Heap Sort: descending order */
void heapSort(struct Student s[], int n) {
    int i;

    /* Build a min heap */
    for (i = n / 2 - 1; i >= 0; i--) {
        heapify(s, n, i);
    }

    /* Move the smallest element to the end repeatedly */
    for (i = n - 1; i > 0; i--) {
        swap(&s[0], &s[i]);
        heapify(s, i, 0);
    }
}

int main(void) {
    struct Student students[MAX];
    int n, choice;

    printf("===== STUDENT MERIT LIST GENERATOR =====\\n");

    printf("Enter number of students (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid number of students.\\n");
        return 1;
    }

    inputStudents(students, n);

    printf("\\nChoose sorting algorithm:\\n");
    printf("1. Bubble Sort\\n");
    printf("2. Selection Sort\\n");
    printf("3. Insertion Sort\\n");
    printf("4. Heap Sort\\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid choice.\\n");
        return 1;
    }

    switch (choice) {
        case 1:
            bubbleSort(students, n);
            printf("\\nSorted using Bubble Sort.\\n");
            break;

        case 2:
            selectionSort(students, n);
            printf("\\nSorted using Selection Sort.\\n");
            break;

        case 3:
            insertionSort(students, n);
            printf("\\nSorted using Insertion Sort.\\n");
            break;

        case 4:
            heapSort(students, n);
            printf("\\nSorted using Heap Sort.\\n");
            break;

        default:
            printf("Invalid choice. Using Bubble Sort by default.\\n");
            bubbleSort(students, n);
    }

    displayStudents(students, n);

    return 0;
}
```

## Sample Output

``` text
===== STUDENT MERIT LIST GENERATOR =====
Enter number of students (1-100): 3

Enter details of student 1
Enter roll number: 101
Enter name (without spaces): Aman
Enter marks: 78

Enter details of student 2
Enter roll number: 102
Enter name (without spaces): Riya
Enter marks: 92

Enter details of student 3
Enter roll number: 103
Enter name (without spaces): Karan
Enter marks: 85

Choose sorting algorithm:
1. Bubble Sort
2. Selection Sort
3. Insertion Sort
4. Heap Sort
Enter your choice: 1

Sorted using Bubble Sort.

========== STUDENT MERIT LIST ==========
Roll No.   Name                 Marks
----------------------------------------
102        Riya                 92.00
103        Karan                85.00
101        Aman                 78.00
```

## Notes

-   Enter names without spaces (for example, `Aman` or `Riya`).
-   The program supports up to 100 students.
-   Students are arranged from highest marks to lowest marks.
-   If two students have equal marks, their relative order may depend on
    the selected sorting algorithm.

## Author

Shubham Sharma
