#pragma once

#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <fstream>
#include <string>
#include <sstream>

class Appointment;
class Occupation;
class Patient;
class Person;
class Doctor;

class PersonManager
{
	std::map<int, Person*> people;
	int curr_id = 1;
	PersonManager();
public:

	Person* getPerson(int id);

	Patient* createPatient(std::string _name, std::string _phone);
	Patient* createPatient(std::string _name, std::string _phone, int id);

	Doctor* createDoctor(std::string _name, std::string _phone, Occupation* oc);
	Doctor* createDoctor(std::string _name, std::string _phone, Occupation* oc, int id);

	static PersonManager& getInstance();
};

class Person
{
public:
	std::string name;
	std::string phone;
	int id;
	Person(std::string _name, std::string _phone, int _id);

	virtual ~Person();

	virtual void print() const;
};

class Patient : public Person
{
	std::vector<Appointment*> appointments;
public:
	Patient(std::string _name, std::string _phone, int _id);

	void addAppointment(Appointment* a);
};

class Doctor : public Person
{
	std::vector<Appointment*> appointments;
	Occupation* occupation;
public:
	Doctor(std::string _name, std::string _phone, Occupation* _occupation, int _id);

	void addAppointment(Appointment* a);
};

class Occupation
{
	std::string name;
public:
	Occupation(std::string _name);
};

class Appointment
{
	std::string date;
	int patient_id;
	int doctor_id;
public:
	Appointment(std::string _date, int _patient_id, int _doctor_id);
	static std::vector<Appointment*> appointments;

	void print();

	static Appointment* createAnAppointment(int p_id, int d_id);
};