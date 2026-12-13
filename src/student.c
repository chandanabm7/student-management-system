#include "student.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int text_is_valid(const char *text)
{
    if (strlen(text) >= TEXT_LEN || strpbrk(text, "|\r\n"))
        return 0;
    return text[strspn(text, " \t")] != '\0';
}

int student_is_valid(const Student *s)
{
    return s->roll > 0 && s->age >= 3 && s->age <= 100 &&
           s->cgpa >= 0.0 && s->cgpa <= 10.0 &&
           text_is_valid(s->name) && text_is_valid(s->course);
}

/* Position of roll, or the position where it should be inserted. */
static size_t lower_bound(const StudentDB *db, int roll)
{
    size_t low = 0, high = db->count;
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        if (db->items[mid].roll < roll)
            low = mid + 1;
        else
            high = mid;
    }
    return low;
}

const Student *db_find(const StudentDB *db, int roll)
{
    size_t i = lower_bound(db, roll);
    return (i < db->count && db->items[i].roll == roll) ? &db->items[i] : NULL;
}

static int insert(StudentDB *db, const Student *s)
{
    size_t i;
    if (!student_is_valid(s) || db_find(db, s->roll))
        return 0;
    if (db->count == db->capacity) {
        size_t capacity = db->capacity ? db->capacity * 2 : 8;
        Student *items = realloc(db->items, capacity * sizeof *items);
        if (!items)
            return 0;
        db->items = items;
        db->capacity = capacity;
    }
    i = lower_bound(db, s->roll);
    memmove(&db->items[i + 1], &db->items[i], (db->count - i) * sizeof *db->items);
    db->items[i] = *s;
    db->count++;
    return 1;
}

static void erase(StudentDB *db, size_t i)
{
    memmove(&db->items[i], &db->items[i + 1], (db->count - i - 1) * sizeof *db->items);
    db->count--;
}

/* Write to a temporary file first so a failed write keeps the old data. */
static int save(const StudentDB *db)
{
    char temp[1024];
    FILE *f;
    size_t i;
    int ok = 1;

    if (snprintf(temp, sizeof temp, "%s.tmp", db->path) >= (int)sizeof temp)
        return 0;
    f = fopen(temp, "w");
    if (!f)
        return 0;
    for (i = 0; i < db->count && ok; i++) {
        const Student *s = &db->items[i];
        ok = fprintf(f, "%d|%s|%d|%s|%.2f\n",
                     s->roll, s->name, s->age, s->course, s->cgpa) > 0;
    }
    if (fclose(f) != 0)
        ok = 0;
    if (!ok)
        return 0;
    if (rename(temp, db->path) == 0)
        return 1;
    remove(db->path);               /* Windows will not rename over a file */
    return rename(temp, db->path) == 0;
}

int db_load(StudentDB *db, const char *path)
{
    char line[256];
    FILE *f;
    int ok = 1;

    memset(db, 0, sizeof *db);
    db->path = path;
    f = fopen(path, "r");
    if (!f)
        return 1;                   /* first run */

    while (ok && fgets(line, sizeof line, f)) {
        Student s;
        char extra;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')
            continue;
        ok = sscanf(line, "%d|%49[^|]|%d|%49[^|]|%lf%c",
                    &s.roll, s.name, &s.age, s.course, &s.cgpa, &extra) == 5 &&
             insert(db, &s);
    }
    if (ferror(f))
        ok = 0;
    fclose(f);
    if (!ok)
        db_free(db);
    return ok;
}

void db_free(StudentDB *db)
{
    free(db->items);
    db->items = NULL;
    db->count = db->capacity = 0;
}

int db_add(StudentDB *db, const Student *s)
{
    if (!insert(db, s))
        return 0;
    if (save(db))
        return 1;
    erase(db, lower_bound(db, s->roll));
    return 0;
}

int db_update(StudentDB *db, const Student *s)
{
    size_t i = lower_bound(db, s->roll);
    Student old;
    if (!db_find(db, s->roll) || !student_is_valid(s))
        return 0;
    old = db->items[i];
    db->items[i] = *s;
    if (save(db))
        return 1;
    db->items[i] = old;
    return 0;
}

int db_delete(StudentDB *db, int roll)
{
    Student old;
    size_t i = lower_bound(db, roll);
    if (!db_find(db, roll))
        return 0;
    old = db->items[i];
    erase(db, i);
    if (save(db))
        return 1;
    insert(db, &old);
    return 0;
}

int name_matches(const char *name, const char *query)
{
    for (; *name; name++) {
        const char *n = name, *q = query;
        while (*q && tolower((unsigned char)*n) == tolower((unsigned char)*q)) {
            n++;
            q++;
        }
        if (!*q)
            return 1;
    }
    return 0;
}
