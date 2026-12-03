# Test Cases - GPA Target Planner

**Dataset A** (used in tests 4, 5, 7). Enter option 1, then (mid, sessional) in this order:
Calculus 24 16 | PF Theory 24 16 | PF Lab 12 8 | ICT Theory 24 16 | ICT Lab 12 8 | Functional English 24 16 | Pak Studies 12 8 | Workshop 12 8

| Test | Purpose | Input | Expected result | Actual result | Pass/Fail |
|---|---|---|---|---|---|
| 1 | Normal operation | Option 1: Calculus 25 / 17, others as in Dataset A; then option 3 | Calculus GPA 3.33; all other subjects 3.00; Current GPA 3.06 | | |
| 2 | Boundary case | Option 2, subject 1, mid 30 and sessional 20 (maximum marks); then option 3 | Both values accepted; Calculus GPA 4.00 (marks 0 are also accepted) | | |
| 3 | Invalid input | Option 1, Calculus mid: `abc`, then `-5`, then `45`, then `25` | First three rejected with "Invalid input! Enter a number from 0 to 30." and asked again; 25 accepted; program does not hang | | |
| 4 | Feature-specific (target plan) | Dataset A, option 5, target GPA 3.0 | Needs 37.00/50.00 in Calculus, PF Theory, ICT Theory, English; 19.00/25.00 in PF Lab and ICT Lab; 18.50/25.00 in Pak Studies and Workshop; message "Work hard, you can do it!" | | |
| 5 | Error / edge scenario | Dataset A, option 5, target GPA 4.0 | Every subject shows "NOT possible" (e.g. Calculus needs 53.00 but final is only out of 50.00) | | |
| 6 | Edge: no data yet | Start program, choose options 3, 5, 6, 7 before entering anything | "Please enter (or load) marks of all subjects first." (3, 5); "Nothing to save..." (6); "No saved file (marks.txt) found." (7) | | |
| 7 | File persistence | Dataset A, option 6 (save), exit, run again, option 7, then option 3 | "Marks saved..." then "Marks loaded..."; Current GPA 3.00 | | |

**Note:** Fill the *Actual result* and *Pass/Fail* columns after running the program yourself. Delete `marks.txt` before test 6.
