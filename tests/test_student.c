#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "student.h"

int main(void)
{
    const char *path = "test_students.tmp.txt";
    Student priya = {2, "Priya Patel", 21, "IT", 9.1};
    Student aarav = {1, "Aarav Sharma", 20, "CSE", 8.5};
    Student bad = {3, "Bad|Name", 20, "CSE", 8.0};
    StudentDB db;

    remove(path);
    assert(db_load(&db, path));
    assert(db_add(&db, &priya));
    assert(db_add(&db, &aarav));
    assert(!db_add(&db, &aarav));
    assert(!db_add(&db, &bad));
    assert(db.items[0].roll == 1);
    assert(name_matches("Priya Patel", "patel"));
    aarav.age = 21;
    assert(db_update(&db, &aarav));
    assert(db_delete(&db, 2));
    assert(!db_delete(&db, 99));
    db_free(&db);

    assert(db_load(&db, path));
    assert(db.count == 1);
    assert(db_find(&db, 1)->age == 21);
    db_free(&db);
    remove(path);
    puts("All tests passed.");
    return 0;
}
