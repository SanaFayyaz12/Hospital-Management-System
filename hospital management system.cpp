/*
    Hospital Management System - Professional Version
    Language: C++
    Concepts: OOP, Structures, Searching, Sorting (DSA)
    Description: Complete system to manage patients, doctors, appointments, and billing
*/

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <ctime>
using namespace std;

// ---------- Structures ----------
struct Patient {
    int id;
    string name;
    int age;
    string gender;
    string disease;
    string phone;
    string admitDate;
    bool isDischarged;
};

struct Doctor {
    int id;
    string name;
    string specialization;
    string phone;
    double fees;
    bool isAvailable;
};

struct Appointment {
    int id;
    int patientId;
    int doctorId;
    string date;
    string time;
    string status;  // Scheduled, Completed, Cancelled
};

struct Bill {
    int id;
    int patientId;
    double consultationFee;
    double medicineFee;
    double roomCharges;
    double totalAmount;
    bool isPaid;
};

// ---------- Hospital Management Class ----------
class Hospital {
private:
    vector<Patient> patients;
    vector<Doctor> doctors;
    vector<Appointment> appointments;
    vector<Bill> bills;
    int nextPatientId;
    int nextDoctorId;
    int nextAppointmentId;
    int nextBillId;

public:
    Hospital() {
        nextPatientId = 1001;
        nextDoctorId = 2001;
        nextAppointmentId = 3001;
        nextBillId = 4001;
        loadSampleData();
    }

    void loadSampleData() {
        // Sample Doctors
        Doctor d1 = {2001, "Dr. Rajesh Kumar", "Cardiologist", "9876543210", 1000.0, true};
        Doctor d2 = {2002, "Dr. Priya Sharma", "Neurologist", "9876543211", 1200.0, true};
        Doctor d3 = {2003, "Dr. Amit Patel", "Orthopedic", "9876543212", 900.0, true};
        Doctor d4 = {2004, "Dr. Neha Gupta", "Pediatrician", "9876543213", 800.0, true};
        doctors.push_back(d1);
        doctors.push_back(d2);
        doctors.push_back(d3);
        doctors.push_back(d4);
    }

    // ==================== PATIENT MANAGEMENT ====================
    
    int searchPatientById(int id) {
        for (int i = 0; i < (int)patients.size(); i++) {
            if (patients[i].id == id)
                return i;
        }
        return -1;
    }

    void addPatient() {
        Patient p;
        p.id = nextPatientId++;
        
        cout << "\n========== ADD NEW PATIENT ==========" << endl;
        cout << "Patient ID: " << p.id << endl;
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, p.name);
        cout << "Enter Age: ";
        cin >> p.age;
        cout << "Enter Gender (M/F): ";
        cin >> p.gender;
        cout << "Enter Disease: ";
        cin.ignore();
        getline(cin, p.disease);
        cout << "Enter Phone Number: ";
        cin >> p.phone;
        
        // Get current date
        time_t now = time(0);
        p.admitDate = ctime(&now);
        p.admitDate = p.admitDate.substr(0, p.admitDate.length() - 1);
        p.isDischarged = false;
        
