// main.cpp
// COMP 205 - Project_4 (Ogrenci Kayit and Grading System)
// loads records at startup, runs the menu loop, and saves to file on exit

#include <cstdio>
#include "student.h"

/*
 * printMenu
 * ne yapar : dısplays all menu options for the student grading system
 * parametre : none
 * return : nothing
 */
static void printMenu(void)
{
    printf("\n======= COMP205 Student Records & Grading System =======\n");
    printf(" 1. Add a student\n");
    printf(" 2. Delete / update a student (by ID)\n");
    printf(" 3. Enter grades & compute weighted average / letter\n");
    printf(" 4. List students (sorted by surname or average)\n");
    printf(" 5. Class statistics & letter grade distribution\n");
    printf(" 6. Find youngest and oldest student\n");
    printf(" 7. Save to / load from file\n");
    printf(" 8. Struct copy (= vs memcpy) & sizeof test\n");
    printf(" 0. Save and exit\n");
    printf("========================================================\n");
}

/*
 * main
 * ne yapar : preloads starter students (or loads saved file if present),
 *               dispatches menu actions, and saves records to text file on exit
 * parametre : none
 * return : 0
 */
int main(void)
{
    Course course;
    Course loaded;
    int choice;

    // first preload >= 3 students with struct initializer lists
    preloadStudents(&course);

    // if a saved text file already exists from an earlier session, load it
    if (loadCourseFromFile(&loaded, DEFAULT_FILE) && loaded.count > 0) {
        course = loaded;
        printf("[Startup] Loaded %d student(s) from '%s'.\n",
               course.count, DEFAULT_FILE);
    } else {
        printf("[Startup] Preloaded %d starter students into %s.\n",
               course.count, course.code);
    }

    do {
        printMenu();
        choice = readInt("Choice: ");

        switch (choice) {
        case 1:
            addStudent(&course);
            break;
        case 2:
            deleteOrUpdateStudent(&course);
            break;
        case 3:
            enterStudentGrades(&course);
            break;
        case 4:
            listStudentsSorted(&course);
            break;
        case 5:
            showStatistics(&course);
            break;
        case 6:
            showYoungestAndOldest(&course);
            break;
        case 7:
            fileMenu(&course);
            break;
        case 8:
            testCopyAndSizeof(&course);
            break;
        case 0:
            if (saveCourseToFile(&course, DEFAULT_FILE)) {
                printf("Saved %d student(s) to '%s'. Goodbye!\n",
                       course.count, DEFAULT_FILE);
            }
            break;
        default:
            printf("Invalid choice! Please select 0-8.\n");
            break;
        }
    } while (choice != 0);

    return 0;
}
