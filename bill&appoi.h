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

class billing_manager {
private:
    vector<service_bill> service_bills;

public:

    billing_manager() {
        loadBills();
    }

    void saveBills() {
        json jArray = json::array();
        for (auto& b : service_bills) {
            json j;
            j["b_id"] = b.get_bill_id();
            j["p_id"] = b.get_pid();
            j["amount"] = b.get_amount();
            j["status"] = b.get_status(); // دي بترجع string "Paid" أو "Unpaid"
            jArray.push_back(j);
        }
        ofstream f("bills.json");
        f << jArray.dump(4);
    }

    void loadBills() {
        ifstream f("bills.json");
        if (!f.is_open()) return;
        json jArray; f >> jArray;
        service_bills.clear();
        for (auto& j : jArray) {
            service_bill temp;
            temp.set_bill_id(j["b_id"]);
            temp.set_pid(j["p_id"]);
            temp.set_amount(j["amount"]);
            temp.set_paid(j["status"] == "Paid"); // بيحول النص لـ bool
            service_bills.push_back(temp);
        }
    }

    void generateInvoice() {
        service_bill bill;
        int id, pid;
        double amt;
        string desc;

        cout << "\n--- Generate New Bill ---\n";
        cout << "Enter Invoice ID: ";
        cin >> id;
        cout << "Enter Patient ID: ";
        cin >> pid;
        cout << "Enter Amount: ";
        cin >> amt;
        cout << "Enter Service Description: ";
        cin.ignore();
        getline(cin, desc);

        bill.set_bill_id(id);
        bill.set_pid(pid);
        bill.set_amount(amt);
        bill.set_desc(desc);

        service_bills.push_back(bill);
        cout << "Invoice generated successfully! 🧾\n";
        service_bills.push_back(bill);
    }

    void showAllBills() {
        if (service_bills.empty()) {
            cout << "No bills found!\n";
            return;
        }

        cout << "\n-----------------------------------------------------------\n";
        cout << left << setw(10) << "Bill ID" << setw(10) << "Pat ID" << setw(15) << "Amount" << setw(15) << "Status" << "Date" << endl;
        cout << "-----------------------------------------------------------\n";

        for (auto& bill : service_bills) {
            cout << left << setw(10) << bill.get_bill_id()
                << setw(10) << bill.get_pid()
                << setw(15) << bill.get_amount()
                << setw(15) << bill.get_status()
                << bill.get_date() << endl;
        }
    }

    void markAsPaid(int id) {
        for (auto& bill : service_bills) {
            if (bill.get_bill_id() == id) {
                bill.set_paid(true);
                cout << "Bill ID " << id << " marked as PAID! 💰\n";
                return;
            }
        }
        cout << "Bill ID not found!\n";
    }

    double calculateTotalRevenue() {
        double total = 0;
        for (auto& bill : service_bills) {
            if (bill.get_status() == "Paid") {
                total += bill.get_amount();
            }
        }
        return total;
    }
};

// =============================================================================================================

class appointment_manager {
private:
    vector<appointment> appointments;

public:
    void addAppointment() {
        appointment app;
        int id, pid, did;

        cout << "\n--- Book New Appointment ---\n";
        cout << "Enter Appointment ID: ";
        cin >> id;
        cout << "Enter Patient ID: ";
        cin >> pid;
        cout << "Enter Doctor ID: ";
        cin >> did;

        app.set_aid(id);
        app.set_pid(pid);
        app.set_did(did);


        appointments.push_back(app);
        cout << "Appointment booked successfully at: " << app.get_date() << " ✅\n";

        appointments.push_back(app);
    }

    void showAllAppointments() {
        if (appointments.empty()) {
            cout << "No appointments found!\n";
            return;
        }

        cout << "\n--- All Appointments ---\n";
        for (auto& app : appointments) {
            cout << "App ID: " << app.get_aid()
                << " | Patient ID: " << app.get_pid()
                << " | Doctor ID: " << app.get_did()
                << " | Date: " << app.get_date() << endl;
        }
    }

    void cancelAppointment(int id) {
        for (int i = 0; i < appointments.size(); i++) {
            if (appointments[i].get_aid() == id) {
                appointments.erase(appointments.begin() + i);
                cout << "Appointment cancelled! 🗑️\n";
                return;
            }
        }
        cout << "Appointment ID not found!\n";
    }
};