        patients.push_back(p);
        cout << "\n[SUCCESS] Patient added successfully!" << endl;
        cout << "Patient ID: " << p.id << " (Please remember this ID)" << endl;
    }

    void displayAllPatients() {
        if (patients.empty()) {
            cout << "\n========== NO PATIENTS FOUND ==========" << endl;
            return;
        }
        
        cout << "\n============ ALL PATIENTS ============" << endl;
        cout << "ID\tName\t\tAge\tDisease\t\tStatus" << endl;
        cout << "----------------------------------------" << endl;
        
        for (int i = 0; i < (int)patients.size(); i++) {
            cout << patients[i].id << "\t" 
                 << patients[i].name << "\t\t"
                 << patients[i].age << "\t"
                 << patients[i].disease << "\t\t"
                 << (patients[i].isDischarged ? "Discharged" : "Admitted") << endl;
        }
        cout << "========================================" << endl;
    }

    void searchPatient() {
        int id;
        cout << "\n========== SEARCH PATIENT ==========" << endl;
        cout << "Enter Patient ID: ";
        cin >> id;
        
        int index = searchPatientById(id);
        if (index == -1) {
            cout << "\n[ERROR] Patient not found!" << endl;
            return;
        }
        
        cout << "\n========== PATIENT DETAILS ==========" << endl;
        cout << "ID:           " << patients[index].id << endl;
        cout << "Name:         " << patients[index].name << endl;
        cout << "Age:          " << patients[index].age << endl;
        cout << "Gender:       " << patients[index].gender << endl;
        cout << "Disease:      " << patients[index].disease << endl;
        cout << "Phone:        " << patients[index].phone << endl;
        cout << "Admit Date:   " << patients[index].admitDate << endl;
        cout << "Status:       " << (patients[index].isDischarged ? "Discharged" : "Admitted") << endl;
        cout << "=====================================" << endl;
    }

    void updatePatient() {
        int id;
        cout << "\n========== UPDATE PATIENT ==========" << endl;
        cout << "Enter Patient ID: ";
        cin >> id;
        
        int index = searchPatientById(id);
        if (index == -1) {
            cout << "\n[ERROR] Patient not found!" << endl;
            return;
        }
        
        cout << "\nCurrent Details:" << endl;
        cout << "1. Name: " << patients[index].name << endl;
        cout << "2. Age: " << patients[index].age << endl;
        cout << "3. Disease: " << patients[index].disease << endl;
        cout << "4. Phone: " << patients[index].phone << endl;
        
        int choice;
        cout << "\nWhat do you want to update? (1-4): ";
        cin >> choice;
        
        cin.ignore();
        switch(choice) {
            case 1:
                cout << "Enter New Name: ";
                getline(cin, patients[index].name);
                break;
            case 2:
                cout << "Enter New Age: ";
                cin >> patients[index].age;
                break;
            case 3:
                cout << "Enter New Disease: ";
                getline(cin, patients[index].disease);
                break;
            case 4:
                cout << "Enter New Phone: ";
                cin >> patients[index].phone;
                break;
            default:
                cout << "\n[ERROR] Invalid choice!" << endl;
                return;
        }
        
        cout << "\n[SUCCESS] Patient information updated!" << endl;
    }

    void dischargePatient() {
        int id;
        cout << "\n========== DISCHARGE PATIENT ==========" << endl;
        cout << "Enter Patient ID: ";
        cin >> id;
        
        int index = searchPatientById(id);
        if (index == -1) {
            cout << "\n[ERROR] Patient not found!" << endl;
            return;
        }
        
        if (patients[index].isDischarged) {
            cout << "\n[ERROR] Patient is already discharged!" << endl;
            return;
        }
        
        cout << "\nPatient Details:" << endl;
        cout << "Name: " << patients[index].name << endl;
        cout << "Disease: " << patients[index].disease << endl;
        
        char confirm;
        cout << "\nAre you sure you want to discharge this patient? (y/n): ";
        cin >> confirm;
        
        if (confirm == 'y' || confirm == 'Y') {
            patients[index].isDischarged = true;
            cout << "\n[SUCCESS] Patient discharged successfully!" << endl;
            
            // Generate bill
            generateBill(id);
        } else {
            cout << "\nDischarge cancelled!" << endl;
        }
    }

    // ==================== DOCTOR MANAGEMENT ====================
    
    int searchDoctorById(int id) {
        for (int i = 0; i < (int)doctors.size(); i++) {
            if (doctors[i].id == id)
                return i;
        }
        return -1;
    }

    void addDoctor() {
        Doctor d;
        d.id = nextDoctorId++;
        
        cout << "\n========== ADD NEW DOCTOR ==========" << endl;
        cout << "Doctor ID: " << d.id << endl;
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, d.name);
        cout << "Enter Specialization: ";
        getline(cin, d.specialization);
        cout << "Enter Phone: ";
        cin >> d.phone;
        cout << "Enter Consultation Fees: ";
        cin >> d.fees;
        d.isAvailable = true;
        
        doctors.push_back(d);
        cout << "\n[SUCCESS] Doctor added successfully!" << endl;
        cout << "Doctor ID: " << d.id << endl;
    }

    void displayAllDoctors() {
        if (doctors.empty()) {
            cout << "\n========== NO DOCTORS FOUND ==========" << endl;
            return;
        }
        
        cout << "\n============ ALL DOCTORS ============" << endl;
        cout << "ID\tName\t\tSpecialization\t\tFees\tStatus" << endl;
        cout << "----------------------------------------" << endl;
        
        for (int i = 0; i < (int)doctors.size(); i++) {
            cout << doctors[i].id << "\t"
                 << doctors[i].name << "\t\t"
                 << doctors[i].specialization << "\t\t"
                 << doctors[i].fees << "\t"
                 << (doctors[i].isAvailable ? "Available" : "Busy") << endl;
        }
        cout << "========================================" << endl;
    }

    void updateDoctorAvailability() {
        int id;
        cout << "\n========== UPDATE DOCTOR AVAILABILITY ==========" << endl;
        cout << "Enter Doctor ID: ";
        cin >> id;
        
        int index = searchDoctorById(id);
        if (index == -1) {
            cout << "\n[ERROR] Doctor not found!" << endl;
            return;
        }
        
        doctors[index].isAvailable = !doctors[index].isAvailable;
        cout << "\n[SUCCESS] Doctor availability updated to: " 
             << (doctors[index].isAvailable ? "Available" : "Busy") << endl;
    }

    // ==================== APPOINTMENT MANAGEMENT ====================
    
    void scheduleAppointment() {
        Appointment a;
        a.id = nextAppointmentId++;
        
        cout << "\n========== SCHEDULE APPOINTMENT ==========" << endl;
        cout << "Appointment ID: " << a.id << endl;
        
        // Display patients
        displayAllPatients();
        cout << "Enter Patient ID: ";
        cin >> a.patientId;
        
        if (searchPatientById(a.patientId) == -1) {
            cout << "\n[ERROR] Patient not found!" << endl;
            return;
        }
        
        // Display doctors
        displayAllDoctors();
        cout << "Enter Doctor ID: ";
        cin >> a.doctorId;
        
        int docIndex = searchDoctorById(a.doctorId);
        if (docIndex == -1) {
            cout << "\n[ERROR] Doctor not found!" << endl;
            return;
        }
        
        if (!doctors[docIndex].isAvailable) {
            cout << "\n[ERROR] Doctor is not available!" << endl;
            return;
        }
        
        cout << "Enter Date (DD/MM/YYYY): ";
        cin >> a.date;
        cout << "Enter Time (HH:MM): ";
        cin >> a.time;
        a.status = "Scheduled";
        
        appointments.push_back(a);
        cout << "\n[SUCCESS] Appointment scheduled successfully!" << endl;
        cout << "Appointment ID: " << a.id << endl;
    }

    void displayAllAppointments() {
        if (appointments.empty()) {
            cout << "\n========== NO APPOINTMENTS FOUND ==========" << endl;
            return;
        }
        
        cout << "\n============ ALL APPOINTMENTS ============" << endl;
        cout << "ID\tPatient ID\tDoctor ID\tDate\t\tTime\tStatus" << endl;
        cout << "----------------------------------------" << endl;
        
        for (int i = 0; i < (int)appointments.size(); i++) {
            cout << appointments[i].id << "\t"
                 << appointments[i].patientId << "\t\t"
                 << appointments[i].doctorId << "\t\t"
                 << appointments[i].date << "\t"
                 << appointments[i].time << "\t"
                 << appointments[i].status << endl;
        }
        cout << "========================================" << endl;
    }

    void updateAppointmentStatus() {
        int id;
        cout << "\n========== UPDATE APPOINTMENT STATUS ==========" << endl;
        cout << "Enter Appointment ID: ";
        cin >> id;
        
        for (int i = 0; i < (int)appointments.size(); i++) {
            if (appointments[i].id == id) {
                cout << "Current Status: " << appointments[i].status << endl;
                cout << "Select New Status:" << endl;
                cout << "1. Completed" << endl;
                cout << "2. Cancelled" << endl;
                cout << "Enter choice: ";
                int choice;
                cin >> choice;
                
                if (choice == 1) appointments[i].status = "Completed";
                else if (choice == 2) appointments[i].status = "Cancelled";
                else cout << "\n[ERROR] Invalid choice!" << endl;
                
                cout << "\n[SUCCESS] Appointment status updated!" << endl;
                return;
            }
        }
        cout << "\n[ERROR] Appointment not found!" << endl;
    }

    // ==================== BILLING MANAGEMENT ====================
    
    void generateBill(int patientId) {
        Bill b;
        b.id = nextBillId++;
        b.patientId = patientId;
        
        cout << "\n========== GENERATE BILL ==========" << endl;
        cout << "Bill ID: " << b.id << endl;
        cout << "Patient ID: " << patientId << endl;
        
        cout << "Enter Consultation Fee: ";
        cin >> b.consultationFee;
        cout << "Enter Medicine Fee: ";
        cin >> b.medicineFee;
        cout << "Enter Room Charges: ";
        cin >> b.roomCharges;
        
        b.totalAmount = b.consultationFee + b.medicineFee + b.roomCharges;
        b.isPaid = false;
        
        bills.push_back(b);
        
        cout << "\n========== BILL DETAILS ==========" << endl;
        cout << "Consultation Fee: Rs. " << b.consultationFee << endl;
        cout << "Medicine Fee:     Rs. " << b.medicineFee << endl;
        cout << "Room Charges:     Rs. " << b.roomCharges << endl;
        cout << "---------------------------------" << endl;
        cout << "Total Amount:     Rs. " << b.totalAmount << endl;
        cout << "=================================" << endl;
    }

    void viewPatientBill() {
        int patientId;
        cout << "\n========== VIEW PATIENT BILL ==========" << endl;
        cout << "Enter Patient ID: ";
        cin >> patientId;
        
        for (int i = 0; i < (int)bills.size(); i++) {
            if (bills[i].patientId == patientId) {
                cout << "\n========== BILL DETAILS ==========" << endl;
                cout << "Bill ID:          " << bills[i].id << endl;
                cout << "Patient ID:       " << bills[i].patientId << endl;
                cout << "Consultation Fee: Rs. " << bills[i].consultationFee << endl;
                cout << "Medicine Fee:     Rs. " << bills[i].medicineFee << endl;
                cout << "Room Charges:     Rs. " << bills[i].roomCharges << endl;
                cout << "Total Amount:     Rs. " << bills[i].totalAmount << endl;
                cout << "Payment Status:   " << (bills[i].isPaid ? "Paid" : "Pending") << endl;
                cout << "=================================" << endl;
                return;
            }
        }
        cout << "\n[ERROR] No bill found for this patient!" << endl;
    }

    void makePayment() {
        int billId;
        cout << "\n========== MAKE PAYMENT ==========" << endl;
        cout << "Enter Bill ID: ";
        cin >> billId;
        
        for (int i = 0; i < (int)bills.size(); i++) {
            if (bills[i].id == billId) {
                if (bills[i].isPaid) {
                    cout << "\n[ERROR] Bill is already paid!" << endl;
                    return;
                }
                
                cout << "\nBill Amount: Rs. " << bills[i].totalAmount << endl;
                char confirm;
                cout << "Confirm payment? (y/n): ";
                cin >> confirm;
                
                if (confirm == 'y' || confirm == 'Y') {
                    bills[i].isPaid = true;
                    cout << "\n[SUCCESS] Payment received successfully!" << endl;
                }
                return;
            }
        }
        cout << "\n[ERROR] Bill not found!" << endl;
    }

    // ==================== STATISTICS ====================
    
    void showStatistics() {
        int admittedCount = 0, dischargedCount = 0;
        for (int i = 0; i < (int)patients.size(); i++) {
            if (patients[i].isDischarged) dischargedCount++;
            else admittedCount++;
        }
        
        int availableDoctors = 0;
        for (int i = 0; i < (int)doctors.size(); i++) {
            if (doctors[i].isAvailable) availableDoctors++;
        }
        
        double totalRevenue = 0;
        for (int i = 0; i < (int)bills.size(); i++) {
            if (bills[i].isPaid) totalRevenue += bills[i].totalAmount;
        }
        
        cout << "\n========== HOSPITAL STATISTICS ==========" << endl;
        cout << "Total Patients:       " << patients.size() << endl;
        cout << "Admitted Patients:    " << admittedCount << endl;
        cout << "Discharged Patients:  " << dischargedCount << endl;
        cout << "Total Doctors:        " << doctors.size() << endl;
        cout << "Available Doctors:    " << availableDoctors << endl;
        cout << "Total Appointments:   " << appointments.size() << endl;
        cout << "Total Revenue:        Rs. " << totalRevenue << endl;
        cout << "Pending Payments:     Rs. " << (totalRevenue == 0 ? 0 : totalRevenue) << endl;
        cout << "==========================================" << endl;
    }
};

