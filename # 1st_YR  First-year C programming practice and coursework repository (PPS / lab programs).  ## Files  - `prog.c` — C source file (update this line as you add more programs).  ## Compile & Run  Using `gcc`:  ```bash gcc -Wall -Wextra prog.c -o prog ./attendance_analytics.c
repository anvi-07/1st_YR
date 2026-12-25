#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for attendance record
typedef struct {
    char studentID[20];
    char date[15];
    int status; // 1 for Present, 0 for Absent
} Attendance;

// Function declarations
void markAttendance();
void viewStudentAttendance();
void identifyDefaulters();
void generateAnalytics();

int main() {
    int choice;
    
    do {
        printf("\n=========================================\n");
        printf("   STUDENT ATTENDANCE & ANALYTICS SYSTEM\n");
        printf("=========================================\n");
        printf("1. Mark Attendance (Single / Bulk)\n");
        printf("2. View Student Attendance Percentage\n");
        printf("3. Identify Defaulters (Below Threshold)\n");
        printf("4. Generate Analytics (Lecture & Class Stats)\n");
        printf("5. Exit\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                markAttendance();
                break;
            case 2:
                viewStudentAttendance();
                break;
            case 3:
                identifyDefaulters();
                break;
            case 4:
                generateAnalytics();
                break;
            case 5:
                printf("\nExiting program. Thank you!\n");
                break;
            default:
                printf("\nInvalid choice! Please enter between 1 and 5.\n");
        }
    } while (choice != 5);

    return 0;
}

// 1. Function to mark attendance and store in file
void markAttendance() {
    FILE *fp = fopen("attendance_records.txt", "a");
    if (fp == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    int n, i;
    Attendance att;

    printf("\nEnter number of records to enter: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\nRecord %d:\n", i + 1);
        printf("Enter Student ID: ");
        scanf("%s", att.studentID);
        printf("Enter Date (DD-MM-YYYY): ");
        scanf("%s", att.date);
        printf("Enter Status (1 for Present, 0 for Absent): ");
        scanf("%d", &att.status);

        // Write structure data to text file
        fprintf(fp, "%s %s %d\n", att.studentID, att.date, att.status);
    }

    fclose(fp);
    printf("\nAttendance successfully recorded and saved to file!\n");
}

// 2. Function to view student-wise attendance percentage
void viewStudentAttendance() {
    FILE *fp = fopen("attendance_records.txt", "r");
    if (fp == NULL) {
        printf("\nNo attendance records found. Please mark attendance first.\n");
        return;
    }

    char targetID[20];
    printf("\nEnter Student ID to search: ");
    scanf("%s", targetID);

    Attendance att;
    int totalLectures = 0;
    int classesAttended = 0;

    // Read records line by line using pointers/file reading
    while (fscanf(fp, "%s %s %d", att.studentID, att.date, &att.status) == 3) {
        if (strcmp(att.studentID, targetID) == 0) {
            totalLectures++;
            if (att.status == 1) {
                classesAttended++;
            }
        }
    }
    fclose(fp);

    if (totalLectures == 0) {
        printf("\nNo records found for Student ID: %s\n", targetID);
    } else {
        float percentage = ((float)classesAttended / totalLectures) * 100.0;
        printf("\n--- Attendance Report for %s ---\n", targetID);
        printf("Total Lectures Recorded : %d\n", totalLectures);
        printf("Classes Attended        : %d\n", classesAttended);
        printf("Attendance Percentage   : %.2f%%\n", percentage);
    }
}

