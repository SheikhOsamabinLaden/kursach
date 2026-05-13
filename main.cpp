#include "people.h"
#include "Windows.h"

void loadFromFile()
{
    std::ifstream file("people.txt");
    PersonManager& pm = PersonManager::getInstance();

    if (!file.is_open()) {
        std::cerr << "Файла не існує" << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        std::string role = tokens[0];
        int id = std::stoi(tokens[1]);
        if (role == "D")
        {
            Occupation cardiologist = Occupation("кардіолог");
            pm.createDoctor(tokens[2], tokens[3], &cardiologist, id);
        }
        else if (role == "P")
        {
            pm.createPatient(tokens[2], tokens[3], id);
        }
        //std::cout << line << std::endl;
    }

    file.close();
}

int main()
{
    SetConsoleOutputCP(1251);
    loadFromFile();
    //Occupation cardiologist = Occupation("кардіолог");
    //PersonManager& pm = PersonManager::getInstance();
    //Doctor* d1 = pm.createDoctor("Іван Степанович", "+380674589512", &cardiologist);
    //Patient* p1 = pm.createPatient("Оксана Вікторівна", "+380500451975");

    //Appointment ap = Appointment("02.06.2026 12:30", &p1, &d1);
    //ap.print();
    //Appointment* app = Appointment::createAnAppointment(p1->id, d1->id);
    //app->print();
    //std::cout << Appointment::appointments.size() << std::endl;

    Appointment* app = Appointment::createAnAppointment(2, 1);
    app->print();
}