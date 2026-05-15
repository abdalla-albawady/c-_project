#pragma once
#include <iostream>
#include<string>
#include <vector>
#include <cmath>
#include <ctime>
#include <string>
#include "json.hpp"
using namespace std;

class patientregisterdata {
private:
	int p_id;
	string p_phone;
	string p_name;
	string p_medical_history;
	int p_age;
	char p_gender;
	string p_blood;

public:
	void setid(int id) {
		if (id > 0) p_id = id;
		else cout << "Error: ID must be positive!" << endl;
	}

	void setname(string name) {
		if (!name.empty()) p_name = name;
		else cout << "Error: Name cannot be empty!" << endl;
	}

	void setphone(string p) {
		if (p.length() == 11 && p[0] == '0') {
			p_phone = p;
		}
		else {
			cout << "Error: Phone must be 11 digits and start with 0!" << endl;
		}
	}

	void setAge(int age) {
		if (age >= 0 && age <= 125) {
			p_age = age;
		}
		else {
			cout << "Error: invalid age try between 0 - 125" << endl;
		}
	}

	void setgender(char g) {
		if (g == 'M' || g == 'm' || g == 'F' || g == 'f') {
			p_gender = toupper(g);
		}
		else {
			cout << "Error: NA GENDER !!" << endl;
		}
	}

	void setblood(string b) {
	
		if (!b.empty()) p_blood = b;
	}

	void setmedicalhistory(string history) {
		p_medical_history = history;
	}

	int getId() {
		return p_id;
	}
	string getName() {
		return p_name; 
	}
	string getPhone() { 
		return p_phone; 
	}
	int getAge() { 
		return p_age; 
	}
	char getGender() {
		return p_gender;
	}
	string getMedicalHistory() {
		return p_medical_history; 
	}
	string getblood() {
		return p_blood;
	}
};
class docdata {
private:
	int d_id;
	string d_name;
	string d_phone;
	string d_specialization;
	int d_experience;
	char d_gender;
public: 
	void setid(int id) {
		if (id > 0) d_id = id;
		else cout << "Error: Invalid ID!" << endl;
	}

	void setname(string n) {
		if (!n.empty()) d_name = n;
	}

	void setspecialization(string s) {
		d_specialization = s;
	}

	void setexperience(int e) {
		if (e >= 0) d_experience = e;
		else cout << "Error: Experience can't be negative!" << endl;
	}

	void setphone(string p) {

		if (p.length() == 12 && p[0] == '0') {
			d_phone = p;
		}
		else {
			cout << "Error: Phone must be 12 digits and start with 0!" << endl;
		}
	}

	void setgender(char g) {
		if (g == 'M' || g == 'm' || g == 'F' || g == 'f') {
			d_gender = toupper(g); 
		}
		else {
			cout << "Error: NA Available gender" << endl;
		}
	}

	

	int getid() { return d_id; }
	string getname() { return d_name; }
	string getphone() { return d_phone; }
	string getspecialization() { return d_specialization; }
	int getexperience() { return d_experience; }
	char getgender() { return d_gender; }
};
class appointment {
private:
	int a_id;
	string a_date;
	int patient_id;
	int doctor_id;
public:
	string getSimpleDate() {
		time_t now = time(0);
		char buf[26]; // بنحجز مكان للتاريخ (دائماً حجمه 26 حرف)
		ctime_s(buf, sizeof(buf), &now); // بنخزن التاريخ في buf

		string dateStr = buf;
		if (!dateStr.empty()) dateStr.pop_back(); // عشان تشيل السطر الجديد \n
		return dateStr;
	}


	appointment() {
		a_id = 0;
		patient_id = 0;
		doctor_id = 0;
		a_date = getSimpleDate();
	}
	void set_aid(int id) {
		a_id = id;
	}

	void set_pid(int pid) {
		patient_id = pid;
	}

	void set_did(int did) {
		doctor_id = did;
	}

	void set_date(string d) {
		a_date = d;
	}


	int get_aid() {
		return a_id;
	}
	int get_pid() {
		return patient_id;
	}
	int get_did() {
		return doctor_id;
	}
	string get_date() { return a_date; }
};


class mdeicalregister {
private:
	string medicalhsitory;
	int pa_id;
public:

	void setMed(string m) {
		medicalhsitory = m; 
	}
	void setPaid(int i) {
		pa_id = i;
	} 

	string getMed() {
		return medicalhsitory; 
	}

	int getPaid() {
		return pa_id;
	}
};

class admin_data {
private:

	string admin_pa_user;
	string admin_pa_password;


	string admin_doc_user;
	string admin_doc_password;


	string admin_user;
	string admin_password;

public:

	void setPaUser(string u) { 
		admin_pa_user = u;
	}

	void setPaPassword(string p) {
		if (p.length() >= 9) {
			admin_pa_password = p;
		}
		else {
			cout << "Error: Patient Admin Password must be  9 characters!" << endl;
		}
	}

	void setDocUser(string u) { 
		admin_doc_user = u;
	}


	void setDocPassword(string p) {
		if (p.length() >= 9) {
			admin_doc_password = p;
		}
		else {
			cout << "Error: Doctor Admin Password must be  9 characters!" << endl;
		}
	}


	void setAdminUser(string u) {
		admin_user = u;
	}

	void setAdminPassword(string p) {
		if (p.length() >= 9) {
			admin_password = p;
		}
		else {
			cout << "Error: Main Admin Password must be  9 characters!" << endl;
		}
	}



	string getPaUser() { return admin_pa_user; }
	string getPaPass() { return admin_pa_password; }
	string getDocUser() { return admin_doc_user; }
	string getDocPass() { return admin_doc_password; }
	string getAdminUser() { return admin_user; }
	string getAdminPass() { return admin_password; }


};





class service_bill {
private:
	int bill_id;
	int patient_id;
	double amount;
	string description;
	string bill_date = getSimpleDate();
	bool is_paid;

public:
	string getSimpleDate() {
		time_t now = time(0);
		char buf[26]; // بنحجز مكان للتاريخ (دائماً حجمه 26 حرف)
		ctime_s(buf, sizeof(buf), &now); // بنخزن التاريخ في buf

		string dateStr = buf;
		if (!dateStr.empty()) dateStr.pop_back(); // عشان تشيل السطر الجديد \n
		return dateStr;
	}
	service_bill() {
		bill_id = 0;
		patient_id = 0;
		amount = 0.0;
		description = "General service";
		bill_date = getSimpleDate();
		is_paid = false;
	}
	void set_bill_id(int id) {
		if (id > 0) {
			bill_id = id;
		}
		else {
			cout << "Error: Bill ID must be a positive number!" << endl;
		}
	}

	void set_pid(int pid) {

		if (pid > 0) {
			patient_id = pid;
		}
		else {
			cout << "Error: Invalid Patient ID!" << endl;
		}
	}

	void set_amount(double amt) {

		if (amt >= 0) {
			amount = amt;
		}
		else {
			cout << "Error: Amount cannot be negative!" << endl;
		}
	}

	void set_desc(string desc) {

		if (!desc.empty()) {
			description = desc;
		}
		else {
			description = "No description provided";
		}
	}

	void set_paid(bool status) {
		is_paid = status;
	}

	int get_bill_id() {
		return bill_id;
	}
	int get_pid() {
		return patient_id;
	}
	double get_amount() {
		return amount;
	}
	string get_desc() {
		return description;
	}
	string get_date() {
		return bill_date;
	}
	string get_status() {
		return is_paid ? "Paid" : "Unpaid";
	}
};