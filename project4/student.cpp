// student.cpp
// COMP 205 - Project_4 (Öğrenci Kayit and Grading System)
// implementation of student management, sorting, stats and file I/O functions

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "student.h"

/* ================= input helpers ================= */

/*
 * clearInputBuffer
 * ne yapar : discards leftover chars on the current line until '\n' or EOF
 * parametre : none
 * return : nothing
 */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // skip leftover input
    }
}

/*
 * readInt
 * ne yapar : prints prompt and safely reads an int with scanf.
 *               if user types letters, warns and asks again without crashing
 * parametre : prompt - message shown to user
 * return : valid integer entered by user
 */
int readInt(const char *prompt)
{
    int val = 0;
    int res;

    do {
        printf("%s", prompt);
        res = scanf("%d", &val);
        if (res == EOF) {
            printf("\nEnd of input. Exiting.\n");
            exit(0);
        }
        clearInputBuffer();
        if (res != 1) {
            printf("Invalid input! Please enter an integer.\n");
        }
    } while (res != 1);

    return val;
}

/*
 * readIntInRange
 * ne yapar : keeps asking with readInt until value is inside [min, max]
 * parametre : prompt - text to show, min / max - allowed range
 * return : integer between min and max
 */
int readIntInRange(const char *prompt, int min, int max)
{
    int val = readInt(prompt);
    while (val < min || val > max) {
        printf("Please enter a value between %d and %d.\n", min, max);
        val = readInt(prompt);
    }
    return val;
}

/*
 * readFloatInRange
 * ne yapar : safely reads a float (for grades) and checks [min, max] bounds
 * parametre : prompt - text to show, min / max - allowed range (e.g. 0..100)
 * return : valid float in [min, max]
 */
float readFloatInRange(const char *prompt, float min, float max)
{
    float val = 0.0f;
    int res;

    while (true) {
        printf("%s", prompt);
        res = scanf("%f", &val);
        if (res == EOF) {
            printf("\nEnd of input. Exiting.\n");
            exit(0);
        }
        clearInputBuffer();
        if (res != 1) {
            printf("Invalid input! Please enter a number.\n");
        } else if (val < min || val > max) {
            printf("Grade must be between %.1f and %.1f.\n", min, max);
        } else {
            return val;
        }
    }
}

/*
 * readText
 * ne yapar: reads a non-empty text line using fgets (prevents buffer overflow).
 *               replaces '|' with space so file delimiter never breaks
 * parametre : prompt - text to show, buf - destination char array, size - max size
 * return : nothing
 */
void readText(const char *prompt, char buf[], int size)
{
    char *nl;
    int i;

    do {
        printf("%s", prompt);
        if (fgets(buf, size, stdin) == NULL) {
            printf("\nEnd of input. Exiting.\n");
            exit(0);
        }
        nl = strchr(buf, '\n');
        if (nl != NULL) {
            *nl = '\0';
        } else {
            clearInputBuffer();
        }

        // '|' dosyada ayırıcı olarak kullanıldığı için boşluğa çeviriyoruz
        for (i = 0; buf[i] != '\0'; i++) {
            if (buf[i] == '|') {
                buf[i] = ' ';
            }
        }

        if (buf[0] == '\0') {
            printf("Input cannot be empty, try again.\n");
        }
    } while (buf[0] == '\0');
}

/*
 * daysInMonth
 * ne yapar : returns max day count for a given month and year (handles leap year)
 * parametre : month (1-12), year
 * return      : number of days in that month
 */
static int daysInMonth(int month, int year)
{
    const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap;

    if (month == 2) {
        leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        return leap ? 29 : 28;
    }
    return days[month - 1];
}

/*
 * readDate
 * ne yapar : reads a valid birth date (year, month, day) from user
 * parametre : none
 * return      : validated Date struct
 */
Date readDate(void)
{
    Date d;
    int maxDay;

    d.year = readIntInRange("  Birth year  (1960-2015): ", 1960, 2015);
    d.month = readIntInRange("  Birth month (1-12)     : ", 1, 12);
    maxDay = daysInMonth(d.month, d.year);
    d.day = readIntInRange("  Birth day              : ", 1, maxDay);
    return d;
}

/* ================= helpers & core logic ================= */

/*
 * toLowerChar
 * ne yapar : converts uppercase ASCII letter to lowercase for sorting
 * parametre : c - input char
 * return      : lowercase char
 */