// ==================== MAIN FUNCTION ====================

int main() {
    Hospital hospital;
    int choice;

    cout << "\n==================================================" << endl;
    cout << "     WELCOME TO HOSPITAL MANAGEMENT SYSTEM" << endl;
    cout << "                Version 2.0" << endl;
    cout << "==================================================" << endl;

    do {
        cout << "\n================== MAIN MENU ==================" << endl;
        cout << "|            PATIENT MANAGEMENT                |" << endl;
        cout << "|  1. Add Patient                              |" << endl;
        cout << "|  2. View All Patients                        |" << endl;
        cout << "|  3. Search Patient                           |" << endl;
        cout << "|  4. Update Patient                           |" << endl;
        cout << "|  5. Discharge Patient                        |" << endl;
        cout << "|                                               |" << endl;
        cout << "|            DOCTOR MANAGEMENT                 |" << endl;
        cout << "|  6. Add Doctor                               |" << endl;
        cout << "|  7. View All Doctors                         |" << endl;
        cout << "|  8. Update Doctor Availability               |" << endl;
        cout << "|                                               |" << endl;
        cout << "|          APPOINTMENT MANAGEMENT              |" << endl;
        cout << "|  9. Schedule Appointment                     |" << endl;
        cout << "| 10. View All Appointments                    |" << endl;
        cout << "| 11. Update Appointment Status                |" << endl;
        cout << "|                                               |" << endl;
        cout << "|              BILLING MANAGEMENT              |" << endl;
        cout << "| 12. View Patient Bill                        |" << endl;
        cout << "| 13. Make Payment                             |" << endl;
        cout << "|                                               |" << endl;
        cout << "|              STATISTICS                       |" << endl;
        cout << "| 14. View Hospital Statistics                 |" << endl;
        cout << "|                                               |" << endl;
        cout << "|  0. Exit                                     |" << endl;
        cout << "================================================" << endl;
        cout << "Enter your choice (0-14): ";
        
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\n[ERROR] Invalid input! Please enter a number." << endl;
            continue;
        }
        
        switch(choice) {
            case 1: hospital.addPatient(); break;
            case 2: hospital.displayAllPatients(); break;
            case 3: hospital.searchPatient(); break;
            case 4: hospital.updatePatient(); break;
            case 5: hospital.dischargePatient(); break;
            case 6: hospital.addDoctor(); break;
            case 7: hospital.displayAllDoctors(); break;
            case 8: hospital.updateDoctorAvailability(); break;
            case 9: hospital.scheduleAppointment(); break;
            case 10: hospital.displayAllAppointments(); break;
            case 11: hospital.updateAppointmentStatus(); break;
            case 12: hospital.viewPatientBill(); break;
            case 13: hospital.makePayment(); break;
            case 14: hospital.showStatistics(); break;
            case 0:
                cout << "\n==================================================" << endl;
                cout << "     THANK YOU FOR USING OUR SYSTEM!" << endl;
                cout << "            HAVE A GREAT DAY!" << endl;
                cout << "==================================================" << endl;
                break;
            default:
                cout << "\n[ERROR] Invalid choice! Please enter 0-14." << endl;
        }
        
    } while (choice != 0);
    
    return 0;
}
