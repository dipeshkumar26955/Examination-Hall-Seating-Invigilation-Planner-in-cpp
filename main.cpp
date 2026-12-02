#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;
class Student {
public:
    int roll;
    string name, subject;
    static int totalSeated;         
    void set(int r, string n, string s) {
        roll = r; 
        name = n; 
        subject = s;
    }
};
int Student::totalSeated = 0;

class Hall {
public:
    int number, count;
    int roll[4][5];                  
    string name[4][5], sub[4][5];   

    void set(int n) {
        number = n; count = 0;
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 5; c++)
                roll[r][c] = 0;
    }
    bool isSame(int r, int c, string s) {
        if (r < 0 || r >= 4 || c < 0 || c >= 5) 
            return false;
        return roll[r][c] != 0 && sub[r][c] == s;
    }
    bool seatStudent(Student &s) {
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 5; c++) {
                if (roll[r][c] == 0 && !isSame(r - 1, c, s.subject) && !isSame(r + 1, c, s.subject) && !isSame(r, c - 1, s.subject) && !isSame(r, c + 1, s.subject)) {
                    roll[r][c] = s.roll;
                    name[r][c] = s.name;
                    sub[r][c] = s.subject;
                    count++;
                    Student::totalSeated++;
                    return true;
                }
            }
        }
        return false;
    }
    int invigilators() { 
        return (count + 19) / 20; 
    } 
    void show() {
        cout << "\n=== Hall " << number << " ===\n";
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 5; c++) {
                if (roll[r][c] == 0) 
                    cout << "--\t";
                else 
                    cout << roll[r][c] << sub[r][c][0] << "\t";  
            }
            cout << endl;
        }
        cout << "Student details:\n";
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 5; c++)
                if (roll[r][c] != 0)
                    cout << "  Roll " << roll[r][c] << ", " << name[r][c] << ", " << sub[r][c] << ", Row " << r + 1 << " Seat " << c + 1 << endl;
        cout << "Students: " << count << " | Invigilators: " << invigilators() << endl;
    }
};
int main() {
    const int SEATS_PER_HALL = 20;           
    string subjects[3] = {"Maths", "Physics", "Chemistry"};

    try {
        int NH, NS;

        cout << "Enter number of halls: ";
        if (!(cin >> NH) || NH <= 0)
            throw string("Invalid number of halls!");

        cout << "Enter number of students: ";
        if (!(cin >> NS) || NS <= 0)
            throw string("Invalid number of students!");

        int capacity = NH * SEATS_PER_HALL;
        if (capacity < NS)
            throw string("Not enough seats for all students!");

        vector<Hall> halls(NH);
        vector<Student> students(NS);

      
        for (int i = 0; i < NS; i++) {
            int id, choice;
            string name;

            cout << "\n--- Student " << i + 1 << " ---\n";

            cout << "Enter roll number: ";
            if (!(cin >> id) || id <= 0)
                throw string("Invalid roll number!");

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter name: ";
            getline(cin, name);
            if (name.empty())
                throw string("Name cannot be empty!");

            cout << "Select subject:\n"
                 << "  1. Maths\n  2. Physics\n  3. Chemistry\n"
                 << "Choice: ";
            if (!(cin >> choice) || choice < 1 || choice > 3)
                throw string("Invalid subject choice!");

            students[i].set(id, name, subjects[choice - 1]);
        }

   
        for (int i = 0; i < NH; i++)
            halls[i].set(i + 1);

     
        for (int i = 0; i < NS; i++)
            for (int h = 0; h < NH; h++)
                if (halls[h].seatStudent(students[i]))
                    break;

        int totalInvigilators = 0;
        for (int h = 0; h < NH; h++) {
            halls[h].show();
            totalInvigilators += halls[h].invigilators();
        }

        cout << "\nTotal students seated: " << Student::totalSeated << endl;
        cout << "Total invigilators: " << totalInvigilators << endl;
    }
    catch (string msg) {
        cout << "Error: " << msg << endl;
    }
    return 0;
}