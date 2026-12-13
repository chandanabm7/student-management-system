#ifndef STUDENT_H
#define STUDENT_H

#include <stddef.h>

#define TEXT_LEN 50

typedef struct {
    int roll;
    char name[TEXT_LEN];
    int age;
    char course[TEXT_LEN];
    double cgpa;
} Student;

/* Dynamic array of records, always kept sorted by roll number. */
typedef struct {
    Student *items;
    size_t count;
    size_t capacity;
    const char *path;
} StudentDB;

int  text_is_valid(const char *text);
int  student_is_valid(const Student *s);

/* Returns 0 if the file exists but cannot be read safely. A missing file is fine. */
int  db_load(StudentDB *db, const char *path);
void db_free(StudentDB *db);

/* Each change is saved at once and undone if saving fails. Return 1 on success. */
int  db_add(StudentDB *db, const Student *s);
int  db_update(StudentDB *db, const Student *s);
int  db_delete(StudentDB *db, int roll);

const Student *db_find(const StudentDB *db, int roll);   /* binary search */
int  name_matches(const char *name, const char *query);  /* ignores case  */

#endif
