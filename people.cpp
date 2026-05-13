#include "people.h"

std::vector<Appointment*> Appointment::appointments;

PersonManager::PersonManager() {}

Person* PersonManager::getPerson(int id)
{
	return people[id];
}

Patient* PersonManager::createPatient(std::string _name, std::string _phone) {
	Patient* p = new Patient(_name, _phone, curr_id);
	people[curr_id] = p;
	curr_id++;
	return p;
}

Doctor* PersonManager::createDoctor(std::string _name, std::string _phone, Occupation* oc) {
	Doctor* d = new Doctor(_name, _phone, oc, curr_id);
	people[curr_id] = d;
	curr_id++;
	return d;
}

Patient* PersonManager::createPatient(std::string _name, std::string _phone, int id) {
	Patient* p = new Patient(_name, _phone, id);
	people[id] = p;
	if (id > curr_id) { curr_id = id; };
	return p;
}

Doctor* PersonManager::createDoctor(std::string _name, std::string _phone, Occupation* oc, int id) {
	Doctor* d = new Doctor(_name, _phone, oc, id);
	people[id] = d;
	if (id > curr_id) { curr_id = id; };
	return d;
}

PersonManager& PersonManager::getInstance() {
	static PersonManager instance;
	return instance;
}

Person::Person(std::string _name, std::string _phone, int _id) : name(_name), phone(_phone), id(_id) {}

Person::~Person() {}

void Person::print() const {
	std::cout << "Ім'я: " << name << " Телефон: " << phone << std::endl;
}

Patient::Patient(std::string _name, std::string _phone, int _id) : Person(_name, _phone, _id) {}

void Patient::addAppointment(Appointment* a)
{
	appointments.push_back(a);
}

Doctor::Doctor(std::string _name, std::string _phone, Occupation* _occupation, int _id) : Person(_name, _phone, _id), occupation(_occupation) {}

void Doctor::addAppointment(Appointment* a)
{
	appointments.push_back(a);
}

Occupation::Occupation(std::string _name) : name(_name) {}

Appointment::Appointment(std::string _date, int _patient_id, int _doctor_id) : date(_date), patient_id(_patient_id), doctor_id(_doctor_id) {}

void Appointment::print()
{
	PersonManager& pm = PersonManager::getInstance();
	std::cout << "Дата: " << date << " Лікар " << pm.getPerson(doctor_id)->name << " | ID: " << pm.getPerson(doctor_id)->id << " | " << pm.getPerson(doctor_id)->phone << " Пацієнт " << pm.getPerson(patient_id)->name << " | ID: " << pm.getPerson(patient_id)->id << " | " << pm.getPerson(patient_id)->phone << std::endl;
}

Appointment* Appointment::createAnAppointment(int p_id, int d_id)
{
	PersonManager& pm = PersonManager::getInstance();
	Appointment* app = new Appointment("02.06.2026 12:30", p_id, d_id);
	dynamic_cast<Patient*>(pm.getPerson(p_id))->addAppointment(app);
	dynamic_cast<Doctor*>(pm.getPerson(d_id))->addAppointment(app);
	Appointment::appointments.push_back(app);
	return app;
}