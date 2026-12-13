#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "student.h"

static void read_line(const char *prompt, char *out, size_t size)
{
    size_t len;
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(out, (int)size, stdin)) {
        printf("\nInput closed. Exiting.\n");
        exit(0);
    }
    len = strcspn(out, "\n");
    if (out[len] != '\n') {         /* discard the rest of a long line */
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    out[len] = '\0';
}

static void read_text(const char *prompt, char *out)
{
    char line[128];
    for (;;) {
        read_line(prompt, line, sizeof line);
        if (text_is_valid(line))
            break;
        printf("  Use 1-%d characters, without '|'.\n", TEXT_LEN - 1);
    }
    strcpy(out, line);
}

static int read_int(const char *prompt, int min, int max)
{
    char line[64], *end;
    for (;;) {
        long value;
        read_line(prompt, line, sizeof line);
        errno = 0;
        value = strtol(line, &end, 10);
        if (end != line && *end == '\0' && !errno && value >= min && value <= max)
            return (int)value;
        printf("  Enter a whole number from %d to %d.\n", min, max);
    }
}

static double read_cgpa(const char *prompt)
{
    char line[64], *end;
    for (;;) {
        double value;
        read_line(prompt, line, sizeof line);
        value = strtod(line, &end);
        if (end != line && *end == '\0' && value >= 0.0 && value <= 10.0)
            return value;
        printf("  Enter a CGPA from 0 to 10.\n");
    }
}

static int read_roll(void)
{
    return read_int("Roll number : ", 1, INT_MAX);
}

static const char *RULE = "----------------------------------------------------------";

static void print_header(void)
{
    printf("%s\n%-8s%-20s%-6s%-18s%s\n%s\n",
           RULE, "Roll", "Name", "Age", "Course", "CGPA", RULE);
}

static void print_row(const Student *s)
{
    printf("%-8d%-20.18s%-6d%-18.16s%.2f\n",
           s->roll, s->name, s->age, s->course, s->cgpa);
}

static void print_one(const Student *s)
{
    print_header();
    print_row(s);
    printf("%s\n", RULE);
}

static void display_all(const StudentDB *db)
{
    size_t i;
    if (db->count == 0) {
        printf("No records found.\n");
        return;
    }
    print_header();
    for (i = 0; i < db->count; i++)
        print_row(&db->items[i]);
    printf("%s\n", RULE);
}

static void add_student(StudentDB *db)
{
    Student s;
    s.roll = read_roll();
    if (db_find(db, s.roll)) {
        printf("A student with this roll number already exists.\n");
        return;
    }
    read_text("Name        : ", s.name);
    s.age = read_int("Age         : ", 3, 100);
    read_text("Course      : ", s.course);
    s.cgpa = read_cgpa("CGPA        : ");
    printf(db_add(db, &s) ? "Student added successfully.\n"
                          : "Error: could not save the record.\n");
}

static void search_student(const StudentDB *db)
{
    printf("1. By roll number\n2. By name\n");
    if (read_int("Choice      : ", 1, 2) == 1) {
        const Student *s = db_find(db, read_roll());
        if (s)
            print_one(s);
        else
            printf("No records found.\n");
    } else {
        char query[TEXT_LEN];
        size_t i, found = 0;
        read_text("Name        : ", query);
        for (i = 0; i < db->count; i++) {
            if (name_matches(db->items[i].name, query)) {
                if (!found++)
                    print_header();
                print_row(&db->items[i]);
            }
        }
        printf("%s\n", found ? RULE : "No records found.");
    }
}

static void update_student(StudentDB *db)
{
    const Student *found = db_find(db, read_roll());
    Student s;
    if (!found) {
        printf("Student not found.\n");
        return;
    }
    s = *found;
    print_one(&s);
    printf("1. Name  2. Age  3. Course  4. CGPA  0. Cancel\n");
    switch (read_int("Field       : ", 0, 4)) {
    case 1: read_text("New name    : ", s.name); break;
    case 2: s.age = read_int("New age     : ", 3, 100); break;
    case 3: read_text("New course  : ", s.course); break;
    case 4: s.cgpa = read_cgpa("New CGPA    : "); break;
    default: printf("Update cancelled.\n"); return;
    }
    printf(db_update(db, &s) ? "Record updated successfully.\n"
                             : "Error: could not save the record.\n");
}

static void delete_student(StudentDB *db)
{
    const Student *s = db_find(db, read_roll());
    char answer[8];
    int roll;
    if (!s) {
        printf("Student not found.\n");
        return;
    }
    roll = s->roll;
    print_one(s);
    read_line("Delete this record? (y/n): ", answer, sizeof answer);
    if (strcmp(answer, "y") != 0 && strcmp(answer, "Y") != 0) {
        printf("Delete cancelled.\n");
        return;
    }
    printf(db_delete(db, roll) ? "Record deleted successfully.\n"
                               : "Error: could not save changes.\n");
}

int main(int argc, char *argv[])
{
    const char *path = argc > 1 ? argv[1] : "data/students.txt";
    StudentDB db;

    if (!db_load(&db, path)) {
        fprintf(stderr, "Error: %s is unreadable or has invalid records.\n", path);
        return 1;
    }
    for (;;) {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n"
               "  1. Add student\n"
               "  2. Display all students\n"
               "  3. Search student\n"
               "  4. Update student\n"
               "  5. Delete student\n"
               "  0. Exit\n");
        switch (read_int("Enter choice: ", 0, 5)) {
        case 1: add_student(&db); break;
        case 2: display_all(&db); break;
        case 3: search_student(&db); break;
        case 4: update_student(&db); break;
        case 5: delete_student(&db); break;
        default:
            db_free(&db);
            printf("Goodbye!\n");
            return 0;
        }
    }
}
