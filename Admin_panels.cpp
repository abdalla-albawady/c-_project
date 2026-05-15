#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <ctime>
#include "json.hpp"
#include <fstream>
#include "data_register.h" 
#include "bill&appoi.h"
#include "pa.h"
#include "doc.h"





using nlohmann::json;
using namespace std;





void showMainMenu() {
    cout << "\n=====================================" << endl;
    cout << "   HOSPITAL MANAGEMENT SYSTEM UI" << endl;
    cout << "=====================================" << endl;
    cout << "Login as:" << endl;
    cout << "1. Admin (Full Access)" << endl;
    cout << "2. Doctor" << endl;
    cout << "3. Patient" << endl;
    cout << "0. Exit" << endl;
    cout << "Choice: ";
}


int main() {
    doctor_manager dm;
    pateint_maneger pm;
    appointment_manager am;
    billing_manager bm;

    int mainChoice;

    do {
        showMainMenu();
        cin >> mainChoice;

        switch (mainChoice) {
        case 1: {
            // ADMIN
                int adminChoice;
            do {
                cout << "\n--- ADMIN PANEL ---" << endl;
                cout << "1. Manage Patients (Add/Update/Delete/View)" << endl;
                cout << "2. Manage Doctors (Add/Update/Delete/View)" << endl;
                cout << "3. Manage Appointments (View All/Cancel)" << endl;
                cout << "4. Billing (Generate/View/Paid)" << endl;
                cout << "0. Back to Main Menu" << endl;
                cout << "Choice: ";
                cin >> adminChoice;

                if (adminChoice == 1) {
                    int sub;
                    cout << "1-Add 2-Update 3-View 4-Delete: "; cin >> sub;
                    if (sub == 1) pm.setdata();
                    else if (sub == 2) { int id; cout << "Enter ID: "; cin >> id; pm.updatePatient(id); }
                    else if (sub == 3) pm.GetPatientDetails();
                    else if (sub == 4) pm.deletePatient();
                }
                else if (adminChoice == 2) {
                    int sub;
                    cout << "1-Add 2-Update 3-View 4-Delete: "; cin >> sub;
                    if (sub == 1) dm.setdata();
                    else if (sub == 2) { int id; cout << "Enter ID: "; cin >> id; dm.updateDoctor(id); }
                    else if (sub == 3) dm.getDoctorDetails();
                    else if (sub == 4) dm.deleteDoctor();
                }
                else if (adminChoice == 3) {
                    int sub;
                    cout << "1-Show All 2-Cancel: "; cin >> sub;
                    if (sub == 1) am.showAllAppointments();
                    else if (sub == 2) { int id; cout << "Enter App ID: "; cin >> id; am.cancelAppointment(id); }
                }
                else if (adminChoice == 4) {
                    int sub;
                    cout << "1-New Bill 2-Show All 3-Mark Paid: "; cin >> sub;
                    if (sub == 1) bm.generateInvoice();
                    else if (sub == 2) bm.showAllBills();
                    else if (sub == 3) { int id; cout << "Enter Bill ID: "; cin >> id; bm.markAsPaid(id); }
                }
            } while (adminChoice != 0);
            break;
        }

        case 2: { // DOCTOR 
            int docChoice;
            do {
                cout << "\n--- DOCTOR PANEL ---" << endl;
                cout << "1. Register/Set My Data" << endl;
                cout << "2. Update My Profile" << endl;
                cout << "3. View My Details" << endl;
                cout << "4. Show All Appointments" << endl;
                cout << "5. Add/Book Appointment" << endl;
                cout << "6. Cancel Appointment" << endl;
                cout << "0. Logout" << endl;
                cout << "Choice: ";
                cin >> docChoice;

                switch (docChoice) {
                case 1: dm.setdata(); break;
                case 2: { int id; cout << "Enter your ID: "; cin >> id; dm.updateDoctor(id); break; }
                case 3: dm.getDoctorDetails(); break;
                case 4: am.showAllAppointments(); break;
                case 5: am.addAppointment(); break;
                case 6: { int id; cout << "Enter App ID: "; cin >> id; am.cancelAppointment(id); break; }
                }
            } while (docChoice != 0);
            break;
        }

        case 3: { // PATIENT 
            int patChoice;
            do {
                cout << "\n--- PATIENT PANEL ---" << endl;
                cout << "1. Register (Set Data)" << endl;
                cout << "2. Update My Info" << endl;
                cout << "3. View My Details" << endl;
                cout << "4. Delete My Account" << endl;
                cout << "5. Book Appointment" << endl;
                cout << "6. Cancel My Appointment" << endl;
                cout << "0. Logout" << endl;
                cout << "Choice: ";
                cin >> patChoice;

                switch (patChoice) {
                case 1: pm.setdata(); break;
                case 2: {
                    int id; cout << "Enter your ID: ";
                    cin >> id; pm.updatePatient(id);
                    break;
                }

                case 3:
                    pm.GetPatientDetails();
                    break;

                case 4:
                    pm.deletePatient();
                    break;

                case 5:
                    am.addAppointment();
                    break;

                case 6: {
                    int id; cout << "Enter App ID: ";
                    cin >> id; am.cancelAppointment(id);
                    break;
                }
                }
            } while (patChoice != 0);
            break;
        }
        }
    } while (mainChoice != 0);

    cout << "System Closed." << endl;
    return 0;
}