# GPA Target Planner

**Course:** CSE-122 Computer Programming, Sukkur IBA University
**Project type:** Individual open-ended C++ project (Lab Handout 14)

## Problem description
First-semester students receive their mid-term and sessional marks before the final exam, but it is hard to work out the current GPA and how many final-exam marks are needed to reach a desired GPA. This console program does that using the IBA Sukkur grading policy for eight subjects (theory and practical scales).

## Features
1. Enter mid + sessional marks for all 8 subjects (with input validation)
2. Update the marks of a single subject
3. View the projected GPA per subject and the credit-weighted current GPA
4. Final exam overview: marks needed for GPA 4.0, 3.0, 2.0 and 1.67 (or "not possible")
5. Target GPA plan: marks needed in every final exam for a GPA chosen by the user
6. Save marks to a text file (`marks.txt`)
7. Load marks from `marks.txt` (the file is validated while loading)

## C++ concepts used
Arrays, structures (`struct Subject`), user-defined functions, pointers (`inputMarks`), references (`const Subject&`), loops, `switch`, input validation, text-file handling (`<fstream>`). No classes or OOP.

## How to compile and run
```
g++ main.cpp -o project
./project        (Windows: project.exe)
```

## Sample usage
Add screenshots here (menu, result screen, target plan):

![Menu](screenshots/menu.png)
![Result](screenshots/result.png)
![Plan](screenshots/plan.png)

## Test cases
See [tests/test-cases.md](tests/test-cases.md).

## Design
Program flowchart: [design/flowchart.md](design/flowchart.md)

## AI use
See [AI_DISCLOSURE.md](AI_DISCLOSURE.md).

## Author
[YOUR FULL NAME] | CMS ID: 133-26-0011 | BS Computer Systems Engineering, Semester 1
Sukkur IBA University