static char toLowerChar(char c)
{
    if (c >= 'A' && c <= 'Z') {
        return (char)(c + ('a' - 'A'));
    }
    return c;
}

/*
 * strCompareNoCase
 * ne yapar : case-insensitive string comparison for sorting surnames
 * parametre : a, b - null-terminated strings
 * return      : <0 if a < b, 0 if equal, >0 if a > b
 */
static int strCompareNoCase(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        char ca = toLowerChar(*a);
        char cb = toLowerChar(*b);
        if (ca != cb) {
            return ca - cb;
        }
        a++;
        b++;
    }
    return toLowerChar(*a) - toLowerChar(*b);
}

/*
 * compareDates
 * ne yapar : compares two Date structs chronologically (year -> month -> day).
 *               smaller date means born earlier (older student)
 * parametre : d1, d2 - Date structs passed by value
 * return      : negative if d1 < d2, 0 if same date, positive if d1 > d2
 */
int compareDates(Date d1, Date d2)
{
    if (d1.year != d2.year) {
        return d1.year - d2.year;
    }
    if (d1.month != d2.month) {
        return d1.month - d2.month;
    }
    return d1.day - d2.day;
}

/*
 * findStudentById
 * ne yapar : linear search in course->list for a matching student id
 * parametre : c - pointer to Course (const, read-only), id - target student id
 * return      : array index if found, -1 otherwise
 */
int findStudentById(const Course *c, int id)
{
    int i;
    for (i = 0; i < c->count; i++) {
        if (c->list[i].id == id) {
            return i;
        }
    }
    return -1;
}

/*
 * assignLetterGrade
 * ne yapar : maps numeric average (0-100) to a 2-char letter grade (AA..FF)
 * parametre : avg - weighted average, letter - output char[3] buffer
 * return      : nothing
 */
static void assignLetterGrade(float avg, char letter[3])
{
    if (avg >= 90.0f) {
        strcpy(letter, "AA");
    } else if (avg >= 85.0f) {
        strcpy(letter, "BA");
    } else if (avg >= 80.0f) {
        strcpy(letter, "BB");
    } else if (avg >= 75.0f) {
        strcpy(letter, "CB");
    } else if (avg >= 70.0f) {
        strcpy(letter, "CC");
    } else if (avg >= 65.0f) {
        strcpy(letter, "DC");
    } else if (avg >= 60.0f) {
        strcpy(letter, "DD");
    } else if (avg >= 50.0f) {
        strcpy(letter, "FD");
    } else {
        strcpy(letter, "FF");
    }
}

/*
 * computeGrades
 * ne yapar : calculates weighted average using const GRADE_WEIGHTS array
 *               and updates s->average and s->letter. takes Student* by address
 * parametre : s - pointer to Student to modify
 * return      : nothing
 */
void computeGrades(Student *s)
{
    float sum = 0.0f;
    int i;

    for (i = 0; i < NUM_GRADES; i++) {
        sum += s->grades[i] * GRADE_WEIGHTS[i];
    }
    s->average = sum;
    assignLetterGrade(s->average, s->letter);
}

/*
 * printStudent
 * ne yapar : prints one student row in formatted columns.
 *               only reads the struct, so it takes Student BY VALUE (project rule)
 * parametre : s - Student struct (copy on stack)
 * return      : nothing
 */
void printStudent(Student s)
{
    printf("%-6d %-14s %-14s %02d/%02d/%04d  %5.1f %5.1f %5.1f %5.1f %5.1f  %6.2f  %-2s\n",
           s.id, s.name, s.surname,
           s.birth.day, s.birth.month, s.birth.year,
           s.grades[0], s.grades[1], s.grades[2], s.grades[3], s.grades[4],
           s.average, s.letter);
}

/*
 * printCourseTable
 * ne yapar : prints table header and calls printStudent() for every record
 * parametre : c - const pointer to Course
 * return      : nothing
 */
void printCourseTable(const Course *c)
{
    int i;

    if (c->count == 0) {
        printf("No student records in %s.\n", c->code);
        return;
    }

    printf("\nCourse: %s (%d student(s))\n", c->code, c->count);
    printf("%-6s %-14s %-14s %-10s  %5s %5s %5s %5s %5s  %6s  %s\n",
           "ID", "Name", "Surname", "BirthDate",
           "MT1", "MT2", "HW1", "HW2", "FINAL", "AVG", "LG");
    printf("--------------------------------------------------------------------------"
           "------------------\n");
    for (i = 0; i < c->count; i++) {
        printStudent(c->list[i]);       // passed by value
    }
}

