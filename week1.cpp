/*
==============================================
    Project  : Emergency Ambulance Finding System
    Course   : Software Development Project (SDP)
    Semester : 3rd Semester
==============================================
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cmath>
using namespace std;

#define USER_FILE      "patients.txt"
#define DRIVER_FILE    "staff.txt"
#define AMBULANCE_FILE "vehicles.txt"
#define BOOKING_FILE   "requests.txt"
#define MAX 100

// ==================== part 1: data niye kaj ====================
// ekhane User, Driver, Ambulance, Booking er jonno structure banano hoice
//sob gula structure e uporer topic gular information thakbe

struct User {
    string patientId;
    string patientName;
    string phone;
    string password;
    int totalCancel;
    int isBlocked;
};

struct Driver {
    string driverId;
    string fullName;
    string phone;
    string password;
    string shift;
    string status;
};

struct Ambulance {
    string Car;
    string Carname;
    string driverName;
    string CarType;
    float locX;
    float locY;
    string status;
    string shift;
};

struct Booking {
    string requestCode;
    string userId;
    string CarID;
    float userX;
    float userY;
    string emergencyType;
    int urgencyLevel;
    string status;
};

// ============================================================
//  choto kaj er function gulo ekhane.
// ============================================================

string makeId(string prefix, int count) {
    string num = to_string(count + 1);
    while ((int)num.length() < 3) num = "0" + num;
    return prefix + num;
}

void drawBorder() {
    cout << "============================================" << endl;
}

int simpleHash(string password) {
    int hash = 0;
    for (int i = 0; i < (int)password.length(); i++) {
        hash = hash * 31 + password[i];
    }
    return hash;
}



float getDistance(float x1, float y1, float x2, float y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

// ============================================================
//  patient file e save r load,update function er file gula.
// ============================================================

// ==================== part 2: file save kora ====================
// File e data save, read, update korar function
// NewPatient = save, readPatients = load, updatePatientFile = update

void NewPatient(User u) {
    ofstream file(USER_FILE, ios::app);
    file << u.patientId << "|" << u.patientName << "|" << u.phone << "|"
         << u.password << "|" << u.totalCancel << "|" << u.isBlocked << "\n";
    file.close();
}

int readPatients(User list[]) {
    ifstream file(USER_FILE);
    if (!file) return 0;
    string line; int count = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line); string temp;
        getline(ss, list[count].patientId,      '|');
        getline(ss, list[count].patientName, '|');
        getline(ss, list[count].phone,       '|');
        getline(ss, list[count].password,    '|');
        getline(ss, temp, '|'); list[count].totalCancel = atoi(temp.c_str());
        getline(ss, temp, '|'); list[count].isBlocked   = atoi(temp.c_str());
        count++;
    }
    file.close(); return count;
}

void updatePatientFile(User list[], int total) {
    ofstream file(USER_FILE);
    for (int i = 0; i < total; i++)
        file << list[i].patientId << "|" << list[i].patientName << "|" << list[i].phone << "|"
             << list[i].password << "|" << list[i].totalCancel << "|" << list[i].isBlocked << "\n";
    file.close();
}

// ============================================================
//   driver file e save r load,update function er file gula.
// ============================================================


void storeStaff(Driver d) {
    ofstream file(DRIVER_FILE, ios::app);
    file << d.driverId << "|" << d.fullName << "|" << d.phone << "|"
         << d.password << "|" << d.shift << "|" << d.status << "\n";
    file.close();
}

int readStaff(Driver list[]) {
    ifstream file(DRIVER_FILE);
    if (!file) return 0;
    string line; int count = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        getline(ss, list[count].driverId, '|');
        getline(ss, list[count].fullName, '|');
        getline(ss, list[count].phone,    '|');
        getline(ss, list[count].password, '|');
        getline(ss, list[count].shift,    '|');
        getline(ss, list[count].status,   '|');
        count++;
    }
    file.close(); return count;
}

// ============================================================
// login r registration er function ekhane
// ============================================================

int checkDuplicate(string phone) {
    User uList[MAX]; int uCount = readPatients(uList);
    for (int i = 0; i < uCount; i++)
        if (uList[i].phone == phone) return 1;
    Driver dList[MAX]; int dCount = readStaff(dList);
    for (int i = 0; i < dCount; i++)
        if (dList[i].phone == phone) return 1;
    return 0;
}

User newPatientReg() {
    User u; u.totalCancel = 0; u.isBlocked = 0; u.patientId = "";
    drawBorder(); cout << "        NEW USER SIGNUP" << endl; drawBorder();
    cout << "Full Name : "; cin.ignore(); getline(cin, u.patientName);
    if (u.patientName.empty()) { cout << "[!] Name cannot be empty!" << endl; return u; }
    cout << "Phone     : "; cin >> u.phone;
    if (u.phone.empty() || u.phone == "0") { cout << "[!] Invalid phone number!" << endl; return u; }
    if ((int)u.phone.length() != 11) { cout << "[!] Phone must be 11 digits!" << endl; return u; }
    if (checkDuplicate(u.phone)) { cout << "[!] Phone already registered!" << endl; return u; }
    cout << "Password  : "; cin >> u.password;
    if (u.password.empty()) { cout << "[!] Password cannot be empty!" << endl; return u; }
    User uList[MAX]; int uCount = readPatients(uList);
    u.patientId = makeId("U", uCount);
    NewPatient(u);
    cout << "[OK] Registered! Your ID: " << u.patientId << endl;
    return u;
}

User patientLogin() {
    User empty; empty.patientId = "";
    string phone, password;
    drawBorder(); cout << "        USER LOGIN" << endl; drawBorder();
    cout << "Phone    : "; cin >> phone;
    cout << "Password : "; cin >> password;
    User uList[MAX]; int uCount = readPatients(uList);
    for (int i = 0; i < uCount; i++) {
        if (uList[i].phone == phone && uList[i].password == password) {
            if (uList[i].isBlocked) { cout << "[!] Account blocked! Contact admin." << endl; return empty; }
            cout << "[OK] Welcome, " << uList[i].patientName << "!" << endl;
            return uList[i];
        }
    }
    cout << "[!] Wrong phone or password!" << endl; return empty;
}

Driver newStaffReg() {
    Driver d; d.status = "available"; d.driverId = "";
    drawBorder(); cout << "        NEW STAFF SIGNUP" << endl; drawBorder();
    cout << "Full Name : "; cin.ignore(); getline(cin, d.fullName);
    cout << "Phone     : "; cin >> d.phone;
    if (checkDuplicate(d.phone)) { cout << "[!] Phone already registered!" << endl; return d; }
    cout << "Password  : "; cin >> d.password;
    cout << "Shift (morning/evening/night) : "; cin >> d.shift;
    Driver dList[MAX]; int dCount = readStaff(dList);
    d.driverId = makeId("D", dCount);
    storeStaff(d);
    cout << "[OK] Registered! Your ID: " << d.driverId << endl;
    return d;
}

Driver staffLogin() {
    Driver empty; empty.driverId = "";
    string phone, password;
    drawBorder(); cout << "        STAFF LOGIN" << endl; drawBorder();
    cout << "Phone    : "; cin >> phone;
    cout << "Password : "; cin >> password;
    Driver dList[MAX]; int dCount = readStaff(dList);
    for (int i = 0; i < dCount; i++) {
        if (dList[i].phone == phone && dList[i].password == password) {
            cout << "[OK] Welcome, " << dList[i].fullName << "!" << endl;
            return dList[i];
        }
    }
    cout << "[!] Wrong phone or password!" << endl; return empty;
}

int adminAccess() {
    string uname, pass;
    drawBorder(); cout << "        SECURE ACCESS" << endl; drawBorder();
    cout << "Username : "; cin >> uname;
    cout << "Password : "; cin >> pass;
    if (uname == "admin" && simpleHash(pass) ==437726006) {
        cout << "[OK] Welcome, Admin!" << endl; return 1;
    }
    cout << "[!] Wrong credentials!" << endl; return 0;
}

//=============================================================
//                    MAIN MENU 
//=============================================================
int main() {
    int choice;
    while (1) {
        drawBorder();
        cout << "   Emergency Ambulance Finding System" << endl;
        drawBorder();
        cout << " 1. Admin Login" << endl;
        cout << " 2. Patient Register" << endl;
        cout << " 3. Patient Login" << endl;
        cout << " 4. Driver Register" << endl;
        cout << " 5. Driver Login" << endl;
        cout << " 0. Exit" << endl;
        drawBorder();
        cout << " Choice: "; cin >> choice;
        if (choice == 0) { cout << "System Closed!" << endl; break; }
        else if (choice == 1) adminAccess();
        else if (choice == 2) newPatientReg();
        else if (choice == 3) { User u = patientLogin(); }
        else if (choice == 4) newStaffReg();
        else if (choice == 5) { Driver d = staffLogin(); }
        else cout << "Wrong input!" << endl;
    }
    return 0;
}
