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

// =======================================================================
class doctor_manager {
private:
    vector<docdata> doctors;

public:
    doctor_manager() {
        loadDoctors();
    }
    int id, experience;
    string name, specialization, phone;


    void saveDoctors() {
        json jArray = json::array();
        for (auto& d : doctors) {
            json j;
            j["id"] = d.getid();
            j["name"] = d.getname();
            j["special"] = d.getspecialization();
            j["phone"] = d.getphone();
            j["exp"] = d.getexperience();
            jArray.push_back(j);
        }
        ofstream f("doctors.json");
        f << jArray.dump(4);
    }

    void loadDoctors() {
        ifstream f("doctors.json");
        if (!f.is_open()) return;
        json jArray; f >> jArray;
        doctors.clear();
        for (auto& j : jArray) {
            docdata temp;
            temp.setid(j["id"]);
            temp.setname(j["name"]);
            temp.setspecialization(j["special"]);
            temp.setphone(j["phone"]);
            temp.setexperience(j["exp"]);
            doctors.push_back(temp);
        }
    }


    void setdata() {
        cout << "\n--- Add New Doctor ---\n";

        cout << "Enter Doctor ID: ";
        cin >> id;

        cout << "Enter Doctor Name: ";
        cin.ignore();
        getline(cin, name);

        cout << "Enter Specialization: ";
        getline(cin, specialization);

        cout << "Enter Phone: ";
        cin >> phone;

        cout << "Enter Years of Experience: ";
        cin >> experience;

        docdata d;
        d.setid(id);
        d.setname(name);
        d.setspecialization(specialization);
        d.setphone(phone);
        d.setexperience(experience);

        doctors.push_back(d);
        cout << "Doctor added successfully \n";
    }

    void updateDoctor(int searchId) {
        bool found = false;
        for (auto& d : doctors) {
            if (d.getid() == searchId) {
                found = true;
                cout << "Doctor Found: " << d.getname() << endl;

                int choice;
                cout << "What to update?\n1- Name\n2- Specialization\n3- Phone\n4- Experience\nChoice: ";
                cin >> choice;

                if (choice == 1) {
                    cout << "Enter new name: ";
                    cin.ignore(); getline(cin, name);
                    d.setname(name);
                }
                else if (choice == 2) {
                    cout << "Enter new specialization: ";
                    cin.ignore(); getline(cin, specialization);
                    d.setspecialization(specialization);
                }
                else if (choice == 3) {
                    cout << "Enter new phone: ";
                    cin >> phone;
                    d.setphone(phone);
                }
                else if (choice == 4) {
                    cout << "Enter new experience years: ";
                    cin >> experience;
                    d.setexperience(experience);
                }
                cout << "Data updated successfully\n";
                break;
            }
            doctors.push_back(d);

        }
        if (!found) cout << "Doctor not found\n";
    }

    void getDoctorDetails() {
        int targetId;
        cout << "Enter Doctor ID to show details: ";
        cin >> targetId;
        for (int i = 0; i < doctors.size(); i++) {
            if (doctors[i].getid() == targetId) {
                cout << "\n--- Doctor Details ---\n";
                cout << "ID: " << doctors[i].getid() << endl;
                cout << "Name: " << doctors[i].getname() << endl;
                cout << "Specialization: " << doctors[i].getspecialization() << endl;
                cout << "Phone: " << doctors[i].getphone() << endl;
                cout << "Experience: " << doctors[i].getexperience() << " years" << endl;
                return;
            }
        }
        cout << "Doctor not found \n";
    }

    void deleteDoctor() {
        int targetId;
        cout << "Enter Doctor ID to delete: ";
        cin >> targetId;
        for (int i = 0; i < doctors.size(); i++) {
            if (doctors[i].getid() == targetId) {
                doctors.erase(doctors.begin() + i);
                cout << "Doctor deleted successfully\n";
                return;
            }
        }
        cout << "Doctor not found!\n";
    }
};

