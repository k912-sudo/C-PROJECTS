#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

int main() {
    int numCourses;
    cout << "=== Simple GPA Calculator ===\n";
    cout << "How many courses? ";
    cin >> numCourses;

    double totalPoints = 0;
    int totalUnits = 0;

    for (int i = 0; i < numCourses; i++) {
        string code;
        int units;
        char grade;

        cout << "\nCourse " << i + 1 << " code: ";
        cin >> code;
        cout << "Units: ";
        cin >> units;
        cout << "Grade (A-F): ";
        cin >> grade;

        int point = 0;
        grade = toupper(grade);
        if (grade == 'A') point = 5;
        else if (grade == 'B') point = 4;
        else if (grade == 'C') point = 3;
        else if (grade == 'D') point = 2;
        else if (grade == 'E') point = 1;

        totalPoints += point * units;
        totalUnits += units;
    }

    double gpa = (totalUnits > 0) ? totalPoints / totalUnits : 0.0;
    cout << "\nTotal Units: " << totalUnits << "\n";
    cout << "Your GPA: " << fixed << setprecision(2) << gpa << " / 5.00\n";

    return 0;
}