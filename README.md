# Student Management System (C, Console Based)

A menu-driven console application to add, search, update and delete student records, saved to a text file.

## Features
- Add, display, search (by roll number or name), update and delete records
- Data persists between runs (`data/students.txt`)
- Input validation and unique roll numbers
- Safe saving through a temporary file

## Concepts used
- **Structures and modular design:** `Student` and `StudentDB`, with interface and logic split across files
- **Data structures:** dynamic array kept sorted by roll number, with binary search
- **Memory management:** `realloc` and `free`
- **File handling:** `fopen`, `fgets`, `fprintf`, `rename`

## Quick start
```bash
make        # build
./sms       # run from the project folder
make test   # run tests
```
Without `make` (for example, Windows with MinGW), run this from the project folder:
```bash
gcc -std=c99 -Iinclude src/student.c src/main.c -o sms
./sms
```

## Project structure
```
include/student.h     types and function declarations
src/student.c         records, searching, file handling
src/main.c            menu and input/output
tests/test_student.c  basic tests
data/                 records are stored here
screenshots/          sample runs
```

## Data format
One record per line: `roll|name|age|course|cgpa`

## Screenshots
| Add student | Display all |
|---|---|
| ![Add](screenshots/01-add.png) | ![Display](screenshots/02-display.png) |

| Search | Update |
|---|---|
| ![Search](screenshots/03-search.png) | ![Update](screenshots/04-update.png) |

### Delete
![Delete](screenshots/05-delete.png)

## Possible improvements
Sorting by CGPA, attendance and marks modules, CSV export, admin login.
