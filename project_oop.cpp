#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// **Base Class**
class Person {
private:
string name;
int age;
public:
static int personCount;

Person(string n = "Unknown", int a = 18) {
setName(n);
setAge(a);
personCount++;
}
void setName(string n) {
if (n == "") {
cout << "Invalid name! Set to Unknown.\n";
name = "Unknown";
}else{
name = n;
}
}
void setAge(int a) {
if (a <= 0 || a > 120) {
cout << "Invalid age! Set to 18.\n";
age = 18;
}else{
age = a;
}
}
string getName() const { return name; }
int getAge() const { return age; }
void printPerson() const {
cout << "Name: " << name << " | Age: " << age;
}
virtual void displayInfo() const {
printPerson();
cout << "\n";
}
virtual ~Person() {
personCount--;
}
friend void showClinicSummary(const Person& p);
};

int Person::personCount = 0;

void showClinicSummary(const Person& p) {
cout << "[Friend Summary] Name: " << p.name << " | Age: " << p.age << "\n";
}

// **Derived Class 1: Patient**
class Patient : public Person {
private:
double fee;
int visits;
public:
Patient(string n, int a, double f, int v) : Person(n, a) {
setFee(f);
setVisits(v);
}
void setFee(double f) {
if (f < 0) {
cout << "Invalid fee! Set to 0.\n";
fee = 0;
} else {
fee = f;
}
}
void setVisits(int v) {
if (v <= 0) {
cout << "Invalid visits! Set to 1.\n";
visits = 1;
} else {
visits = v;
}
}
double getTotalCost() const {
return fee * visits;
}
void printPatient() const {
printPerson();
cout << " | Total Cost: " << getTotalCost() << "\n";
}
void displayInfo() const override {
printPatient();
}
~Patient() {}
};

// **Derived Class 2: Doctor**
class Doctor : public Person {
private:
string specialty;
double salary;
public:
Doctor(string n, int a, string spec, double s) : Person(n, a) {
setSpecialty(spec);
setSalary(s);
}
void setSpecialty(string spec) {
if (spec == "") {
specialty = "General";
} else {
specialty = spec;
}
}
void setSalary(double s) {
if (s < 0) {
cout << "Invalid salary! Set to 0.\n";
salary = 0;
} else {
salary = s;
}
}
double getSalary() const {
return salary;
}
void printDoctor() const {
printPerson();
cout << " | Specialty: " << specialty << " | Salary: " << salary << "\n";
}
void displayInfo() const override {
printDoctor();
}
~Doctor() {}
};

int main() {
// **Valid cases**
Patient p1("Ali", 25, 200, 2);
p1.printPatient();
Doctor d1("Dr. Mona", 38, "Dentistry", 5000);
d1.printDoctor();

// Invalid cases (validation test)
cout << "\n--- Testing Invalid Inputs ---\n";
Patient p2("", -5, -100, 0);
p2.printPatient();
Doctor d2("Dr. Omar", 150, "Skin", -3000);
d2.printDoctor();

// Polymorphism, Friend & Static test
cout << "\n--- Polymorphism & Friend & Static Test ---\n";
Person* ptr = &p1;
ptr->displayInfo();
ptr = &d1;
ptr->displayInfo();
showClinicSummary(p1);
cout << "Total active Person objects: " << Person::personCount << "\n";

// Exception Handling test
cout << "\n--- Exception Handling Test ---\n";
try {
int choice = -1;
if (choice < 0) {
throw invalid_argument("Invalid menu/option choice!");
}
} catch (const invalid_argument& e) {
cout << "Caught Exception: " << e.what() << "\n";
}
return 0;
}
