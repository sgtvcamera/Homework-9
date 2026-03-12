#include <iostream>
#include <string>
#include <algorithm> // For std::sort
#include <limits>    // For std::numeric_limits

using namespace std;

// ==========================================
//          INPUT VALIDATION HELPERS
// ==========================================

// Function to safely get an integer from the user
int getValidInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value; // Valid input
        }
        else {
            cout << "Invalid input. Please enter a valid integer.\n";
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
        }
    }
}

// Function to safely get a double from the user
double getValidDouble(string prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value; // Valid input
        }
        else {
            cout << "Invalid input. Please enter a valid number.\n";
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
        }
    }
}

// ==========================================
//               TASK 1
// ==========================================
void task1() {
    cout << "\n--- Task 1: Array Copying ---\n";
    const int SIZE1 = 5;
    const int SIZE2 = 10;

    int arr1[SIZE1] = { 4, -2, 0, 7, -5 };
    int arr2[SIZE1] = { 0, 3, -1, 8, 0 };
    int result[SIZE2];

    int index = 0;

    // 1. Add all elements > 0
    for (int i = 0; i < SIZE1; i++) if (arr1[i] > 0) result[index++] = arr1[i];
    for (int i = 0; i < SIZE1; i++) if (arr2[i] > 0) result[index++] = arr2[i];

    // 2. Add all elements == 0
    for (int i = 0; i < SIZE1; i++) if (arr1[i] == 0) result[index++] = arr1[i];
    for (int i = 0; i < SIZE1; i++) if (arr2[i] == 0) result[index++] = arr2[i];

    // 3. Add all elements < 0
    for (int i = 0; i < SIZE1; i++) if (arr1[i] < 0) result[index++] = arr1[i];
    for (int i = 0; i < SIZE1; i++) if (arr2[i] < 0) result[index++] = arr2[i];

    cout << "Resulting array: ";
    for (int i = 0; i < SIZE2; i++) {
        cout << result[i] << " ";
    }
    cout << "\n---------------------------------------\n";
}

// ==========================================
//               TASK 2
// ==========================================
void printDirectory(int icq[], string phones[], int size) {
    cout << "\n--- Directory ---\n";
    for (int i = 0; i < size; i++) {
        cout << "ICQ: " << icq[i] << "\tPhone: " << phones[i] << endl;
    }
    cout << "-----------------\n";
}

void task2() {
    const int SIZE = 5;
    int icq[SIZE] = { 12345, 54321, 11111, 98765, 33333 };
    string phones[SIZE] = { "050-123-45-67", "097-765-43-21", "063-111-22-33", "099-000-00-00", "067-555-44-33" };
    int choice;

    do {
        cout << "\n[Task 2 Menu: Directory]\n";
        cout << "1. Sort by ICQ numbers\n";
        cout << "2. Sort by phone numbers\n";
        cout << "3. Find record by ICQ\n";
        cout << "0. Return to main menu\n";

        // Using the safe input function
        choice = getValidInt("Your choice: ");

        switch (choice) {
        case 1:
            // Bubble sort by ICQ
            for (int i = 0; i < SIZE - 1; i++) {
                for (int j = 0; j < SIZE - i - 1; j++) {
                    if (icq[j] > icq[j + 1]) {
                        swap(icq[j], icq[j + 1]);
                        swap(phones[j], phones[j + 1]); // Sync phone swap
                    }
                }
            }
            cout << "Sorted by ICQ!\n";
            printDirectory(icq, phones, SIZE);
            break;
        case 2:
            // Bubble sort by Phone
            for (int i = 0; i < SIZE - 1; i++) {
                for (int j = 0; j < SIZE - i - 1; j++) {
                    if (phones[j] > phones[j + 1]) {
                        swap(phones[j], phones[j + 1]);
                        swap(icq[j], icq[j + 1]); // Sync ICQ swap
                    }
                }
            }
            cout << "Sorted by phones!\n";
            printDirectory(icq, phones, SIZE);
            break;
        case 3: {
            int target = getValidInt("Enter ICQ number to search: ");
            bool found = false;
            for (int i = 0; i < SIZE; i++) {
                if (icq[i] == target) {
                    cout << "Found! Index: " << i << " (Phone: " << phones[i] << ")\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Record not found.\n";
            break;
        }
        case 0:
            cout << "Returning to main menu...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}

// ==========================================
//               TASK 3
// ==========================================
// Binary search function
int binarySearch(double arr[], int size, double target) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

void printGrades(double arr[], int size) {
    cout << "Grades: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void task3() {
    const int SIZE = 10;
    double grades[SIZE];

    cout << "\n--- Task 3: Academic Performance ---\n";
    cout << "Enter 10 student grades:\n";
    for (int i = 0; i < SIZE; i++) {
        // Using the safe double input function
        grades[i] = getValidDouble("Grade " + to_string(i + 1) + ": ");
    }

    sort(grades, grades + SIZE);
    cout << "Grades successfully sorted.\n";

    int choice;
    do {
        cout << "\n[Task 3 Menu: Academic Performance]\n";
        cout << "1. Show grades\n";
        cout << "2. Retake exam\n";
        cout << "3. Check scholarship\n";
        cout << "0. Return to main menu\n";

        choice = getValidInt("Your choice: ");

        switch (choice) {
        case 1:
            printGrades(grades, SIZE);
            break;
        case 2: {
            double oldGrade = getValidDouble("Which grade do you want to retake? ");
            int index = binarySearch(grades, SIZE, oldGrade);

            if (index != -1) {
                double newGrade = getValidDouble("Grade found. Enter new grade: ");
                grades[index] = newGrade;
                sort(grades, grades + SIZE);
                cout << "Grade updated!\n";
            }
            else {
                cout << "No such grade in the list.\n";
            }
            break;
        }
        case 3: {
            double sum = 0;
            for (int i = 0; i < SIZE; i++) sum += grades[i];
            double average = sum / SIZE;

            cout << "Average score: " << average << endl;
            if (average >= 10.7) {
                cout << "Scholarship is GRANTED!\n";
            }
            else {
                cout << "Scholarship is NOT GRANTED.\n";
            }
            break;
        }
        case 0:
            cout << "Returning to main menu...\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// ==========================================
//               MAIN MENU
// ==========================================
int main() {
    int mainChoice;

    do {
        cout << "\n======= MAIN MENU =======\n";
        cout << "1. Task 1: Array Copying\n";
        cout << "2. Task 2: Directory\n";
        cout << "3. Task 3: Academic Performance\n";
        cout << "0. Exit program\n";
        cout << "=========================\n";

        // Safe input for the main menu
        mainChoice = getValidInt("Select a task: ");

        switch (mainChoice) {
        case 1:
            task1();
            break;
        case 2:
            task2();
            break;
        case 3:
            task3();
            break;
        case 0:
            cout << "Exiting program. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (mainChoice != 0);

    return 0;
}