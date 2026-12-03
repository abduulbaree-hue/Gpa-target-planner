// ============================================================
// GPA Target Planner - Individual C++ Project
// Sukkur IBA University | CSE-122 Computer Programming
// Uses: arrays, structures, functions, pointers, references,
//       loops, switch, input validation, text-file handling
// ============================================================
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdlib>
using namespace std;

const int N = 8;        // number of subjects
const int BANDS = 9;    // number of grade bands
const string FILE_NAME = "marks.txt";

// IBA Sukkur grading policy
const double GP[BANDS] = {4.0, 3.67, 3.33, 3.0, 2.67, 2.3, 2.0, 1.67, 0.0};
const double TH[BANDS] = {93, 87, 82, 77, 72, 68, 64, 60, 0};   // theory (percentage)
const double PR[BANDS] = {46, 44, 42, 39, 37, 35, 32, 30, 0};   // practical (out of 50)

// One record per subject
struct Subject {
    string name;
    double midTotal;     // total marks of mid exam
    double sessTotal;    // total marks of sessional
    double courseTotal;  // total marks of the whole course
    double credits;      // credit hours
    bool isLab;          // true = practical grading scale
    double mid;          // obtained mid marks
    double sess;         // obtained sessional marks
    bool entered;        // have marks been entered yet?
};

// ---------------- input helpers (with validation) ----------------

// true if the rest of the current input line is empty
bool restOfLineEmpty() {
    while (cin.peek() == ' ' || cin.peek() == '\t')
        cin.get();
    return cin.peek() == '\n' || cin.peek() == EOF;
}

// reads a number between lo and hi; keeps asking until it is valid
double readNumber(const string& prompt, double lo, double hi) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && restOfLineEmpty() && value >= lo && value <= hi) {
            cin.ignore(1000, '\n');
            return value;
        }
        if (cin.eof()) {
            cout << "\nInput ended. Exiting.\n";
            exit(0);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Enter a number from " << lo << " to " << hi << ".\n";
    }
}

// reads a whole number (for menu choices); decimals like 2.5 are rejected
int readInt(const string& prompt, int lo, int hi) {
    while (true) {
        double v = readNumber(prompt, lo, hi);
        if (v == (int)v)
            return (int)v;
        cout << "Invalid input! Enter a whole number.\n";
    }
}

// reads marks using a pointer (label = "mid" or "sessional")
void inputMarks(const Subject& s, const string& label, double total, double* obt) {
    string prompt = s.name + " " + label + " marks (out of " + to_string((int)total) + "): ";
    *obt = readNumber(prompt, 0, total);
}

// ---------------- grading calculations ----------------

// marks needed (out of course total) to reach band b in a subject
double needMarks(const Subject& s, int b) {
    if (s.isLab)
        return PR[b];
    return TH[b] * s.courseTotal / 100.0;
}

// GPA for a given total (out of course total) of a subject
double gpaFromMarks(const Subject& s, double marks) {
    for (int b = 0; b < BANDS; b++)
        if (marks >= needMarks(s, b))
            return GP[b];
    return 0.0;
}

double finalTotal(const Subject& s) {
    return s.courseTotal - s.midTotal - s.sessTotal;
}

double doneMarks(const Subject& s) {
    return s.mid + s.sess;
}

// GPA if the student keeps the same percentage in the final exam
double projectedGPA(const Subject& s) {
    double projected = doneMarks(s) / (s.midTotal + s.sessTotal) * s.courseTotal;
    return gpaFromMarks(s, projected);
}

// marks still needed in the final to reach band b (never below 0)
double finalNeeded(const Subject& s, int b) {
    double need = needMarks(s, b) - doneMarks(s);
    if (need < 0)
        need = 0;
    return need;
}

bool allEntered(const Subject subs[]) {
    for (int i = 0; i < N; i++)
        if (!subs[i].entered)
            return false;
    return true;
}

// ---------------- menu features ----------------

void printMenu() {
    cout << "\n=========== GPA TARGET PLANNER ===========\n";
    cout << " 1. Enter mid + sessional marks (all subjects)\n";
    cout << " 2. Update marks of one subject\n";
    cout << " 3. View current result and GPA\n";
    cout << " 4. Final exam overview (marks needed per grade)\n";
    cout << " 5. Plan for my target GPA\n";
    cout << " 6. Save marks to file\n";
    cout << " 7. Load marks from file\n";
    cout << " 0. Exit\n";
    cout << "==========================================\n";
}

// Feature 1: enter marks of every subject
void enterAllMarks(Subject subs[]) {
    for (int i = 0; i < N; i++) {
        inputMarks(subs[i], "mid", subs[i].midTotal, &subs[i].mid);
        inputMarks(subs[i], "sessional", subs[i].sessTotal, &subs[i].sess);
        subs[i].entered = true;
    }
    cout << "\nAll marks recorded.\n";
}

// Feature 2: change marks of one subject
void updateOneSubject(Subject subs[]) {
    cout << "\nSubjects:\n";
    for (int i = 0; i < N; i++)
        cout << " " << i + 1 << ". " << subs[i].name << "\n";
    int i = readInt("Choose subject number (1-8): ", 1, N) - 1;
    inputMarks(subs[i], "mid", subs[i].midTotal, &subs[i].mid);
    inputMarks(subs[i], "sessional", subs[i].sessTotal, &subs[i].sess);
    subs[i].entered = true;
    cout << "\n" << subs[i].name << " updated.\n";
}

