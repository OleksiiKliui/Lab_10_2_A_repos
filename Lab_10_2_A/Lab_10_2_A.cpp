#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <vector>
#include <limits>

using namespace std;

enum Speciality {
    COMPUTER_SCIENCE = 0,
    INFORMATICS,
    MATH_ECON,
    PHYSICS_INFORMATICS,
    LABOR_TRAINING,
    SPECIALITY_COUNT
};

string specialityToString(Speciality s) {
    switch (s) {
    case COMPUTER_SCIENCE:     return "Computer Science";
    case INFORMATICS:          return "Informatics";
    case MATH_ECON:            return "Math & Economics";
    case PHYSICS_INFORMATICS:  return "Physics & Informatics";
    case LABOR_TRAINING:       return "Labor Training";
    default:                   return "Unknown";
    }
}

struct Student {
    int number;         
    string surname;
    int course;         
    Speciality spec;    
    int physics;        
    int math;           
    int informatics;    
};

int inputIntInRange(const string& prompt, int minVal, int maxVal)
{
    while (true) {
        cout << prompt;
        int x;
        if (!(cin >> x)) {
            cout << "Invalid input. Please enter an integer.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (x < minVal || x > maxVal) {
            cout << "Value must be between " << minVal << " and " << maxVal << ". Try again.\n";
            continue;
        }
        return x;
    }
}

string inputSurname(const string& prompt)
{
    while (true) {
        cout << prompt;
        string s;
        if (!(cin >> s)) {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        bool ok = false;
        for (char c : s) {
            if (isalpha((unsigned char)c) || c == '-' || c == '\'') { ok = true; break; }
        }
        if (!ok) {
            cout << "Surname should contain alphabetic characters. Try again.\n";
            continue;
        }
        return s;
    }
}

void inputStudent(Student& st, int index)
{
    st.number = index;
    st.surname = inputSurname("Enter surname: ");
    st.course = inputIntInRange("Enter course (1-6): ", 1, 6);

    cout << "Choose speciality:\n";
    for (int i = 0; i < SPECIALITY_COUNT; ++i) {
        cout << "  " << i << " - " << specialityToString(static_cast<Speciality>(i)) << '\n';
    }
    int sp = inputIntInRange("Enter speciality index: ", 0, SPECIALITY_COUNT - 1);
    st.spec = static_cast<Speciality>(sp);

    st.physics = inputIntInRange("Enter physics grade (1-5): ", 1, 5);
    st.math = inputIntInRange("Enter mathematics grade (1-5): ", 1, 5);
    st.informatics = inputIntInRange("Enter informatics grade (1-5): ", 1, 5);
}

Student* createAndInputArray(int n)
{
    if (n <= 0) return nullptr;
    Student* arr = new Student[n];
    for (int i = 0; i < n; ++i) {
        cout << "\n--- Student #" << (i + 1) << " ---\n";
        inputStudent(arr[i], i + 1);
    }
    return arr;
}

void printHeader()
{
    cout << "--------------------------------------------------------------------------------\n";
    cout << "                               STUDENT RECORDS (LEVEL A)                       \n";
    cout << "--------------------------------------------------------------------------------\n";
    cout << left << setw(6) << "No"
        << setw(20) << "Surname"
        << setw(8) << "Course"
        << setw(22) << "Speciality"
        << setw(9) << "Physics"
        << setw(9) << "Math"
        << setw(12) << "Informatics"
        << '\n';
    cout << "--------------------------------------------------------------------------------\n";
}

void printStudentRow(const Student& s)
{
    cout << left << setw(6) << s.number
        << setw(20) << s.surname
        << setw(8) << s.course
        << setw(22) << specialityToString(s.spec)
        << setw(9) << s.physics
        << setw(9) << s.math
        << setw(12) << s.informatics
        << '\n';
}

void printArray(const Student* arr, int n)
{
    if (!arr || n <= 0) {
        cout << "No data to display.\n";
        return;
    }
    printHeader();
    for (int i = 0; i < n; ++i) printStudentRow(arr[i]);
}

bool studentPhysicalLess(const Student& a, const Student& b)
{
    if (a.course != b.course) return a.course < b.course;
    if (a.informatics != b.informatics) return a.informatics < b.informatics;
    return a.surname > b.surname;
}

void sortPhysically(Student* arr, int n)
{
    if (!arr || n <= 1) return;
    sort(arr, arr + n, studentPhysicalLess);
}

vector<int> buildIndexArray(const Student* arr, int n)
{
    vector<int> idx(n);
    for (int i = 0; i < n; ++i) idx[i] = i;

    auto cmpIdx = [arr](int i, int j) {
        const Student& a = arr[i];
        const Student& b = arr[j];
        if (a.course != b.course) return a.course < b.course;
        if (a.informatics != b.informatics) return a.informatics < b.informatics;
        return a.surname > b.surname; 
        };

    sort(idx.begin(), idx.end(), cmpIdx);
    return idx;
}

void printArrayByIndex(const Student* arr, int n, const vector<int>& idx)
{
    if (!arr || n <= 0 || (int)idx.size() != n) {
        cout << "Invalid data for indexed print.\n";
        return;
    }
    printHeader();
    for (int k = 0; k < n; ++k) {
        int i = idx[k];
        printStudentRow(arr[i]);
    }
}

int compareStudentKey(const Student& s, const string& surnameKey, int courseKey, int infKey)
{
    if (s.course < courseKey) return -1;
    if (s.course > courseKey) return +1;
    if (s.informatics < infKey) return -1;
    if (s.informatics > infKey) return +1;
    if (s.surname == surnameKey) return 0;
    if (s.surname > surnameKey) return -1;
    return +1;
}

int binarySearchIndexed(const Student* arr, int n, const vector<int>& idx,
    const string& surnameKey, int courseKey, int infKey)
{
    if (!arr || n <= 0 || (int)idx.size() != n) return -1;
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        const Student& s = arr[idx[mid]];
        int cmp = compareStudentKey(s, surnameKey, courseKey, infKey);
        if (cmp == 0) return mid;          
        if (cmp < 0) left = mid + 1;        
        else right = mid - 1;                
    }
    return -1;
}

