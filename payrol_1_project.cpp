// ===== Employee Payroll and Salary Slip System =====
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cctype>
using namespace std;
const int MAX_EMP = 100;
const string DATA_FILE = "employees.txt";
const string REPORT_FILE = "payroll_report.txt";
const string GROUP_NO = "Group 8";

struct Employee {
    int id;
    string name;
    double basic;
    double allow;
    double otHours;
};

Employee* emp;
int numEmp = 0;

// ---------- function declarations (the list of all our functions) ----------
int getInt(string msg, int lo, int hi);
double getDouble(string msg, double lo, double hi);
string getName(string msg);
string toLower(string s);
int findEmployee(int id);
int findEmployee(string name, int start);
double calcOvertime(double basic, double hours);
double calcTax(double gross);
void calcPayslip(const Employee& e, double& ot, double& gross, double& tax, double& pf, double& net);
void showRow(const Employee* e);
void showHeader();
void addEmployee();
void viewAll();
void searchMenu();
void updateEmployee();
void deleteEmployee();
void sortEmployees();
void printSlip();
void makeReport();
void saveFile();
void loadFile();
void showMenu();

// ============================== MAIN ==============================
int main() {
    emp = new Employee[MAX_EMP];
    loadFile();
    cout << "\n=== EMPLOYEE PAYROLL SYSTEM - " << GROUP_NO << " ===\n";
    cout << "Records loaded: " << numEmp << endl;
    int choice;
    do {
        showMenu();
        choice = getInt("Enter choice (0-9): ", 0, 9);
        if (choice == 1) addEmployee();
        else if (choice == 2) viewAll();
        else if (choice == 3) searchMenu();
        else if (choice == 4) updateEmployee();
        else if (choice == 5) deleteEmployee();
        else if (choice == 6) sortEmployees();
        else if (choice == 7) printSlip();
        else if (choice == 8) makeReport();
        else if (choice == 9) {
            cout << "\nOvertime = hours x (basic/208) x 1.5\n";
            cout << "Gross = basic + allowances + overtime\n";
            cout << "PF = 5% of basic pay\n";
            cout << "Tax: up to 50000=0%, to 100000=5%, to 200000=10%, above=15%\n";
            cout << "Net = gross - tax - PF\n";
        }
    } while (choice != 0);
    saveFile();
    cout << "Data saved. Goodbye!\n";
    delete[] emp;
    return 0;
}

// ============================== MENU ==============================
void showMenu() {
    cout << "\n------ MAIN MENU ------\n";
    cout << "1. Add employee\n";
    cout << "2. View all employees\n";
    cout << "3. Search employee\n";
    cout << "4. Update employee\n";
    cout << "5. Delete employee\n";
    cout << "6. Sort employees\n";
    cout << "7. Print salary slip\n";
    cout << "8. Monthly payroll report\n";
    cout << "9. Show payroll rules\n";
    cout << "0. Save and exit\n";
}

// ======================== INPUT WITH VALIDATION ========================
int getInt(string msg, int lo, int hi) {
    int value;
    while (true) {
        cout << msg;
        cin >> value;
        if (cin.eof()) exit(0);
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  Invalid! Enter a whole number.\n";
            continue;
        }
        if (cin.peek() != '\n') {
            cin.ignore(1000, '\n');
            cout << "  Invalid! Type only the number.\n";
            continue;
        }
        cin.ignore(1000, '\n');
        if (value < lo || value > hi) {
            cout << "  Out of range! Allowed " << lo << " to " << hi << ".\n";
            continue;
        }
        return value;
    }
}

double getDouble(string msg, double lo, double hi) {
    double value;
    while (true) {
        cout << msg;
        cin >> value;
        if (cin.eof()) exit(0);
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  Invalid! Enter a number like 25000.50\n";
            continue;
        }
        if (cin.peek() != '\n') {
            cin.ignore(1000, '\n');
            cout << "  Invalid! Type only the number.\n";
            continue;
        }
        cin.ignore(1000, '\n');
        if (value < lo || value > hi) {
            cout << "  Out of range! Allowed " << lo << " to " << hi << ".\n";
            continue;
        }
        return value;
    }
}

string getName(string msg) {
    string name;
    while (true) {
        cout << msg;
        cin >> name;                              // read one word
        if (cin.eof()) exit(0);
        bool extra = (cin.peek() != '\n');
        cin.ignore(1000, '\n');
        bool ok = (!extra && name.length() >= 2 && name.length() <= 20);
        for (int i = 0; i < (int)name.length(); i++) {
            if (!isalpha(name[i])) ok = false;
        }
        if (ok) return name;
        cout << "  Invalid! Use letters only (2-20), no spaces.\n";
    }
}