// Feature 3: show mid + sessional result and current GPA
void showResult(const Subject subs[]) {
    if (!allEntered(subs)) {
        cout << "\nPlease enter (or load) marks of all subjects first.\n";
        return;
    }
    double sum = 0, creditSum = 0;
    cout << fixed << setprecision(2);
    cout << "\n========== MID + SESSIONAL RESULT ==========\n";
    for (int i = 0; i < N; i++) {
        double g = projectedGPA(subs[i]);
        cout << subs[i].name << ": Mid " << subs[i].mid << "/" << subs[i].midTotal
             << ", Sessional " << subs[i].sess << "/" << subs[i].sessTotal
             << " -> GPA " << g << "\n";
        sum += g * subs[i].credits;
        creditSum += subs[i].credits;
    }
    cout << "Current GPA: " << sum / creditSum << "\n";
}

// Feature 4: marks needed in the final for some key grades
void finalOverview(const Subject subs[]) {
    if (!allEntered(subs)) {
        cout << "\nPlease enter (or load) marks of all subjects first.\n";
        return;
    }
    int show[4] = {0, 3, 6, 7};   // 4.0, 3.0, 2.0, 1.67
    cout << fixed << setprecision(2);
    cout << "\n===== FINAL OVERVIEW =====\n";
    for (int i = 0; i < N; i++) {
        double ft = finalTotal(subs[i]);
        cout << subs[i].name << " (final out of " << ft << "):\n";
        for (int k = 0; k < 4; k++) {
            double need = finalNeeded(subs[i], show[k]);
            cout << "  GPA " << GP[show[k]] << " -> ";
            if (need > ft)
                cout << "not possible\n";
            else
                cout << need << " marks\n";
        }
    }
}

// Feature 5: plan for a target GPA
void targetPlan(const Subject subs[]) {
    if (!allEntered(subs)) {
        cout << "\nPlease enter (or load) marks of all subjects first.\n";
        return;
    }
    double target = readNumber("\nWhat overall GPA do you want? (0-4): ", 0, 4.0);

    // lowest grade band whose GPA is still >= target
    int b = BANDS - 2;
    for (int j = BANDS - 2; j >= 0; j--)
        if (GP[j] >= target) {
            b = j;
            break;
        }

    cout << fixed << setprecision(2);
    cout << "\n===== PLAN FOR TARGET GPA " << target << " =====\n";
    cout << "Get grade GPA " << GP[b] << " or better in every subject:\n";
    bool allOk = true;
    for (int i = 0; i < N; i++) {
        double ft = finalTotal(subs[i]);
        double need = finalNeeded(subs[i], b);
        cout << subs[i].name << ": ";
        if (need > ft) {
            cout << "needs " << need << " but final is only out of "
                 << ft << " -> NOT possible\n";
            allOk = false;
        } else {
            cout << need << " / " << ft << "\n";
        }
    }
    if (!allOk)
        cout << "\nSome subjects are out of reach, so score higher in the others.\n";
    else
        cout << "\nWork hard, you can do it!\n";
}

// Feature 6: save marks to a text file
void saveToFile(const Subject subs[]) {
    if (!allEntered(subs)) {
        cout << "\nNothing to save. Enter marks of all subjects first.\n";
        return;
    }
    ofstream out(FILE_NAME);
    if (!out) {
        cout << "\nError: could not open " << FILE_NAME << " for writing.\n";
        return;
    }
    for (int i = 0; i < N; i++)
        out << subs[i].mid << " " << subs[i].sess << "\n";
    out.close();
    cout << "\nMarks saved to " << FILE_NAME << ".\n";
}

// Feature 7: load marks from the text file (validates every value)
void loadFromFile(Subject subs[]) {
    ifstream in(FILE_NAME);
    if (!in) {
        cout << "\nNo saved file (" << FILE_NAME << ") found.\n";
        return;
    }
    double m[N], s[N];
    for (int i = 0; i < N; i++) {
        if (!(in >> m[i] >> s[i]) ||
            m[i] < 0 || m[i] > subs[i].midTotal ||
            s[i] < 0 || s[i] > subs[i].sessTotal) {
            cout << "\nFile is damaged or has invalid marks. Nothing loaded.\n";
            return;
        }
    }
    for (int i = 0; i < N; i++) {
        subs[i].mid = m[i];
        subs[i].sess = s[i];
        subs[i].entered = true;
    }
    cout << "\nMarks loaded from " << FILE_NAME << ".\n";
}

// ---------------- main ----------------
int main() {
    // name, midTotal, sessTotal, courseTotal, credits, isLab, mid, sess, entered
    // Credit hours: change these if your subjects have different credit hours
    Subject subs[N] = {
        {"Calculus",                        30, 20, 100, 3, false, 0, 0, false},
        {"Programming Fundamentals Theory", 30, 20, 100, 3, false, 0, 0, false},
        {"Programming Fundamentals Lab",    15, 10,  50, 1, true,  0, 0, false},
        {"ICT Theory",                      30, 20, 100, 2, false, 0, 0, false},
        {"ICT Lab",                         15, 10,  50, 1, true,  0, 0, false},
        {"Functional English",              30, 20, 100, 3, false, 0, 0, false},
        {"Pak Studies",                     15, 10,  50, 2, false, 0, 0, false},
        {"Workshop",                        15, 10,  50, 3, false, 0, 0, false}
    };

    int choice;
    do {
        printMenu();
        choice = readInt("Enter your choice (0-7): ", 0, 7);
        switch (choice) {
            case 1: enterAllMarks(subs);   break;
            case 2: updateOneSubject(subs); break;
            case 3: showResult(subs);      break;
            case 4: finalOverview(subs);   break;
            case 5: targetPlan(subs);      break;
            case 6: saveToFile(subs);      break;
            case 7: loadFromFile(subs);    break;
            case 0: cout << "\nGoodbye!\n"; break;
        }
    } while (choice != 0);

    return 0;
}