/*
 * preloadStudents
 * ne yapar : initializes the course with 4 starter students using C/C++
 *               struct initializer lists (requirement: at least 3 at startup)
 * parametre : c - pointer to Course to populate
 * return      : nothing
 */
void preloadStudents(Course *c)
{
    int i;

    strcpy(c->code, "COMP205");
    c->count = 0;

    // struct initializer list ile başlangıç öğrencileri (en az 3 istendi)
    Student s1 = {101, "Ali",    "Yilmaz", {14, 5, 2004}, {78.0f, 82.0f, 90.0f, 85.0f, 80.0f}, 0.0f, ""};
    Student s2 = {102, "Zeynep", "Kaya",   {3, 11, 2005}, {92.0f, 88.0f, 95.0f, 100.0f, 94.0f}, 0.0f, ""};
    Student s3 = {103, "Mehmet", "Demir",  {27, 1, 2003}, {55.0f, 60.0f, 70.0f, 65.0f, 58.0f}, 0.0f, ""};
    Student s4 = {104, "Elif",   "Aydin",  {19, 8, 2004}, {40.0f, 45.0f, 50.0f, 60.0f, 42.0f}, 0.0f, ""};

    c->list[c->count++] = s1;
    c->list[c->count++] = s2;
    c->list[c->count++] = s3;
    c->list[c->count++] = s4;

    for (i = 0; i < c->count; i++) {
        computeGrades(&c->list[i]);
    }
}

/* ================= menu functions ================= */

/*
 * addStudent  (menu 1)
 * ne yapar : adds a new student if capacity is not full and id is unique.
 *               initializes grades to 0 (can be entered right away or in menu 3)
 * parametre : c - pointer to Course
 * return      : nothing
 */
void addStudent(Course *c)
{
    Student s;
    int i, enterNow;

    if (c->count >= MAX_STUDENTS) {
        printf("Warning: course capacity (%d) is full! Cannot add more students.\n",
               MAX_STUDENTS);
        return;
    }

    s.id = readIntInRange("Student ID (1-999999): ", 1, 999999);
    if (findStudentById(c, s.id) != -1) {
        printf("Error: a student with ID %d already exists!\n", s.id);
        return;
    }

    readText("Name    : ", s.name, NAME_LEN);
    readText("Surname : ", s.surname, NAME_LEN);
    s.birth = readDate();

    for (i = 0; i < NUM_GRADES; i++) {
        s.grades[i] = 0.0f;
    }
    computeGrades(&s);

    enterNow = readIntInRange("Enter grades now? (1 = Yes, 0 = Later): ", 0, 1);
    if (enterNow == 1) {
        updateGrades(&s);
    }

    c->list[c->count++] = s;            // struct assignment with =
    printf("Student %d (%s %s) added successfully.\n", s.id, s.name, s.surname);
}

/*
 * deleteOrUpdateStudent  (menu 2)
 * ne yapar : finds a student by id, then lets user either update info
 *               (name, surname, birth date) or delete the record by shifting array
 * parametre : c - pointer to Course
 * return      : nothing
 */
void deleteOrUpdateStudent(Course *c)
{
    int id, idx, action, i;

    if (c->count == 0) {
        printf("Course list is empty.\n");
        return;
    }

    id = readInt("Enter student ID to update/delete: ");
    idx = findStudentById(c, id);
    if (idx == -1) {
        printf("Error: student with ID %d not found.\n", id);
        return;
    }

    printf("Found: ");
    printStudent(c->list[idx]);

    action = readIntInRange("Select action (1 = Update info, 2 = Delete student, 0 = Cancel): ",
                            0, 2);
    if (action == 1) {
        readText("New name    : ", c->list[idx].name, NAME_LEN);
        readText("New surname : ", c->list[idx].surname, NAME_LEN);
        c->list[idx].birth = readDate();
        printf("Student %d updated.\n", id);
    } else if (action == 2) {
        // silinen elemandan sonrakileri bir sola kaydır
        for (i = idx; i < c->count - 1; i++) {
            c->list[i] = c->list[i + 1];
        }
        c->count--;
        printf("Student %d deleted.\n", id);
    } else {
        printf("Cancelled.\n");
    }
}

