#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

// -------------------- Base Class --------------------
class Person {
protected:
    int id;
    string name;

public:
    virtual ~Person() {}

    virtual void input() {
        cout << "Enter ID: ";
        while (!(cin >> id)) {
            cout << "Invalid input. Enter numeric ID: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cin.ignore(); // clear leftover newline
        cout << "Enter Name: ";
        getline(cin, name);
    }

    virtual void display() const {
        cout << left << setw(10) << id << setw(20) << name;
    }

    int getID() const { return id; }

    virtual string toFileString() const = 0; // pure virtual
    virtual string getType() const = 0;
};

// -------------------- Student Class --------------------
class Student : public Person {
private:
    string course;
    int year;

public:
    void input() override {
        Person::input();
        cout << "Enter Course: ";
        getline(cin, course);
        cout << "Enter Year: ";
        while (!(cin >> year)) {
            cout << "Invalid input. Enter numeric year: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cin.ignore();
    }

    void display() const override {
        Person::display();
        cout << setw(15) << course << setw(6) << year << endl;
    }

    string toFileString() const override {
        return "S|" + to_string(id) + "|" + name + "|" + course + "|" + to_string(year);
    }

    string getType() const override { return "Student"; }
};

// -------------------- Faculty Class --------------------
class Faculty : public Person {
private:
    string department;
    double salary;

public:
    void input() override {
        Person::input();
        cout << "Enter Department: ";
        getline(cin, department);
        cout << "Enter Salary: ";
        while (!(cin >> salary)) {
            cout << "Invalid input. Enter numeric salary: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cin.ignore();
    }

    void display() const override {
        Person::display();
        cout << setw(20) << department << setw(10) << fixed << setprecision(2) << salary << endl;
    }

    string toFileString() const override {
        return "F|" + to_string(id) + "|" + name + "|" + department + "|" + to_string((int)salary);
    }

    string getType() const override { return "Faculty"; }
};

// -------------------- University Class --------------------
class University {
private:
    string filename;

public:
    University(string filename) : filename(filename) {}

    void addRecord(Person* p) {
        ofstream file(filename, ios::app);
        if (!file) {
            cout << "Error opening file!\n";
            return;
        }
        file << p->toFileString() << endl;
        file.close();
        cout << p->getType() << " record added successfully!\n";
    }

    void displayAll() {
        ifstream file(filename);
        if (!file) {
            cout << "No records found!\n";
            return;
        }

        cout << "\n--- University Records ---\n";
        cout << left << setw(10) << "ID" << setw(20) << "Name"
             << setw(20) << "Course/Dept" << setw(10) << "Year/Salary" << endl;
        cout << string(60, '-') << endl;

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            char type = line[0];
            size_t p1 = line.find('|', 2);
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);

            if (type == 'S') {
                int id = stoi(line.substr(2, p1 - 2));
                string name = line.substr(p1 + 1, p2 - p1 - 1);
                string course = line.substr(p2 + 1, p3 - p2 - 1);
                int year = stoi(line.substr(p3 + 1));
                cout << left << setw(10) << id << setw(20) << name
                     << setw(15) << course << setw(6) << year << endl;
            } else if (type == 'F') {
                int id = stoi(line.substr(2, p1 - 2));
                string name = line.substr(p1 + 1, p2 - p1 - 1);
                string dept = line.substr(p2 + 1, p3 - p2 - 1);
                double salary = stod(line.substr(p3 + 1));
                cout << left << setw(10) << id << setw(20) << name
                     << setw(20) << dept << setw(10) << salary << endl;
            }
        }
        file.close();
    }

    void searchByID(int id) {
        ifstream file(filename);
        if (!file) {
            cout << "No records found!\n";
            return;
        }

        bool found = false;
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            size_t p1 = line.find('|', 2);
            int recordID = stoi(line.substr(2, p1 - 2));
            if (recordID == id) {
                found = true;
                cout << "\nRecord Found:\n" << line << endl;
                break;
            }
        }

        if (!found)
            cout << "Record not found!\n";
        file.close();
    }

    void deleteByID(int id) {
        ifstream file(filename);
        ofstream temp("temp.txt");
        if (!file || !temp) {
            cout << "Error opening file!\n";
            return;
        }

        string line;
        bool deleted = false;
        while (getline(file, line)) {
            if (line.empty()) continue;
            size_t p1 = line.find('|', 2);
            int recordID = stoi(line.substr(2, p1 - 2));
            if (recordID != id)
                temp << line << endl;
            else
                deleted = true;
        }

        file.close();
        temp.close();
        remove(filename.c_str());
        rename("temp.txt", filename.c_str());

        if (deleted)
            cout << "Record deleted successfully!\n";
        else
            cout << "Record not found!\n";
    }
};

// -------------------- Menu Function --------------------
void menu() {
    cout << "\n========== University Management System ==========\n";
    cout << "1. Add Student\n";
    cout << "2. Add Faculty\n";
    cout << "3. Display All Records\n";
    cout << "4. Search Record by ID\n";
    cout << "5. Delete Record by ID\n";
    cout << "6. Exit\n";
    cout << "Enter your choice: ";
}

// -------------------- Main Function --------------------
int main() {
    University uni("university_records.txt");
    int choice;

    do {
        menu();
        while (!(cin >> choice)) {
            cout << "Invalid input. Enter a number between 1–6: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        cin.ignore(); // clear newline before next getline
        Person* p = nullptr;

        switch (choice) {
        case 1:
            p = new Student();
            p->input();
            uni.addRecord(p);
            delete p;
            break;
        case 2:
            p = new Faculty();
            p->input();
            uni.addRecord(p);
            delete p;
            break;
        case 3:
            uni.displayAll();
            break;
        case 4: {
            int id;
            cout << "Enter ID to search: ";
            cin >> id;
            uni.searchByID(id);
            break;
        }
        case 5: {
            int id;
            cout << "Enter ID to delete: ";
            cin >> id;
            uni.deleteByID(id);
            break;
        }
        case 6:
            cout << "Exiting program... Goodbye!\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 6);

    return 0;
}