string toLower(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

// ============================== SEARCHING ==============================
int findEmployee(int id) {
    for (int i = 0; i < numEmp; i++) {
        if (emp[i].id == id) return i;
    }
    return -1;
}

int findEmployee(string name, int start) {
    string key = toLower(name);
    for (int i = start; i < numEmp; i++) {
        if (toLower(emp[i].name).find(key) != string::npos) return i;
    }
    return -1;
}

// ============================== CALCULATIONS ==============================
double calcOvertime(double basic, double hours) {
    return hours * (basic / 208.0) * 1.5;
}

double calcTax(double gross) {
    double slabs[4][2] = {
        {50000, 0.00}, {100000, 0.05}, {200000, 0.10}, {1e18, 0.15}
    };
    for (int i = 0; i < 4; i++) {
        if (gross <= slabs[i][0]) {               // is the salary inside this slab?
            return gross * slabs[i][1];
        }
    }
    return 0;
}

void calcPayslip(const Employee& e, double& ot, double& gross, double& tax, double& pf, double& net) {
    ot = calcOvertime(e.basic, e.otHours);
    gross = e.basic + e.allow + ot;
    tax = calcTax(gross);
    pf = e.basic * 0.05;
    net = gross - tax - pf;
}

// ============================== DISPLAY ==============================
void showHeader() {
    cout << left << setw(7) << "ID" << setw(14) << "Name";
    cout << right << setw(10) << "Basic" << setw(10) << "Allow";
    cout << setw(6) << "OT" << setw(11) << "Gross" << setw(10) << "Tax" << setw(11) << "Net" << endl;
    cout << string(79, '-') << endl;
}

void showRow(const Employee* e) {
    double ot, gross, tax, pf, net;
    calcPayslip(*e, ot, gross, tax, pf, net);
    cout << left << setw(7) << e->id << setw(14) << e->name;
    cout << right << fixed << setprecision(0);
    cout << setw(10) << e->basic << setw(10) << e->allow;
    cout << setw(6) << e->otHours << setw(11) << gross << setw(10) << tax << setw(11) << net << endl;
}

void viewAll() {
    if (numEmp == 0) {
        cout << "  No records found.\n";
        return;
    }
    cout << "\n--- ALL EMPLOYEES (" << numEmp << ") ---\n";
    showHeader();
    for (int i = 0; i < numEmp; i++) {
        showRow(&emp[i]);
    }
}

// ============================== ADD / UPDATE / DELETE ==============================
void addEmployee() {
    if (numEmp == MAX_EMP) {
        cout << "  Array is full!\n";
        return;
    }
    Employee e;
    e.id = getInt("Employee ID (1-99999): ", 1, 99999);
    if (findEmployee(e.id) != -1) {               // does this ID already exist?
        cout << "  Error: ID already exists!\n";
        return;
    }
    e.name = getName("Name (one word): ");
    e.basic = getDouble("Basic pay (1-10000000): ", 1, 10000000);
    e.allow = getDouble("Allowances (0-10000000): ", 0, 10000000);
    e.otHours = getDouble("Overtime hours (0-100): ", 0, 100);
    emp[numEmp] = e;
    numEmp++;
    saveFile();
    cout << "  Employee added successfully.\n";
}

void updateEmployee() {
    int id = getInt("Enter ID to update: ", 1, 99999);
    int pos = findEmployee(id);
    if (pos == -1) {
        cout << "  No employee with that ID.\n";
        return;
    }
    cout << "1.Name 2.Basic 3.Allowances 4.Overtime\n";
    int ch = getInt("What to update (1-4): ", 1, 4);
    if (ch == 1) emp[pos].name = getName("New name: ");
    else if (ch == 2) emp[pos].basic = getDouble("New basic: ", 1, 10000000);
    else if (ch == 3) emp[pos].allow = getDouble("New allowances: ", 0, 10000000);
    else emp[pos].otHours = getDouble("New overtime hours: ", 0, 100);
    saveFile();
    cout << "  Updated successfully.\n";
}

void deleteEmployee() {
    int id = getInt("Enter ID to delete: ", 1, 99999);
    int pos = findEmployee(id);
    if (pos == -1) {
        cout << "  No employee with that ID.\n";
        return;
    }
    cout << "Delete " << emp[pos].name << "? (y/n): "; // ask for confirmatio
    char ans;
    cin >> ans;
    cin.ignore(1000, '\n');
    if (ans != 'y' && ans != 'Y') {
        cout << "  Cancelled.\n";
        return;
    }
    for (int i = pos; i < numEmp - 1; i++) {
        emp[i] = emp[i + 1];
    }
    numEmp--;
    saveFile();
    cout << "  Deleted successfully.\n";
}

// ============================== SEARCH MENU ==============================
void searchMenu() {
    cout << "1. By ID   2. By name\n";
    int ch = getInt("Choice (1-2): ", 1, 2);
    if (ch == 1) {
        int id = getInt("Enter ID: ", 1, 99999);
        int pos = findEmployee(id);
        if (pos == -1) {
            cout << "  Not found.\n";
        } else {
            showHeader();
            showRow(&emp[pos]);
        }
    } else {
        string key;
        cout << "Enter name or part of name: ";
        cin >> key;
        cin.ignore(1000, '\n');
        int pos = findEmployee(key, 0);           // overload 2 is called (string, int)
        int found = 0;
        while (pos != -1) {
            if (found == 0) showHeader();         // print heading only once
            showRow(&emp[pos]);                   // show the matching employee
            found++;
            pos = findEmployee(key, pos + 1);
        }
        if (found == 0) cout << "  Not found.\n";
    }
}

// ============================== SORTING ==============================
void sortEmployees() {
    if (numEmp < 2) {
        cout << "  Need at least 2 records.\n";
        return;
    }
    cout << "1. Net salary (high to low)   2. ID (small to large)\n";
    int mode = getInt("Choice (1-2): ", 1, 2);
    for (int i = 0; i < numEmp - 1; i++) {
        for (int j = 0; j < numEmp - 1 - i; j++) {
            double ot, g, t, pf, net1, net2;
            calcPayslip(emp[j], ot, g, t, pf, net1);
            calcPayslip(emp[j + 1], ot, g, t, pf, net2);
            bool swapNeeded;
            if (mode == 1) swapNeeded = (net1 < net2);
            else swapNeeded = (emp[j].id > emp[j + 1].id);
            if (swapNeeded) {
                Employee temp = emp[j];
                emp[j] = emp[j + 1];
                emp[j + 1] = temp;
            }
        }
    }
    saveFile();
    viewAll();
}

// ============================== SALARY SLIP ==============================
void printSlip() {
    int id = getInt("Enter employee ID: ", 1, 99999);
    int pos = findEmployee(id);
    if (pos == -1) {
        cout << "  No employee with that ID.\n";
        return;
    }
    double ot, gross, tax, pf, net;
    calcPayslip(emp[pos], ot, gross, tax, pf, net);
    cout << fixed << setprecision(2) << left;
    cout << "\n==========================================\n";
    cout << "          MONTHLY SALARY SLIP\n";
    cout << "==========================================\n";
    cout << "Employee ID : " << emp[pos].id << endl;
    cout << "Name        : " << emp[pos].name << endl;
    cout << "------------------------------------------\n";
    cout << setw(22) << "Basic pay" << "Rs. " << emp[pos].basic << endl;
    cout << setw(22) << "Allowances" << "Rs. " << emp[pos].allow << endl;
    cout << setw(22) << "Overtime pay" << "Rs. " << ot << endl;
    cout << setw(22) << "GROSS SALARY" << "Rs. " << gross << endl;
    cout << "------------------------------------------\n";
    cout << setw(22) << "Income tax" << "Rs. " << tax << endl;
    cout << setw(22) << "Provident fund" << "Rs. " << pf << endl;
    cout << "------------------------------------------\n";
    cout << setw(22) << "NET SALARY" << "Rs. " << net << endl;
    cout << "==========================================\n";
}

// ============================== REPORT ==============================
void makeReport() {
    if (numEmp == 0) {
        cout << "  No records.\n";
        return;
    }
    ofstream fout(REPORT_FILE.c_str());
    double totGross = 0, totTax = 0, totNet = 0;
    string title = "MONTHLY PAYROLL REPORT - " + GROUP_NO;
    cout << "\n" << title << endl;
    fout << title << endl;
    for (int i = 0; i < numEmp; i++) {
        double ot, gross, tax, pf, net;
        calcPayslip(emp[i], ot, gross, tax, pf, net);
        totGross += gross;
        totTax += tax;
        totNet += net;
        cout << fixed << setprecision(0) << left << setw(7) << emp[i].id << setw(14) << emp[i].name;
        cout << right << "Gross " << setw(8) << gross << "  Tax " << setw(7) << tax << "  Net " << setw(8) << net << endl;
        fout << fixed << setprecision(0) << left << setw(7) << emp[i].id << setw(14) << emp[i].name;
        fout << right << "Gross " << setw(8) << gross << "  Tax " << setw(7) << tax << "  Net " << setw(8) << net << endl;
    }
    string totals = "TOTAL  Gross " + to_string((long long)totGross) + "  Tax " + to_string((long long)totTax) + "  Net " + to_string((long long)totNet);
    cout << totals << endl;
    fout << totals << endl;
    fout.close();
    cout << "  Report saved to " << REPORT_FILE << endl;
}

// ============================== FILE HANDLING =================================
void saveFile() {
    ofstream fout(DATA_FILE.c_str());
    fout << fixed << setprecision(2);
    for (int i = 0; i < numEmp; i++) {
        fout << emp[i].id << " " << emp[i].name << " " << emp[i].basic << " " << emp[i].allow << " " << emp[i].otHours << endl; // one line each
    }
    fout.close();
}

void loadFile() {
    ifstream fin(DATA_FILE.c_str());
    if (!fin) return;
    Employee e;
    while (numEmp < MAX_EMP && fin >> e.id >> e.name >> e.basic >> e.allow >> e.otHours) {
        emp[numEmp] = e;
        numEmp++;
    }
    fin.close();
}
