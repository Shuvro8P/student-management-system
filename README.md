# Student Management System (C++)

A console-based Student Management System written in C++ that manages student records using file handling and a menu-driven interface.

## Features
- Add, display, search, update and delete student records
- Persistent storage in a text file (`students.txt`)
- Input validation and duplicate roll number detection
- Confirmation prompt before deleting a record

## Student Fields
Roll number, name, age, course and marks.

## Build and Run
Requires a C++11 compatible compiler (g++, clang++ or MSVC).

```bash
g++ -std=c++11 student_management.cpp -o student_management
./student_management
```

On Windows, run `student_management.exe` instead.

## Menu
```
1. Add Student
2. Display All Students
3. Search Student
4. Update Student
5. Delete Student
6. Exit
```

## Data File Format
Records are stored one per line in `students.txt`:

```
roll|name|age|course|marks
```

The file is created automatically on first use.

## License
MIT
