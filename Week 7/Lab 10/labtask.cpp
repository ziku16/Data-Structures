
#include <iostream>
#include <queue>
#include <string>
using namespace std;

struct Patient
{
    int id;
    string name;
    int age;
    string condition;
    int priority;
};

// Comparator for priority queue
struct Compare
{
    bool operator()(Patient a, Patient b)
    {
        return a.priority > b.priority;
    }
};

int main()
{
    priority_queue<Patient, vector<Patient>, Compare> hospital;

    int choice;
    int id = 1;

    do
    {
        cout << "\n===== HOSPITAL REGISTRATION SYSTEM =====\n";
        cout << "1. Register Patient\n";
        cout << "2. Treat Next Patient\n";
        cout << "3. Display Waiting Patients\n";
        cout << "4. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            Patient p;

            p.id = id++;

            cout << "\nEnter Patient Name: ";
            cin >> ws;
            getline(cin, p.name);

            cout << "Enter Patient Age: ";
            cin >> p.age;

            cout << "\nSelect Patient Condition:\n";
            cout << "1. Critical\n";
            cout << "2. Serious\n";
            cout << "3. Moderate\n";
            cout << "4. Normal\n";

            cout << "Enter condition: ";
            int c;
            cin >> c;

            switch (c)
            {
                case 1:
                    p.condition = "Critical";
                    p.priority = 1;
                    break;

                case 2:
                    p.condition = "Serious";
                    p.priority = 2;
                    break;

                case 3:
                    p.condition = "Moderate";
                    p.priority = 3;
                    break;

                case 4:
                    p.condition = "Normal";
                    p.priority = 4;
                    break;

                default:
                    cout << "Invalid condition!\n";
                    id--;
                    continue;
            }

            hospital.push(p);

            cout << "\nPatient Registered Successfully!\n";
        }

        else if (choice == 2)
        {
            if (hospital.empty())
            {
                cout << "\nNo patients waiting!\n";
            }
            else
            {
                Patient p = hospital.top();
                hospital.pop();

                cout << "\n===== TREATING PATIENT =====\n";
                cout << "Patient ID: " << p.id << endl;
                cout << "Name: " << p.name << endl;
                cout << "Age: " << p.age << endl;
                cout << "Condition: " << p.condition << endl;
                cout << "Priority: " << p.priority << endl;

                cout << "\nPatient sent for treatment.\n";
            }
        }

        else if (choice == 3)
        {
            if (hospital.empty())
            {
                cout << "\nNo patients in waiting queue!\n";
            }
            else
            {
                priority_queue<Patient, vector<Patient>, Compare> temp = hospital;

                cout << "\n===== WAITING PATIENTS =====\n";

                while (!temp.empty())
                {
                    Patient p = temp.top();

                    cout << "\nPatient ID: " << p.id << endl;
                    cout << "Name: " << p.name << endl;
                    cout << "Age: " << p.age << endl;
                    cout << "Condition: " << p.condition << endl;
                    cout << "Priority: " << p.priority << endl;

                    temp.pop();
                }
            }
        }

        else if (choice == 4)
        {
            cout << "\nExiting Hospital System...\n";
        }

        else
        {
            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 4);

    return 0;
}