/*
 * updateGrades
 * ne yapar : reads 5 grades (2 midterms, 2 homeworks, 1 final) into Student*
 *               and recalculates weighted average + letter grade.
 *               takes Student* BY ADDRESS because it modifies the struct
 * parametre : s - pointer to Student
 * return      : nothing
 */
void updateGrades(Student *s)
{
    s->grades[0] = readFloatInRange("  Midterm 1  (20%, 0-100): ", 0.0f, 100.0f);
    s->grades[1] = readFloatInRange("  Midterm 2  (20%, 0-100): ", 0.0f, 100.0f);
    s->grades[2] = readFloatInRange("  Homework 1 (10%, 0-100): ", 0.0f, 100.0f);
    s->grades[3] = readFloatInRange("  Homework 2 (10%, 0-100): ", 0.0f, 100.0f);
    s->grades[4] = readFloatInRange("  Final exam (40%, 0-100): ", 0.0f, 100.0f);

    computeGrades(s);
    printf("Updated -> Weighted Average: %.2f, Letter Grade: %s\n",
           s->average, s->letter);
}

/*
 * enterStudentGrades  (menu 3)
 * ne yapar : searches student by id and calls updateGrades(&student)
 * parametre : c - pointer to Course
 * return      : nothing
 */
void enterStudentGrades(Course *c)
{
    int id, idx;

    if (c->count == 0) {
        printf("Course list is empty.\n");
        return;
    }

    id = readInt("Enter student ID to enter grades: ");
    idx = findStudentById(c, id);
    if (idx == -1) {
        printf("Error: student with ID %d not found.\n", id);
        return;
    }

    printf("Entering grades for %s %s (ID %d):\n",
           c->list[idx].name, c->list[idx].surname, c->list[idx].id);
    updateGrades(&c->list[idx]);        // pass by address (Student *)
}

/*
 * sortStudents
 * ne yapar : selection sort on Student array (our own sort, no std::sort).
 *               mode 1 = alphabetical by surname (tie-break by name),
 *               mode 2 = descending by average. structs are swapped using '='
 * parametre : arr - array of Student, n - element count, mode - 1 or 2
 * return      : nothing
 */
static void sortStudents(Student arr[], int n, int mode)
{
    int i, j, best;
    Student temp;

    for (i = 0; i < n - 1; i++) {
        best = i;
        for (j = i + 1; j < n; j++) {
            bool takeJ = false;

            if (mode == 1) {
                int cmp = strCompareNoCase(arr[j].surname, arr[best].surname);
                if (cmp < 0 ||
                    (cmp == 0 && strCompareNoCase(arr[j].name, arr[best].name) < 0)) {
                    takeJ = true;
                }
            } else {
                if (arr[j].average > arr[best].average) {
                    takeJ = true;
                }
            }

            if (takeJ) {
                best = j;
            }
        }

        if (best != i) {
            // swap whole Student structs using '=' operator as required
            temp = arr[i];
            arr[i] = arr[best];
            arr[best] = temp;
        }
    }
}

/*
 * listStudentsSorted  (menu 4)
 * ne yapar : asks sort criterion (surname or average), sorts the records
 *               and displays the formatted table
 * parametre : c - pointer to Course
 * return      : nothing
 */
void listStudentsSorted(Course *c)
{
    int mode;

    if (c->count == 0) {
        printf("Course list is empty.\n");
        return;
    }

    mode = readIntInRange("Sort by (1 = Surname A-Z, 2 = Average high-to-low): ", 1, 2);
    sortStudents(c->list, c->count, mode);
    printCourseTable(c);
}

/*
 * showStatistics  (menu 5)
 * ne yapar : computes class average, highest & lowest average, standard
 *               deviation, and letter grade distribution (AA..FF)
 * parametre : c - const pointer to Course
 * return      : nothing
 */