// 3. Function to identify defaulters below a threshold
void identifyDefaulters() {
    FILE *fp = fopen("attendance_records.txt", "r");
    if (fp == NULL) {
        printf("\nNo attendance records found.\n");
        return;
    }

    float threshold;
    printf("\nEnter minimum attendance threshold percentage (e.g., 75.0): ");
    scanf("%f", &threshold);

    // Dynamic memory allocation to load all records
    int capacity = 10;
    int count = 0;
    Attendance *records = (Attendance *)malloc(capacity * sizeof(Attendance));
    if (records == NULL) {
        printf("Memory allocation failed!\n");
        fclose(fp);
        return;
    }

    Attendance att;
    while (fscanf(fp, "%s %s %d", att.studentID, att.date, &att.status) == 3) {
        if (count >= capacity) {
            capacity += 10;
            Attendance *temp = (Attendance *)realloc(records, capacity * sizeof(Attendance));
            if (temp == NULL) {
                printf("Memory reallocation failed!\n");
                free(records);
                fclose(fp);
                return;
            }
            records = temp;
        }
        records[count++] = att;
    }
    fclose(fp);

    if (count == 0) {
        printf("\nNo records available to analyze.\n");
        free(records);
        return;
    }

    // Array to keep track of processed unique students
    char uniqueIDs[100][20];
    int uniqueCount = 0;
    int i, j;

    printf("\n--- Defaulters List (Below %.2f%%) ---\n", threshold);
    int defaulterFound = 0;

    for (i = 0; i < count; i++) {
        // Check if student ID is already processed
        int alreadyProcessed = 0;
        for (j = 0; j < uniqueCount; j++) {
            if (strcmp(uniqueIDs[j], records[i].studentID) == 0) {
                alreadyProcessed = 1;
                break;
            }
        }

        if (!alreadyProcessed) {
            strcpy(uniqueIDs[uniqueCount++], records[i].studentID);

            // Calculate total and present for this student
            int total = 0, present = 0;
            for (j = 0; j < count; j++) {
                if (strcmp(records[j].studentID, records[i].studentID) == 0) {
                    total++;
                    if (records[j].status == 1) present++;
                }
            }

            float percentage = ((float)present / total) * 100.0;
            if (percentage < threshold) {
                printf("Student ID: %s | Attendance: %.2f%% (%d/%d)\n", 
                       records[i].studentID, percentage, present, total);
                defaulterFound = 1;
            }
        }
    }

    if (!defaulterFound) {
        printf("No defaulters found! All students are above the threshold.\n");
    }

    free(records);
}

// 4. Function to generate overall analytics
void generateAnalytics() {
    FILE *fp = fopen("attendance_records.txt", "r");
    if (fp == NULL) {
        printf("\nNo attendance records found.\n");
        return;
    }

    // Dynamic memory allocation
    int capacity = 10;
    int count = 0;
    Attendance *records = (Attendance *)malloc(capacity * sizeof(Attendance));
    if (records == NULL) {
        printf("Memory allocation failed!\n");
        fclose(fp);
        return;
    }

    Attendance att;
    while (fscanf(fp, "%s %s %d", att.studentID, att.date, &att.status) == 3) {
        if (count >= capacity) {
            capacity += 10;
            Attendance *temp = (Attendance *)realloc(records, capacity * sizeof(Attendance));
            if (temp == NULL) {
                free(records);
                fclose(fp);
                return;
            }
            records = temp;
        }
        records[count++] = att;
    }
    fclose(fp);

    if (count == 0) {
        printf("\nNo records available for analytics.\n");
        free(records);
        return;
    }

    int totalEntries = count;
    int totalPresent = 0;
    int i, j;

    for (i = 0; i < count; i++) {
        if (records[i].status == 1) {
            totalPresent++;
        }
    }

    float overallAverage = ((float)totalPresent / totalEntries) * 100.0;

    printf("\n=========================================\n");
    printf("           ATTENDANCE ANALYTICS          \n");
    printf("=========================================\n");
    printf("Total Attendance Logs Recorded : %d\n", totalEntries);
    printf("Overall Average Class Attendance: %.2f%%\n", overallAverage);

    // Lecture-wise (Date-wise) breakdown
    printf("\n--- Date/Lecture-wise Attendance ---\n");
    char uniqueDates[100][15];
    int dateCount = 0;

    for (i = 0; i < count; i++) {
        int dateExists = 0;
        for (j = 0; j < dateCount; j++) {
            if (strcmp(uniqueDates[j], records[i].date) == 0) {
                dateExists = 1;
                break;
            }
        }
        if (!dateExists) {
            strcpy(uniqueDates[dateCount++], records[i].date);
        }
    }

    for (i = 0; i < dateCount; i++) {
        int dateTotal = 0, datePresent = 0;
        for (j = 0; j < count; j++) {
            if (strcmp(records[j].date, uniqueDates[i]) == 0) {
                dateTotal++;
                if (records[j].status == 1) datePresent++;
            }
        }
        float datePercentage = ((float)datePresent / dateTotal) * 100.0;
        printf("Date: %s | Present: %d/%d | Attendance: %.2f%%\n", 
               uniqueDates[i], datePresent, dateTotal, datePercentage);
    }

    free(records);
}
