#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class Employee {
protected:
    string name;         // név
    double baseSalary;   // alapfizetés (havi fix bér 160 órára)
    int hoursWorked;     // ledolgozott órák száma
    string position;     // pozíció

public:
    Employee() : name(""), baseSalary(0.0), hoursWorked(0), position("") {}

    Employee(string name, double baseSalary, int hoursWorked, string position) {
        this->name = name;
        this->baseSalary = baseSalary;
        this->hoursWorked = hoursWorked;
        this->position = position;
    }

    virtual ~Employee() {
        cout << "[Destruktor] Employee felszabaditva: " << name << endl;
    }

    string getName() const { return name; }
    void setName(string name) { this->name = name; }

    double getBaseSalary() const { return baseSalary; }
    void setBaseSalary(double baseSalary) { this->baseSalary = baseSalary; }

    int getHoursWorked() const { return hoursWorked; }
    void setHoursWorked(int hoursWorked) { this->hoursWorked = hoursWorked; }

    string getPosition() const { return position; }
    void setPosition(string position) { this->position = position; }

    virtual double calculateMonthlySalary() const {
        double totalSalary = baseSalary;

        if (hoursWorked > 160) {
            int overtimeHours = hoursWorked - 160;
            double baseHourlyRate = baseSalary / 160.0;
            double overtimeRate = baseHourlyRate * 1.5;

            totalSalary += overtimeHours * overtimeRate;
        }
        return totalSalary;
    }

    friend ostream& operator<<(ostream& os, const Employee& emp) {
        os << emp.name << " " << emp.baseSalary << " " << emp.hoursWorked << " " << emp.position;
        return os;
    }

    friend istream& operator>>(istream& is, Employee& emp) {
        is >> emp.name >> emp.baseSalary >> emp.hoursWorked >> emp.position;
        return is;
    }
};

class Manager : public Employee {
private:
    double bonus; 

public:
    Manager(string name, double baseSalary, int hoursWorked, string position, double bonus)
        : Employee(name, baseSalary, hoursWorked, position), bonus(bonus) {
    }

    ~Manager() override {
        cout << "[Destruktor] Manager felszabaditva." << endl;
    }

    double calculateMonthlySalary() const override {
        return Employee::calculateMonthlySalary() + bonus;
    }
};

class Developer : public Employee {
private:
    string programmingLanguage;

public:
    Developer(string name, double baseSalary, int hoursWorked, string position, string lang)
        : Employee(name, baseSalary, hoursWorked, position), programmingLanguage(lang) {
    }

    ~Developer() override {
        cout << "Developer felszabaditva." << endl;
    }

    double calculateMonthlySalary() const override {
        double salary = Employee::calculateMonthlySalary();
        if (programmingLanguage == "C++") {
            salary += 20000; 
        }
        return salary;
    }
};

int main() {
    cout << "Peldanyositas es metodusok\n" << endl;

    Employee empStatic("Kiss_Gabor", 400000, 170, "Asszisztens");
    cout << "Statikus alkalmazott neve: " << empStatic.getName() << endl;
    cout << "Kiszamitott havi fizetese (tuloraval): " << empStatic.calculateMonthlySalary() << " Ft\n" << endl;

    Employee* empDynamic = new Employee("Nagy_Anna", 500000, 150, "HR_Generalista");
    cout << "Dinamikus alkalmazott pozicioja: " << empDynamic->getPosition() << endl;

    empDynamic->setHoursWorked(165);
    cout << "Modositott orak utani fizetes: " << empDynamic->calculateMonthlySalary() << " Ft\n" << endl;


    Employee* manager = new Manager("Kovacs_Peter", 800000, 160, "Projektvezeto", 150000);
    Employee* developer = new Developer("Horvath_Janos", 600000, 180, "Szoftverfejleszto", "C++");

    cout << "Manager fizetese (alap + bonusz): " << manager->calculateMonthlySalary() << " Ft" << endl;
    cout << "Developer fizetese (alap + tulora + C++ premium): " << developer->calculateMonthlySalary() << " Ft\n" << endl;



    cout << "Adatok kiirasa fajlba" << endl;
    ofstream outFile("alkalmazottak.txt");
    if (outFile.is_open()) {

        outFile << empStatic << endl;
        outFile << *empDynamic << endl;
        outFile << *manager << endl;
        outFile << *developer << endl;
        outFile.close();
        cout << "Az adatok sikeresen elmentve az 'alkalmazottak.txt' fajlba.\n" << endl;
    }
    else {
        cerr << "Hiba a fajl megnyitásakor!" << endl;
    }



    cout << "Beolvaso operator" << endl;
    Employee empInput;
    cout << "Adja meg az uj alkalmazott adatait (Formatum: Nev Alapfizetes Orak Pozicio):" << endl;
    cout << "Pelda: Szabo_Eva 450000 160 Tesztelo" << endl;
    cout << "Input: ";
    cin >> empInput;

    cout << "\nSikeresen beolvasott alkalmazott: " << empInput.getName() << endl;
    cout << "Fizetese: " << empInput.calculateMonthlySalary() << " Ft\n" << endl;


    cout << "Dinamikus objektumok torlese" << endl;
    delete empDynamic;
    delete manager;
    delete developer;

    return 0;
}