void showStatistics(const Course *c)
{
    const char *letters[9] = {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"};
    int dist[9] = {0};
    float sum = 0.0f, mean, varianceSum = 0.0f, stdDev;
    int minIdx = 0, maxIdx = 0;
    int i, k;

    if (c->count == 0) {
        printf("Course list is empty. Cannot compute statistics.\n");
        return;
    }

    for (i = 0; i < c->count; i++) {
        float avg = c->list[i].average;
        sum += avg;
        if (avg > c->list[maxIdx].average) {
            maxIdx = i;
        }
        if (avg < c->list[minIdx].average) {
            minIdx = i;
        }
        for (k = 0; k < 9; k++) {
            if (strcmp(c->list[i].letter, letters[k]) == 0) {
                dist[k]++;
                break;
            }
        }
    }

    mean = sum / (float)c->count;
    for (i = 0; i < c->count; i++) {
        float diff = c->list[i].average - mean;
        varianceSum += diff * diff;
    }
    stdDev = (float)sqrt((double)varianceSum / (double)c->count);

    printf("\n--- Course Statistics (%s) ---\n", c->code);
    printf("Total students     : %d\n", c->count);
    printf("Class average      : %.2f\n", mean);
    printf("Highest average    : %.2f (%s %s, ID %d)\n",
           c->list[maxIdx].average, c->list[maxIdx].name,
           c->list[maxIdx].surname, c->list[maxIdx].id);
    printf("Lowest average     : %.2f (%s %s, ID %d)\n",
           c->list[minIdx].average, c->list[minIdx].name,
           c->list[minIdx].surname, c->list[minIdx].id);
    printf("Standard deviation : %.2f\n", stdDev);

    printf("\nLetter grade distribution:\n");
    for (k = 0; k < 9; k++) {
        printf("  %s : %d\n", letters[k], dist[k]);
    }
}

/*
 * showYoungestAndOldest  (menu 6)
 * ne yapar : finds oldest (earliest birth date) and youngest (latest birth date)
 *               student using compareDates()
 * parametre : c - const pointer to Course
 * return      : nothing
 */
void showYoungestAndOldest(const Course *c)
{
    int oldestIdx = 0;
    int youngestIdx = 0;
    int i;

    if (c->count == 0) {
        printf("Course list is empty.\n");
        return;
    }

    for (i = 1; i < c->count; i++) {
        // daha erken tarih = daha yaşlı öğrenci
        if (compareDates(c->list[i].birth, c->list[oldestIdx].birth) < 0) {
            oldestIdx = i;
        }
        // daha geç tarih = daha genç öğrenci
        if (compareDates(c->list[i].birth, c->list[youngestIdx].birth) > 0) {
            youngestIdx = i;
        }
    }

    printf("\nOldest student   (born %02d/%02d/%04d): %s %s (ID %d)\n",
           c->list[oldestIdx].birth.day, c->list[oldestIdx].birth.month,
           c->list[oldestIdx].birth.year, c->list[oldestIdx].name,
           c->list[oldestIdx].surname, c->list[oldestIdx].id);

    printf("Youngest student (born %02d/%02d/%04d): %s %s (ID %d)\n",
           c->list[youngestIdx].birth.day, c->list[youngestIdx].birth.month,
           c->list[youngestIdx].birth.year, c->list[youngestIdx].name,
           c->list[youngestIdx].surname, c->list[youngestIdx].id);
}

/*
 * saveCourseToFile
 * ne yapar : writes course code, count and all student records to a text file
 *               using fprintf (pipe-separated fields so multi-word names work too)
 * parametre : c - const pointer to Course, fn - file path
 * return      : true on success, false if file could not be opened
 */
bool saveCourseToFile(const Course *c, const char *fn)
{
    FILE *fp = fopen(fn, "w");
    int i;

    if (fp == NULL) {
        printf("Error: could not open '%s' for writing.\n", fn);
        return false;
    }

    fprintf(fp, "%s %d\n", c->code, c->count);
    for (i = 0; i < c->count; i++) {
        const Student *s = &c->list[i];
        fprintf(fp, "%d|%s|%s|%d|%d|%d|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%s\n",
                s->id, s->name, s->surname,
                s->birth.day, s->birth.month, s->birth.year,
                s->grades[0], s->grades[1], s->grades[2], s->grades[3], s->grades[4],
                s->average, s->letter);
    }

    fclose(fp);
    return true;
}

/*
 * loadCourseFromFile
 * ne yapar : reads course records from a text file using fscanf with field
 *               width limits (%39[^|], %2s) to prevent buffer overflow
 * parametre : c - pointer to Course to fill, fn - file path
 * return      : true if file existed and was loaded, false otherwise
 */
bool loadCourseFromFile(Course *c, const char *fn)
{
    FILE *fp = fopen(fn, "r");
    char fileCode[CODE_LEN];
    int expected = 0;
    int i;

    if (fp == NULL) {
        return false;
    }

    if (fscanf(fp, "%9s %d\n", fileCode, &expected) != 2 || expected < 0) {
        fclose(fp);
        return false;
    }

    strcpy(c->code, fileCode);
    c->count = 0;
    if (expected > MAX_STUDENTS) {
        expected = MAX_STUDENTS;
    }

    for (i = 0; i < expected; i++) {
        Student s;
        int readItems = fscanf(fp,
            "%d|%39[^|]|%39[^|]|%d|%d|%d|%f|%f|%f|%f|%f|%f|%2s\n",
            &s.id, s.name, s.surname,
            &s.birth.day, &s.birth.month, &s.birth.year,
            &s.grades[0], &s.grades[1], &s.grades[2], &s.grades[3], &s.grades[4],
            &s.average, s.letter);

        if (readItems != 13) {
            break;
        }
        computeGrades(&s);              // keep average & letter consistent
        c->list[c->count++] = s;
    }

    fclose(fp);
    return true;
}

/*
 * fileMenu  (menu 7)
 * ne yapar : allows manual save to / load from text file (or reset to defaults)
 * parametre : c - pointer to Course
 * return      : nothing
 */
void fileMenu(Course *c)
{
    int sub = readIntInRange(
        "File menu (1 = Save to " DEFAULT_FILE ", 2 = Load from " DEFAULT_FILE
        ", 3 = Reset to preloaded defaults): ", 1, 3);

    if (sub == 1) {
        if (saveCourseToFile(c, DEFAULT_FILE)) {
            printf("Saved %d record(s) to '%s'.\n", c->count, DEFAULT_FILE);
        }
    } else if (sub == 2) {
        if (loadCourseFromFile(c, DEFAULT_FILE)) {
            printf("Loaded %d record(s) from '%s'.\n", c->count, DEFAULT_FILE);
        } else {
            printf("Could not load '%s' (file missing or invalid).\n", DEFAULT_FILE);
        }
    } else {
        preloadStudents(c);
        printf("Reset to %d preloaded starter students.\n", c->count);
    }
}

/*
 * studentsEqual
 * ne yapar : compares every field of two Student structs to verify equality
 * parametre : a, b - Student structs passed by value
 * return      : true if all fields match
 */
static bool studentsEqual(Student a, Student b)
{
    int i;
    if (a.id != b.id ||
        strcmp(a.name, b.name) != 0 ||
        strcmp(a.surname, b.surname) != 0 ||
        compareDates(a.birth, b.birth) != 0 ||
        a.average != b.average ||
        strcmp(a.letter, b.letter) != 0) {
        return false;
    }
    for (i = 0; i < NUM_GRADES; i++) {
        if (a.grades[i] != b.grades[i]) {
            return false;
        }
    }
    return true;
}

/*
 * testCopyAndSizeof  (menu 8)
 * ne yapar : copies a Student struct first using '=' assignment and then
 *               using memcpy, verifies both copies are identical, and prints
 *               sizeof(Date), sizeof(Student) and sizeof(Course)
 * parametre : c - const pointer to Course (uses first student or a sample one)
 * return      : nothing
 */
void testCopyAndSizeof(const Course *c)
{
    Student original = {999, "Deniz", "Akin", {10, 4, 2004},
                        {85.0f, 90.0f, 80.0f, 100.0f, 88.0f}, 0.0f, ""};
    Student copyAssign;
    Student copyMemcpy;

    if (c->count > 0) {
        original = c->list[0];
    } else {
        computeGrades(&original);
    }

    // 1) copy with '=' operator
    copyAssign = original;

    // 2) copy raw bytes with memcpy
    memcpy(&copyMemcpy, &original, sizeof(Student));

    printf("\n--- Struct Copy Test (= vs memcpy) ---\n");
    printf("Original  : ");
    printStudent(original);
    printf("Using '=' : ");
    printStudent(copyAssign);
    printf("memcpy()  : ");
    printStudent(copyMemcpy);

    printf("Field-by-field check: %s\n",
           (studentsEqual(original, copyAssign) &&
            studentsEqual(copyAssign, copyMemcpy))
               ? "IDENTICAL (both copies match original)"
               : "DIFFERENT");

    printf("\n--- Structure Memory Sizes (sizeof) ---\n");
    printf("sizeof(Date)    = %zu bytes\n", sizeof(Date));
    printf("sizeof(Student) = %zu bytes\n", sizeof(Student));
    printf("sizeof(Course)  = %zu bytes (%d Student slots + code + count)\n",
           sizeof(Course), MAX_STUDENTS);
}