double averagePhysics(const Student* arr, int n)
{
    if (!arr || n <= 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < n; ++i) sum += arr[i].physics;
    return sum / n;
}
double averageMath(const Student* arr, int n)
{
    if (!arr || n <= 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < n; ++i) sum += arr[i].math;
    return sum / n;
}
double averageInformatics(const Student* arr, int n)
{
    if (!arr || n <= 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < n; ++i) sum += arr[i].informatics;
    return sum / n;
}

int countPhysics4or5(const Student* arr, int n)
{
    if (!arr || n <= 0) return 0;
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (arr[i].physics == 4 || arr[i].physics == 5) ++cnt;
    }
    return cnt;
}

void showMainMenu()
{
    cout << "\n=== MAIN MENU ===\n";
    cout << "1 - Input student data (create new array)\n";
    cout << "2 - Display table (physical array)\n";
    cout << "3 - Physically sort array (by course, informatics, surname desc)\n";
    cout << "4 - Build and display index array (ordered view without changing main array)\n";
    cout << "5 - Binary search by (surname, course, informatics) using index array\n";
    cout << "6 - Show averages and physics(4/5) count\n";
    cout << "7 - Exit\n";
}

int main()
{
    Student* arr = nullptr;
    int n = 0;
    vector<int> indexArray;
    bool indexBuilt = false;

    while (true) {
        showMainMenu();
        int choice = inputIntInRange("Choose option (1-7): ", 1, 7);

        if (choice == 1) {
            if (arr) { delete[] arr; arr = nullptr; n = 0; indexArray.clear(); indexBuilt = false; }
            n = inputIntInRange("Enter number of students (1-1000): ", 1, 1000);
            arr = createAndInputArray(n);
            indexBuilt = false;
            cout << "Student array created with " << n << " records.\n";
        }
        else if (choice == 2) {
            printArray(arr, n);
        }
        else if (choice == 3) {
            if (!arr) { cout << "No data. Use option 1 to input data first.\n"; continue; }
            sortPhysically(arr, n);
            indexBuilt = false;
            cout << "Array physically sorted.\n";
        }
        else if (choice == 4) {
            if (!arr) { cout << "No data. Use option 1 to input data first.\n"; continue; }
            indexArray = buildIndexArray(arr, n);
            indexBuilt = true;
            cout << "Index array built. Displaying ordered view (index-based):\n";
            printArrayByIndex(arr, n, indexArray);
        }
        else if (choice == 5) {
            if (!arr) { cout << "No data. Use option 1 to input data first.\n"; continue; }
            if (!indexBuilt) {
                cout << "Index array not built. Building now...\n";
                indexArray = buildIndexArray(arr, n);
                indexBuilt = true;
            }
            string surnameKey = inputSurname("Enter surname to search: ");
            int courseKey = inputIntInRange("Enter course to search (1-6): ", 1, 6);
            int infKey = inputIntInRange("Enter informatics grade to search (1-5): ", 1, 5);

            int pos = binarySearchIndexed(arr, n, indexArray, surnameKey, courseKey, infKey);
            if (pos >= 0) {
                cout << "Student FOUND at index-array position " << pos << ". Record:\n";
                printHeader();
                printStudentRow(arr[indexArray[pos]]);
            }
            else {
                cout << "Student NOT FOUND (No student with given surname/course/informatics grade).\n";
            }
        }
        else if (choice == 6) {
            if (!arr) { cout << "No data. Use option 1 to input data first.\n"; continue; }
            cout << fixed << setprecision(2);
            cout << "\nAVERAGE GRADES:\n";
            cout << "Physics:      " << averagePhysics(arr, n) << '\n';
            cout << "Mathematics:  " << averageMath(arr, n) << '\n';
            cout << "Informatics:  " << averageInformatics(arr, n) << '\n';
            cout << "Students with Physics grade 4 or 5: " << countPhysics4or5(arr, n) << '\n';
        }
        else if (choice == 7) {
            cout << "Exiting program.\n";
            break;
        }
    }

    if (arr) delete[] arr;
    return 0;
}
