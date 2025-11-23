#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#define CLEAR "cls"
#else
#define CLEAR "clear"
#endif

#define MAX 100
#define NAME_LEN 50
#define SUBJECTS 5
#define DATA_FILE "students.dat"

typedef struct {
    char name[NAME_LEN];
    int roll;
    int marks[SUBJECTS];
    float percentage;
    float gpa;
} Student;

Student list[MAX];
int count = 0;

static void trim_newline(char *s) {
    size_t l = strlen(s);
    if (l>0&& s[l-1] == '\n') s[l - 1] = '\0';
}

void read_nonempty_string(const char *prompt, char *out, int len) {
    while (1) {
        printf("%s",prompt);
        if (fgets(out,len,stdin) == NULL) { clearerr(stdin); continue; }
        trim_newline(out);
        size_t start = 0;
        while (isspace((unsigned char)out[start])) start++;
        if (start > 0) memmove(out, out + start, strlen(out + start) + 1);
        size_t end = strlen(out);
        while (end > 0 && isspace((unsigned char)out[end - 1])) { out[end - 1] = '\0'; end--; }
        if (end == 0) { printf("Input cannot be empty! Please enter again.\n"); continue; }
        return;
    }
}

int read_int(const char *prompt, const char *err_msg, int minv, int maxv) {
    char buf[128];
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) { clearerr(stdin); printf("%s\n", err_msg); continue; }
        trim_newline(buf);
        if (buf[0] == '\0') { printf("%s\n", err_msg); continue; }
        char *endptr; long val = strtol(buf, &endptr, 10);
        if (endptr == buf) { printf("%s\n", err_msg); continue; }
        while (*endptr && isspace((unsigned char)*endptr)) endptr++;
        if (*endptr != '\0') { printf("%s\n", err_msg); continue; }
        if (val < minv || val > maxv) { printf("Value must be between %d and %d. Try again.\n", minv, maxv); continue; }
        return (int)val;
    }
}
int find_by_roll(int roll) {
    for (int i=0;i<count;i++) if (list[i].roll == roll) return i;
    return -1;
}

void calculate(Student *s) {
    int sum = 0;
    for (int i=0; i<SUBJECTS; i++) sum += s->marks[i];
    s->percentage = (float)sum / SUBJECTS;
    s->gpa = s->percentage / 25.0f;
}
void saveToFile() {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) { printf("Error saving data.\n"); return; }
    fwrite(&count,sizeof(int),1,fp);
    fwrite(list,sizeof(Student),count,fp);
    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen(DATA_FILE,"rb");
    if (!fp) return;
    fread(&count,sizeof(int),1,fp);
    fread(list, sizeof(Student), count, fp);
    fclose(fp);
}
void addStudent() {
    system(CLEAR);
    printf("========== Add Student ==========\n"); 
    if (count >= MAX) { printf("List is full!\n"); return; }
    Student s; memset(&s,0,sizeof(s));

    read_nonempty_string("Enter student name: ",s.name,NAME_LEN);

    while (1) {
        int r = read_int("Enter roll number: ", "Enter your valid roll number", 1, 1000000);
        if (find_by_roll(r) != -1) { printf("Roll number already exists! Enter another.\n"); continue; }
        s.roll = r; break;
    }

    printf("Enter marks for %d subjects (1–100):\n", SUBJECTS);
    for (int i=0;i<SUBJECTS;i++) {
        char prompt[50];snprintf(prompt,sizeof(prompt),"Subject %d: ",i+1);
        s.marks[i] = read_int(prompt,"Enter valid marks (1–100)",1,100);
    }

    calculate(&s);
    list[count++] = s;
    saveToFile();
    printf("\nStudent added successfully!\n");
}

void displayStudents() {
    system(CLEAR);
    printf("======== Display All Students ========\n");

    if (count == 0) {printf("No student data available.\n"); return; }
    for (int i = 0; i < count; i++) {
        Student *s = &list[i];
        printf("\nStudent %d\n", i + 1);
        printf("Name      : %s\n", s->name);
        printf("Roll      : %d\n", s->roll);
        printf("Marks     : ");
        for (int j = 0; j < SUBJECTS; j++) { printf("%d", s->marks[j]); if (j<SUBJECTS-1) printf(", "); }
        printf("\nPercentage: %.2f%%\n", s->percentage);
        printf("GPA       : %.2f\n", s->gpa);
        printf("Status    : %s\n", s->percentage >= 40 ? "PASS" : "FAIL");
    }
    printf("\n-------------------------------------\n");
}

void searchStudent() {
    system(CLEAR);
    printf("========== Search Student ==========\n");

    if (count == 0) { printf("No student data available.\n"); return; }
    int roll = read_int("Enter roll number to search: ", "Enter your valid roll number", 1, 1000000);
    int idx = find_by_roll(roll);
    if (idx == -1) { printf("Student with roll %d not found.\n", roll); return; }
    Student *s = &list[idx];
    printf("\n----- Student Found -----\n");
    printf("Name      : %s\n", s->name);
    printf("Roll      : %d\n", s->roll);
    printf("Marks     : ");
    for (int i = 0; i < SUBJECTS; i++) { printf("%d", s->marks[i]); if (i < SUBJECTS - 1) printf(", "); }
    printf("\nPercentage: %.2f%%\n", s->percentage);
    printf("GPA       : %.2f\n", s->gpa);
    printf("Status    : %s\n", s->percentage >= 40 ? "PASS" : "FAIL");
}

void updateStudent() {
    system(CLEAR);
    printf("========== Update Student ==========\n"); // Option name at top

    if (count == 0) { printf("No data to update.\n"); return; }
    int roll = read_int("Enter roll number to update: ", "Enter your valid roll number", 1, 1000000);
    int idx = find_by_roll(roll);
    if (idx == -1) { printf("Roll number %d not found.\n", roll); return; }

    Student *s = &list[idx];
    printf("\nUpdating: %s (Roll %d)\n", s->name, s->roll);
    read_nonempty_string("Enter new name: ", s->name, NAME_LEN);

    while (1) {
        int nr = read_int("Enter new roll: ", "Enter your valid roll number", 1, 1000000);
        if (nr == s->roll || find_by_roll(nr) == -1) { s->roll = nr; break; }
        printf("Roll number already exists!\n");
    }

    printf("Enter new marks (1–100):\n");
    for (int i = 0; i < SUBJECTS; i++) {
        char prompt[50]; snprintf(prompt, sizeof(prompt), "Subject %d: ", i + 1);
        s->marks[i] = read_int(prompt, "Enter valid marks (1–100)", 1, 100);
    }

    calculate(s);
    saveToFile();
    printf("\nStudent updated successfully!\n");
}

void deleteStudent() {
    system(CLEAR);
    printf("========== Delete Student ==========\n"); // Option name at top

    if (count == 0) { printf("No data to delete.\n"); return; }
    int roll = read_int("Enter roll number to delete: ", "Enter your valid roll number", 1, 1000000);
    int idx = find_by_roll(roll);
    if (idx == -1) { printf("Roll number %d not found.\n", roll); return; }
    for (int i=idx;i<count-1;i++) list[i] = list[i + 1];
    count--;
    saveToFile();
    printf("\nStudent deleted successfully!\n");
}

int main() {
    loadFromFile();
    while (1) {
        system(CLEAR);
        printf("\n=========== Menu ===========\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("============================\n");

        int choice = read_int("Enter choice: ","Enter valid choice!",1,6);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Exiting...\n"); return 0;
        }

        printf("\nPress Enter to return to Menu...");
        getchar();
    }
}