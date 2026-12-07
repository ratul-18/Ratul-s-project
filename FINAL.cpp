/*
==============================================
    Project  : Emergency Ambulance Finding System
    Course   : Software Development Project (SDP)
    Semester : 3rd Semester
    Language : C++ (Console Based)
    Date     : July 2026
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
//choto kaj er function gulo ekhane.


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

// ====================  file save kora ====================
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
//   ambulance file e save r load,update function er file gula.
// ============================================================

void NewCar(Ambulance a) {
    ofstream file(AMBULANCE_FILE, ios::app);
    file << a.Car << "|" << a.Carname << "|" << a.driverName << "|"
         << a.CarType << "|" << a.locX << "|" << a.locY << "|"
         << a.status << "|" << a.shift << "\n";
    file.close();
}

int readVehicles(Ambulance list[]) {
    ifstream file(AMBULANCE_FILE);
    if (!file) return 0;
    string line; int count = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line); string temp;
        getline(ss, list[count].Car,      '|');
        getline(ss, list[count].Carname,    '|');
        getline(ss, list[count].driverName, '|');
        getline(ss, list[count].CarType,    '|');
        getline(ss, temp, '|'); list[count].locX = atof(temp.c_str());
        getline(ss, temp, '|'); list[count].locY = atof(temp.c_str());
        getline(ss, list[count].status,     '|');
        getline(ss, list[count].shift,      '|');
        count++;
    }
    file.close(); return count;
}

void rewriteVehicles(Ambulance list[], int total) {
    ofstream file(AMBULANCE_FILE);
    for (int i = 0; i < total; i++)
        file << list[i].Car << "|" << list[i].Carname << "|" << list[i].driverName << "|"
             << list[i].CarType << "|" << list[i].locX << "|" << list[i].locY << "|"
             << list[i].status << "|" << list[i].shift << "\n";
    file.close();
}

// ============================================================
//  booking file e save r load,update function er file gula.
// ============================================================

void storeRequest(Booking b) {
    ofstream file(BOOKING_FILE, ios::app);
    file << b.requestCode << "|" << b.userId << "|" << b.CarID << "|"
         << b.userX << "|" << b.userY << "|" << b.emergencyType << "|"
         << b.urgencyLevel << "|" << b.status << "\n";
    file.close();
}

int readRequests(Booking list[]) {
    ifstream file(BOOKING_FILE);
    if (!file) return 0;
    string line; int count = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line); string temp;
        getline(ss, list[count].requestCode,   '|');
        getline(ss, list[count].userId,      '|');
        getline(ss, list[count].CarID, '|');
        getline(ss, temp, '|'); list[count].userX    = atof(temp.c_str());
        getline(ss, temp, '|'); list[count].userY    = atof(temp.c_str());
        getline(ss, list[count].emergencyType,    '|');
        getline(ss, temp, '|'); list[count].urgencyLevel = atoi(temp.c_str());
        getline(ss, list[count].status,      '|');
        count++;
    }
    file.close(); return count;
}

void updateRequests(Booking list[], int total) {
    ofstream file(BOOKING_FILE);
    for (int i = 0; i < total; i++)
        file << list[i].requestCode << "|" << list[i].userId << "|" << list[i].CarID << "|"
             << list[i].userX << "|" << list[i].userY << "|" << list[i].emergencyType << "|"
             << list[i].urgencyLevel << "|" << list[i].status << "\n";
    file.close();
}

// ============================================================
// login r registration er function ekhane,sathe duplicate number check korbe.
// ============================================================

int checkDuplicate(string phone) {
    User uList[MAX]; int uCount = readPatients(uList);
    for (int i = 0; i < uCount; i++)
        if (uList[i].phone == phone) 
        return 1;
    Driver dList[MAX]; int dCount = readStaff(dList);
    for (int i = 0; i < dCount; i++)
        if (dList[i].phone == phone) 
        return 1;
    return 0;
}

User newPatientReg() {
    User u; u.totalCancel = 0; u.isBlocked = 0; u.patientId = "";
    drawBorder(); cout << "        NEW USER SIGNUP" << endl; drawBorder();
    cout << "Full Name : "; cin.ignore(); getline(cin, u.patientName);
    if (u.patientName.empty()) { cout << " Name cannot be empty!" << endl; return u; }
    cout << "Phone     : "; cin >> u.phone;
    if (u.phone.empty() || u.phone == "0") { cout << "Invalid phone number!" << endl; return u; }
    if ((int)u.phone.length() != 11) { cout << "Phone must be 11 digits!" << endl; return u; }
    if (checkDuplicate(u.phone)) { cout << " Phone already registered!" << endl; return u; }
    cout << "Password  : "; cin >> u.password;
    if (u.password.empty()) { cout << " Password cannot be empty!" << endl; return u; }
    User uList[MAX]; int uCount = readPatients(uList);
    u.patientId = makeId("U", uCount);
    NewPatient(u);
    cout << " Registered! Your ID: " << u.patientId << endl;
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
            if (uList[i].isBlocked) { cout << " Account blocked! Contact admin." << endl; return empty; }
            cout << "Welcome, " << uList[i].patientName << "!" << endl;
            return uList[i];
        }
    }
    cout << "Wrong phone or password!" << endl; return empty;
}

Driver newStaffReg() {
    Driver d; d.status = "available"; d.driverId = "";
    drawBorder(); cout << "        NEW STAFF SIGNUP" << endl; drawBorder();
    cout << "Full Name : "; cin.ignore(); getline(cin, d.fullName);
    
    cout << "Phone     : "; cin >> d.phone;
    
    if (d.phone.length() != 11 || d.phone.rfind("01", 0) != 0) {
        cout << "[!] Invalid phone number! Must be 11 digits starting with 01." << endl;
        return d;
    }

    if (checkDuplicate(d.phone)) { cout << " Phone already registered!" << endl; return d; }
    cout << "Password  : "; cin >> d.password;
    d.shift = "N/A";
    Driver dList[MAX]; int dCount = readStaff(dList);
    d.driverId = makeId("D", dCount);
    storeStaff(d);
    cout << "Registered! Your ID: " << d.driverId << endl;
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
            cout << "Welcome, " << dList[i].fullName << "!" << endl;
            return dList[i];
        }
    }
    cout << "Wrong phone or password!" << endl; return empty;
}

int adminAccess() {
    string uname, pass;
    drawBorder(); cout << "        SECURE ACCESS" << endl; drawBorder();
    cout << "Username : "; cin >> uname;
    cout << "Password : "; cin >> pass;
    if (uname == "admin" && simpleHash(pass) == 437726006) {
        cout << "[OK] Welcome, Admin!" << endl; return 1;
    }
    cout << "Access denied!" << endl; return 0;
}

// ============================================================
//  NEAREST AMBULANCE FINDER
// ============================================================

int getClosestVehicle(float userX, float userY, Ambulance aList[], int aCount) {
    float minDist = 99999;
    int nearest = -1;
    for (int i = 0; i < aCount; i++) {
        if (aList[i].status == "available") {
            float d = getDistance(userX, userY, aList[i].locX, aList[i].locY);
            if (d < minDist) { minDist = d; nearest = i; }
        }
    }
    return nearest;
}

int getNextVehicle(float userX, float userY, Ambulance aList[], int aCount, string skipId) {
    float minDist = 99999;
    int nearest = -1;
    for (int i = 0; i < aCount; i++) {
        if (aList[i].status == "available" && aList[i].Car != skipId) {
            float d = getDistance(userX, userY, aList[i].locX, aList[i].locY);
            if (d < minDist) { minDist = d; nearest = i; }
        }
    }
    return nearest;
}

//============================================================
// ambulance boking part er function gula ekhane.
// ============================================================
// "Critical=1, Serious=2, Normal=3" ei 3 type patient er jonno.
// emerjency mode e confirm chara auto dispatch hoy
// 3 bar cancel korle account block hoy
// Ambulance busy hole next er kace request cole jabe.

void requestAmbulance(User u) {
    drawBorder();
    cout << "        REQUEST AMBULANCE" << endl;
    drawBorder();

    if (u.isBlocked) { cout << " Your account is blocked!" << endl; return; }

    float userX, userY;
    string emergencyType;
    int urgencyLevel;

    cout << "Your Location X (0-9) : "; cin >> userX;
    cout << "Your Location Y (0-9) : "; cin >> userY;
    cout << "Case Type:" << endl;
    cout << "  1. Critical" << endl;
    cout << "  2. Serious" << endl;
    cout << "  3. Normal" << endl;
    cout << "Choice : ";
    int ct; cin >> ct;

    if      (ct == 1) { emergencyType = "critical"; urgencyLevel = 1; }
    else if (ct == 2) { emergencyType = "serious";  urgencyLevel = 2; }
    else              { emergencyType = "normal";   urgencyLevel = 3; }

    Ambulance aList[MAX];
    int aCount = readVehicles(aList);

    int nearest = getClosestVehicle(userX, userY, aList, aCount);

    if (nearest == -1) {
        cout << " No ambulance available right now!" << endl;
        return;
    }

    float dist = getDistance(userX, userY, aList[nearest].locX, aList[nearest].locY);
    float eta  = dist / 0.5;

    cout << endl;
    cout << "Nearest Ambulance : " << aList[nearest].Carname << endl;
    cout << "Driver            : " << aList[nearest].driverName << endl;
    cout << "Type              : " << aList[nearest].CarType << endl;
    cout << "Distance          : " << dist << " units" << endl;
    cout << "ETA               : " << eta << " minutes" << endl;
    cout << endl;
    cout << "Confirm booking? (1=Yes / 0=No) : ";
    int confirm; cin >> confirm;

    if (confirm != 1) {
        cout << "Booking cancelled." << endl;
        return;
    }

    Booking b;
    Booking bList[MAX];
    int bCount = readRequests(bList);
    b.requestCode   = makeId("B", bCount);
    b.userId      = u.patientId;
    b.CarID = aList[nearest].Car;
    b.userX       = userX;
    b.userY       = userY;
    b.emergencyType    = emergencyType;
    b.urgencyLevel    = urgencyLevel;
    b.status      = "confirmed";

    storeRequest(b);

    aList[nearest].status = "busy";
    rewriteVehicles(aList, aCount);

    cout << " Booking confirmed! ID: " << b.requestCode << endl;
    cout << " Ambulance " << aList[nearest].Car << " is on the way!" << endl;
}

void emergencyDispatch(User u) {
    drawBorder();
    cout << " SOS " << endl;
    drawBorder();
    cout << "Auto dispatching nearest ambulance!" << endl;

    float userX, userY;
    cout << "Your Location X (0-9) : "; cin >> userX;
    cout << "Your Location Y (0-9) : "; cin >> userY;

    Ambulance aList[MAX];
    int aCount = readVehicles(aList);
    int nearest = getClosestVehicle(userX, userY, aList, aCount);

    if (nearest == -1) {
        cout << " No ambulance available!" << endl;
        return;
    }

    Booking b;
    Booking bList[MAX];
    int bCount = readRequests(bList);
    b.requestCode   = makeId("B", bCount);
    b.userId      = u.patientId;
    b.CarID = aList[nearest].Car;
    b.userX       = userX;
    b.userY       = userY;
    b.emergencyType    = "critical";
    b.urgencyLevel    = 1;
    b.status      = "confirmed";

    storeRequest(b);
    aList[nearest].status = "busy";
    rewriteVehicles(aList, aCount);

    float dist = getDistance(userX, userY, aList[nearest].locX, aList[nearest].locY);
    float eta  = dist / 0.5;

    cout << "[SOS] Dispatched: " << aList[nearest].Carname << endl;
    cout << "[SOS] Driver    : " << aList[nearest].driverName << endl;
    cout << "[SOS] ETA       : " << eta << " minutes" << endl;
    cout << "[SOS] Booking ID: " << b.requestCode << endl;
}

void cancelRequest(User u) {
    drawBorder();
    cout << "        CANCEL BOOKING" << endl;
    drawBorder();

    Booking bList[MAX];
    int bCount = readRequests(bList);
    int found = 0;

    cout << "Your Bookings:" << endl;
    for (int i = 0; i < bCount; i++) {
        if (bList[i].userId == u.patientId && bList[i].status == "confirmed") {
            cout << "  ID: " << bList[i].requestCode
                 << " | Case: " << bList[i].emergencyType
                 << " | Ambulance: " << bList[i].CarID << endl;
            found = 1;
        }
    }

    if (!found) { cout << "No active bookings!" << endl; return; }

    string bId;
    cout << "Enter Booking ID to cancel : "; cin >> bId;

    int cancelled = 0;
    for (int i = 0; i < bCount; i++) {
        if (bList[i].requestCode == bId && bList[i].userId == u.patientId) {
            bList[i].status = "cancelled";
            Ambulance aList[MAX];
            int aCount = readVehicles(aList);
            for (int j = 0; j < aCount; j++) {
                if (aList[j].Car == bList[i].CarID) {
                    aList[j].status = "available";
                    break;
                }
            }
            rewriteVehicles(aList, aCount);
            cancelled = 1;
        }
    }

    if (cancelled) {
        updateRequests(bList, bCount);
        User uList[MAX]; int uCount = readPatients(uList);
        for (int i = 0; i < uCount; i++) {
            if (uList[i].patientId == u.patientId) {
                uList[i].totalCancel++;
                if (uList[i].totalCancel >= 3) {
                    uList[i].isBlocked = 1;
                    cout <<  "Warning: Account blocked after 3 cancellations!" << endl;
                } else {
                    cout << " Cancel warning: " << uList[i].totalCancel << "/3" << endl;
                }
                break;
            }
        }
        updatePatientFile(uList, uCount);
        cout << " Booking cancelled!" << endl;
    } else {
        cout << "[!] Booking not found!" << endl;
    }
}

void myRecords(User u) {
    drawBorder();
    cout << "        MY BOOKING HISTORY" << endl;
    drawBorder();
    Booking bList[MAX]; int bCount = readRequests(bList);
    int found = 0;
    for (int i = 0; i < bCount; i++) {
        if (bList[i].userId == u.patientId) {
            cout << "Booking ID  : " << bList[i].requestCode << endl;
            cout << "Ambulance   : " << bList[i].CarID << endl;
            cout << "Case Type   : " << bList[i].emergencyType << endl;
            cout << "Status      : " << bList[i].status << endl;
            drawBorder();
            found = 1;
        }
    }
    if (!found) cout << "No bookings found!" << endl;
}

// ===========================================================
// Ambulance add, remove, update, shift change korar function 
// Admin o Driver dujone ei part use korte parbe. Admin e add/remove option , driver e update option ace.
//============================================================
void addNewCar() {
    Ambulance a;
    drawBorder(); cout << "        ADD AMBULANCE" << endl; drawBorder();
    
    Driver dList[MAX]; 
    int dCount = readStaff(dList);
    
    if (dCount == 0) {
        cout << " No registered drivers found!" << endl;
        cout << " Please register a driver first." << endl;
        return;
    }
    
    cout << "Ambulance Name              : "; cin.ignore(); getline(cin, a.Carname);
    
    cout << "\n--- Select Registered Driver ---" << endl;
    for (int i = 0; i < dCount; i++) {
        cout << " " << i + 1 << ". " << dList[i].fullName << " (Phone: " << dList[i].phone << ")" << endl;
    }
    
    int driverChoice;
    cout << "Select Driver (1-" << dCount << ") : "; 
    cin >> driverChoice;
    
    if (driverChoice < 1 || driverChoice > dCount) {
        cout << " Invalid choice! Setting driver as Unassigned." << endl;
        a.driverName = "Unassigned";
    } else {
        a.driverName = dList[driverChoice - 1].fullName;
    }
    
    cout << "Type (ICU/Basic)            : "; cin >> a.CarType;
    cout << "Shift (morning/evening/night): "; cin >> a.shift;
    cout << "Location X (0-9)            : "; cin >> a.locX;
    cout << "Location Y (0-9)            : "; cin >> a.locY;
    
    a.status = "available";
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    a.Car = makeId("A", aCount);
    
    NewCar(a);
    cout << "\n[OK] Ambulance added successfully! ID: " << a.Car << endl;
}

void showAllCars() {
    drawBorder(); cout << "        ALL AMBULANCES" << endl; drawBorder();
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    if (aCount == 0) { cout << "[!] No ambulances found!" << endl; return; }
    for (int i = 0; i < aCount; i++) {
        cout << "ID     : " << aList[i].Car << endl;
        cout << "Name   : " << aList[i].Carname << endl;
        cout << "Driver : " << aList[i].driverName << endl;
        cout << "Type   : " << aList[i].CarType << endl;
        cout << "Loc    : (" << aList[i].locX << ", " << aList[i].locY << ")" << endl;
        cout << "Status : " << aList[i].status << endl;
        cout << "Shift  : " << aList[i].shift << endl;
        drawBorder();
    }
}

void changeCarStatus() {
    string carId, newStatus;
    showAllCars();
    cout << "Ambulance ID       : "; cin >> carId;
    cout << "New Status (available/busy) : "; cin >> newStatus;
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    int found = 0;
    for (int i = 0; i < aCount; i++)
        if (aList[i].Car == carId) { aList[i].status = newStatus; found = 1; }
    if (found) { rewriteVehicles(aList, aCount); cout << " Changes saved!" << endl; }
    else cout << "Record not found!" << endl;
}

void changeCarShift() {
    string carId, newShift;
    showAllCars();
    cout << "Ambulance ID : "; cin >> carId;
    cout << "New Shift (morning/evening/night/off) : "; 
    cin >> newShift;
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    int found = 0;
    for (int i = 0; i < aCount; i++)
        if (aList[i].Car == carId) {
            aList[i].shift = newShift;
            if (newShift == "off") aList[i].status = "busy";
            found = 1;
        }
    if (found) { rewriteVehicles(aList, aCount);
         cout << " Changes saved!" << endl; }
    else cout << "Record not found!" << endl;
}

void changeCarLocation() {
    string carId; float newX, newY;
    showAllCars();
    cout << "Ambulance ID : "; cin >> carId;
    cout << "New X (0-9)  : "; cin >> newX;
    cout << "New Y (0-9)  : "; cin >> newY;
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    int found = 0;
    for (int i = 0; i < aCount; i++)
        if (aList[i].Car == carId) { aList[i].locX = newX; aList[i].locY = newY; found = 1; }
    if (found) { rewriteVehicles(aList, aCount); cout << "Changes saved!" << endl; }
    else cout << "Record not found!" << endl;
}

void removeCar() {
    string carId;
    showAllCars();
    cout << "Ambulance ID to remove : "; cin >> carId;
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    Ambulance newList[MAX]; int newCount = 0; int found = 0;
    for (int i = 0; i < aCount; i++)
        if (aList[i].Car == carId) found = 1;
        else newList[newCount++] = aList[i];
    if (found) { rewriteVehicles(newList, newCount); 
        cout << " Removed successfully!" << endl; }
    else cout << " Record not found!" << endl;
}

// ============================================================
//  ADMIN PANEL — PHASE 7
// ============================================================

// ==================== PHASE 6 : ADMIN PANEL + REPORT ====================
// Admin sob patient, ambulance, booking dekhte parbe
// Patient delete, unblock korte parbe
// System report dekhte parbe

void showAllPatients() {
    drawBorder(); cout << "        ALL PATIENTS" << endl; drawBorder();
    User uList[MAX]; int uCount = readPatients(uList);
    if (uCount == 0) { cout << " No users found!" << endl; return; }
    for (int i = 0; i < uCount; i++) {
        cout << "ID      : " << uList[i].patientId << endl;
        cout << "Name    : " << uList[i].patientName << endl;
        cout << "Phone   : " << uList[i].phone << endl;
        cout << "Cancels : " << uList[i].totalCancel << endl;
        cout << "Blocked : " << (uList[i].isBlocked ? "YES" : "NO") << endl;
        drawBorder();
    }
}

void restorePatient() {
    drawBorder(); cout << "        UNBLOCK USER" << endl; drawBorder();
    showAllPatients();
    string uid;
    cout << "Enter User ID to unblock : "; cin >> uid;
    User uList[MAX]; int uCount = readPatients(uList);
    int found = 0;
    for (int i = 0; i < uCount; i++)
        if (uList[i].patientId == uid) { uList[i].isBlocked = 0; uList[i].totalCancel = 0; found = 1; }
    if (found) { updatePatientFile(uList, uCount); cout << "[OK] User unblocked!" << endl; }
    else cout << "User not found!" << endl;
}

void showAllRequests() {
    drawBorder(); cout << "        ALL BOOKINGS" << endl; drawBorder();
    Booking bList[MAX]; int bCount = readRequests(bList);
    if (bCount == 0) { cout << " No bookings found!" << endl; return; }
    for (int i = 0; i < bCount; i++) {
        cout << "Booking  : " << bList[i].requestCode << endl;
        cout << "User     : " << bList[i].userId << endl;
        cout << "Ambulance: " << bList[i].CarID << endl;
        cout << "Case     : " << bList[i].emergencyType << endl;
        cout << "Status   : " << bList[i].status << endl;
        drawBorder();
    }
}

void showReport() {
    drawBorder(); cout << "        SYSTEM REPORT" << endl; drawBorder();
    Booking bList[MAX]; int bCount = readRequests(bList);
    int total = bCount, confirmed = 0, cancelled = 0, critical = 0, serious = 0, normal = 0;
    for (int i = 0; i < bCount; i++) {
        if (bList[i].status == "confirmed") confirmed++;
        if (bList[i].status == "cancelled") cancelled++;
        if (bList[i].emergencyType == "critical") critical++;
        if (bList[i].emergencyType == "serious")  serious++;
        if (bList[i].emergencyType == "normal")   normal++;
    }
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    int available = 0, busy = 0;
    for (int i = 0; i < aCount; i++) {
        if (aList[i].status == "available") available++;
        else busy++;
    }
    User uList[MAX]; int uCount = readPatients(uList);
    int blocked = 0;
    for (int i = 0; i < uCount; i++) if (uList[i].isBlocked) blocked++;

    cout << "Total Bookings    : " << total << endl;
    cout << "Confirmed         : " << confirmed << endl;
    cout << "Cancelled         : " << cancelled << endl;
    cout << "Critical Cases    : " << critical << endl;
    cout << "Serious Cases     : " << serious << endl;
    cout << "Normal Cases      : " << normal << endl;
    drawBorder();
    cout << "Total Ambulances  : " << aCount << endl;
    cout << "Available         : " << available << endl;
    cout << "Busy              : " << busy << endl;
    drawBorder();
    cout << "Total Patients    : " << uCount << endl;
    cout << "Blocked Accounts  : " << blocked << endl;
    drawBorder();
}

//========================================================================
// ==================== dashboard er option ei part e ====================

void patientDashboard(User u) {
    int choice;
    while (1) {
        drawBorder();
        cout << "   USER DASHBOARD - " << u.patientName << endl;
        drawBorder();
        cout << " 1. Call for Help" << endl;
        cout << " 2. Emergency Alert" << endl;
        cout << " 3. Cancel Booking" << endl;
        cout << " 4. My Records" << endl;
        cout << " 5. View All Cars" << endl;
        cout << " 0. Logout" << endl;
        drawBorder();
        cout << " Choice: "; cin >> choice;
        if      (choice == 0) break;
        else if (choice == 1) requestAmbulance(u);
        else if (choice == 2) emergencyDispatch(u);
        else if (choice == 3) cancelRequest(u);
        else if (choice == 4) myRecords(u);
        else if (choice == 5) showAllCars();
        else cout << "Wrong input!" << endl;
    }
}

void showMyCar(string driverName) {
    drawBorder(); cout << "        MY AMBULANCE" << endl; drawBorder();
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    int found = 0;
    for (int i = 0; i < aCount; i++) {
        if (aList[i].driverName == driverName) {
            cout << "ID     : " << aList[i].Car << endl;
            cout << "Name   : " << aList[i].Carname << endl;
            cout << "Type   : " << aList[i].CarType << endl;
            cout << "Loc    : (" << aList[i].locX << ", " << aList[i].locY << ")" << endl;
            cout << "Status : " << aList[i].status << endl;
            cout << "Shift  : " << aList[i].shift << endl;
            drawBorder();
            found = 1;
        }
    }
    if (!found) cout << "[!] No assigned ambulance found for " << driverName << endl;
}

void changeCarStatusByDriver(string driverName) {
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    int found = -1;
    for (int i = 0; i < aCount; i++) {
        if (aList[i].driverName == driverName) { found = i; break; }
    }
    if (found == -1) { cout << "[!] No assigned ambulance found for " << driverName << "!" << endl; return; }

    cout << "Assigned Car ID: " << aList[found].Car << " (" << aList[found].Carname << ")" << endl;
    cout << "Current Status : " << aList[found].status << endl;
    cout << "New Status (available/busy) : "; cin >> aList[found].status;
    rewriteVehicles(aList, aCount);
    cout << "[OK] Status updated successfully!" << endl;
}

void changeCarShiftByDriver(string driverName) {
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    int found = -1;
    for (int i = 0; i < aCount; i++) {
        if (aList[i].driverName == driverName) { found = i; break; }
    }
    if (found == -1) { cout << "[!] No assigned ambulance found for " << driverName << "!" << endl; return; }

    cout << "Assigned Car ID: " << aList[found].Car << " (" << aList[found].Carname << ")" << endl;
    cout << "Current Shift  : " << aList[found].shift << endl;
    cout << "New Shift (morning/evening/night/off) : "; cin >> aList[found].shift;
    if (aList[found].shift == "off") aList[found].status = "busy";
    rewriteVehicles(aList, aCount);
    cout << "[OK] Shift updated successfully!" << endl;
}

void changeCarLocationByDriver(string driverName) {
    Ambulance aList[MAX]; int aCount = readVehicles(aList);
    int found = -1;
    for (int i = 0; i < aCount; i++) {
        if (aList[i].driverName == driverName) { found = i; break; }
    }
    if (found == -1) { cout << "[!] No assigned ambulance found for " << driverName << "!" << endl; return; }

    cout << "Assigned Car ID: " << aList[found].Car << " (" << aList[found].Carname << ")" << endl;
    cout << "Current Location: (" << aList[found].locX << ", " << aList[found].locY << ")" << endl;
    cout << "New X (0-9) : "; cin >> aList[found].locX;
    cout << "New Y (0-9) : "; cin >> aList[found].locY;
    rewriteVehicles(aList, aCount);
    cout << "[OK] Location updated successfully!" << endl;
}

void staffDashboard(Driver d) {
    int choice;
    while (1) {
        drawBorder();
        cout << "   OPERATOR PANEL - " << d.fullName << endl;
        drawBorder();
        cout << " 1. View My Ambulance" << endl;
        cout << " 2. Update My Ambulance Status" << endl;
        cout << " 3. Update My Shift" << endl;
        cout << " 4. Update My Location" << endl;
        cout << " 0. Logout" << endl;
        drawBorder();
        cout << " Choice: "; cin >> choice;
        if      (choice == 0) break;
        else if (choice == 1) showMyCar(d.fullName);
        else if (choice == 2) changeCarStatusByDriver(d.fullName);
        else if (choice == 3) changeCarShiftByDriver(d.fullName);
        else if (choice == 4) changeCarLocationByDriver(d.fullName);
        else cout << "Wrong input!" << endl;
    }
}

void deletePatient() {
    drawBorder();
    cout << "        DELETE PATIENT" << endl;
    drawBorder();

    User uList[MAX]; int uCount = readPatients(uList);
    if (uCount == 0) { cout << " No patients found!" << endl; return; }

    cout << left << "ID" << "\t" << "Name" << "\t\t" << "Phone" << endl;
    cout << "--------------------------------------------" << endl;
    for (int i = 0; i < uCount; i++)
        cout << uList[i].patientId << "\t" << uList[i].patientName << "\t\t" << uList[i].phone << endl;

    drawBorder();
    string delId;
    cout << "Enter Patient ID to delete : "; cin >> delId;

    User newList[MAX]; int newCount = 0; int found = 0;
    for (int i = 0; i < uCount; i++) {
        if (uList[i].patientId == delId) found = 1;
        else newList[newCount++] = uList[i];
    }

    if (found) {
        updatePatientFile(newList, newCount);
        cout << " Patient deleted!" << endl;
    } else {
        cout << " Patient ID not found!" << endl;
    }
}

void adminDashboard() {
    int choice;
    while (1) {
        drawBorder();
        cout << "   CONTROL CENTER" << endl;
        drawBorder();
        cout << " 1. Add New Car" << endl;
        cout << " 2. View All Cars" << endl;
        cout << " 3. Remove Car" << endl;
        cout << " 4. Update Car Status" << endl;
        cout << " 5. Update Car Shift" << endl;
        cout << " 6. Update Car Location" << endl;
        cout << " 7. View All Patients" << endl;
        cout << " 8. Unblock Patient" << endl;
        cout << " 9. View All Bookings" << endl;
        cout << "10. System Report" << endl;
        cout << "11. Delete Patient" << endl;
        cout << " 0. Back to Main Menu" << endl;
        drawBorder();
        cout << " Choice: ";
      if (!(cin >> choice)) { 
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
      }
        if (choice == 0) {
            cout << "[<<] Logging out from Admin Panel..." << endl;
            break;
        }
        else if (choice == 1)  addNewCar();
        else if (choice == 2)  showAllCars();
        else if (choice == 3)  removeCar();
        else if (choice == 4)  changeCarStatus();
        else if (choice == 5)  changeCarShift();
        else if (choice == 6)  changeCarLocation();
        else if (choice == 7)  showAllPatients();
        else if (choice == 8)  restorePatient();
        else if (choice == 9)  showAllRequests();
        else if (choice == 10) showReport();
        else if (choice == 11) deletePatient();
        else cout << "Wrong input!" << endl;
        cout << "\nPress Enter to continue in Admin Dashboard...";
        cin.ignore(1000, '\n');
        cin.get();
    }
}
// MAIN MENU 
// Program start hoy ekhane
// User choose kore se ki korte cay

int main() {
    int choice;
    while (1) {
        drawBorder();
        cout << "   Emergency Ambulance Finding System " << endl;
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
        else if (choice == 1) {
            if (adminAccess()) adminDashboard();
        }
        else if (choice == 2) newPatientReg();
        else if (choice == 3)  {
            User u = patientLogin();
            if (u.patientId != "") patientDashboard(u);
        }
        else if (choice == 4) newStaffReg();
        else if (choice == 5) {
            Driver d = staffLogin();
            if (d.driverId != "") staffDashboard(d);
        }
        else cout << "Wrong input 🙂" << endl;
    }
    return 0;
}
