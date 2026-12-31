// student.h
// COMP 205 - Project_4 (Student Records and Grading System)
// struct definitions, constants and function prototypes

#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS   100
#define NAME_LEN       40
#define CODE_LEN       10
#define NUM_GRADES     5
#define DEFAULT_FILE   "students.txt"

// weights: midterm1 20%, midterm2 20%, hw1 10%, hw2 10%, final 40%
const float GRADE_WEIGHTS[NUM_GRADES] = {0.20f, 0.20f, 0.10f, 0.10f, 0.40f};

// ---- data structures (from project spec) ----

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    int id;
    char name[NAME_LEN];
    char surname[NAME_LEN];
    Date birth;                 // nested structure
    float grades[NUM_GRADES];   // 2 midterms, 2 homeworks, 1 final
    float average;
    char letter[3];             // AA, BA, BB, CB, CC, DC, DD, FD, FF
} Student;

typedef struct {
    char code[CODE_LEN];        // "COMP205"
    Student list[MAX_STUDENTS]; // array of structures
    int count;
} Course;

// ---- input helpers ----

void clearInputBuffer(void);
int readInt(const char *prompt);
int readIntInRange(const char *prompt, int min, int max);
float readFloatInRange(const char *prompt, float min, float max);
void readText(const char *prompt, char buf[], int size);
Date readDate(void);

// ---- student & date helpers ----

// compares two dates: <0 if d1 is earlier, 0 if equal, >0 if d1 is later
int compareDates(Date d1, Date d2);

// searches student by id, returns index or -1 if not found
int findStudentById(const Course *c, int id);

// calculates weighted average and assigns letter grade (takes Student* to modify)
void computeGrades(Student *s);

// read-only function -> takes Student BY VALUE as required
void printStudent(Student s);

// prints table header + all students in the course
void printCourseTable(const Course *c);

// preloads 4 default students using struct initializer lists
void preloadStudents(Course *c);

// ---- menu operations ----

void addStudent(Course *c);                             // 1 - add ögrenci
void deleteOrUpdateStudent(Course *c);                  // 2 - delete / update by id
void enterStudentGrades(Course *c);                     // 3 - enter/update grades
void updateGrades(Student *s);                          // helper taking Student* by address
void listStudentsSorted(Course *c);                     // 4 - sort by surname or average
void showStatistics(const Course *c);                   // 5 - avg, min/max, std dev, letters
void showYoungestAndOldest(const Course *c);            // 6 - youngest & oldest by Date
bool saveCourseToFile(const Course *c, const char *fn); // 7 - save with fprintf
bool loadCourseFromFile(Course *c, const char *fn);     // 7 - load with fscanf
void fileMenu(Course *c);                               // 7 - interactive save/load menu
void testCopyAndSizeof(const Course *c);                // 8 - = vs memcpy + sizeof test

#endif
