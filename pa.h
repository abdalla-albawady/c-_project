#pragma once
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

class pateint_maneger {
private:
    vector<patientregisterdata> patients;
public:
    patientregisterdata p;
    int id, age;
    string phone, name, medicalhistory, blood;
    char gender;


    void savePatients() {
        json jArray = json::array();
        for (auto& p : patients) {
            json j;
            j["id"] = p.getId();
            j["name"] = p.getName();
            j["age"] = p.getAge();
            j["phone"] = p.getPhone();
            j["history"] = p.getMedicalHistory();
            j["blood"] = p.getblood();
            j["gender"] = string(1, p.getGender());
            jArray.push_back(j);
        }
        ofstream f("patients.json");
        f << jArray.dump(4);
    }

    void loadPatients() {
        ifstream f("patients.json");
        if (!f.is_open()) return;
        json jArray; f >> jArray;
        patients.clear();
        for (auto& j : jArray) {
            patientregisterdata temp;
            temp.setid(j["id"]);
            temp.setname(j["name"]);
            temp.setAge(j["age"]);
            temp.setphone(j["phone"]);
            temp.setmedicalhistory(j["history"]);
            temp.setblood(j["blood"]);
            temp.setgender(j["gender"].get<string>()[0]);
            patients.push_back(temp);
        }
    }


    pateint_maneger() {
        id = 0;
        age = 0;
        name = "NA";
        medicalhistory = "NA";
        phone = "NA";
        blood = "NA";
        gender = 'N';
        loadPatients();
    }
    void setdata() {


        cout << "Enter patient ID: " << endl;
        cin >> id;
        cout << "Enter patient AGE: " << endl;
        cin >> age;
        cout << "Enter patient NAME: " << endl;
        cin >> name;
        cout << "Enter Patient PHONE: " << endl;
        cin >> phone;
        cout << "Enter Patient MEDICAL HISTORY: " << endl;
        cin >> medicalhistory;
        cout << "Enter Patient BLOOD TYPE ONLY ONE CHAR: " << endl;
        cin >> blood;
        cout << "Enter Patient GENDER M/F : " << endl;
        cin >> gender;


        p.setid(id);
        p.setAge(age);
        p.setname(name);
        p.setphone(phone);
        p.setmedicalhistory(medicalhistory);
        p.setblood(blood);
        p.setgender(gender);


        patients.push_back(p);
        cout << "patient added 👌";
        savePatients();


    }

    void updatePatient(int searchId) {
        bool found = false;


        for (auto& p : patients) {
            if (p.getId() == searchId) {
                found = true;
                cout << "Patient Found: " << p.getName() << endl;

                int choice;
                cout << "What do you want to update?\n";
                cout << "1- ID" << endl;
                cout << "2- AGE" << endl;
                cout << "3- NAME" << endl;
                cout << "4- PHONE" << endl;
                cout << "5- MEDICAL HISTORY" << endl;
                cout << "6- BLOOD TYPE" << endl;
                cout << "7- GENDER" << endl;
                cin >> choice;

                if (choice == 1) {
                    int newid;
                    cout << "Enter new id: ";
                    cin >> newid;
                    p.setid(newid);
                }
                else if (choice == 2) {
                    int newage;
                    cout << "Enter new age: ";
                    cin >> newage;
                    p.setAge(newage);
                }
                else if (choice == 3) {
                    string newname;
                    cout << "Enter new name: ";
                    cin.ignore(); getline(cin, newname);
                    p.setphone(newname);
                }
                else if (choice == 4) {
                    string newphone;
                    cout << "Enter new phone: ";
                    cin.ignore(); getline(cin, newphone);
                    p.setphone(newphone);
                }
                else if (choice == 5) {
                    string newmedicalhistory;
                    cout << "Enter new MEDICAL HISTORY: ";
                    cin.ignore(); getline(cin, newmedicalhistory);
                    p.setmedicalhistory(newmedicalhistory);
                }
                else if (choice == 6) {
                    string newblood;
                    cout << "Enter new MEDICAL HISTORY: ";
                    cin.ignore(); getline(cin, newblood);
                    p.setblood(newblood);
                }
                else if (choice == 7) {
                    char newgender;
                    cout << "Enter new MEDICAL HISTORY: ";
                    cin >> newgender;
                    p.setgender(newgender);
                }
                cout << "Data updated successfully in memory!" << endl;

                break;
            }
        }

        if (!found) {
            cout << "Error: Patient with ID " << searchId << " not found!" << endl;
        }
    }


    void GetPatientDetails() {
        int targetId;
        cout << "Enter Patient ID to Show Details: ";
        cin >> targetId;
        for (int i = 0; i < patients.size(); i++) {
            if (patients[i].getId() == targetId) {
                cout << "Patient Details";
                cout << "ID" << p.getId();
                cout << "NAME" << p.getName();
                cout << "PHONE" << p.getPhone();
                cout << "AGE" << p.getAge();
                cout << "GENDER" << p.getGender();
                cout << "MEDICAL HISTORY" << p.getMedicalHistory();
                cout << "BLOOD" << p.getblood();

            }
            cout << "Patient not found!" << endl;
        }

    }
    void deletePatient() {
        int targetId;
        cout << "Enter Patient ID to delete: ";
        cin >> targetId;
        for (int i = 0; i < patients.size(); i++) {
            if (patients[i].getId() == targetId) {

                patients.erase(patients.begin() + i);

                cout << "Patient deleted successfully!" << endl;
                return;
            }
        }
        cout << "Patient not found!" << endl;
    }
};