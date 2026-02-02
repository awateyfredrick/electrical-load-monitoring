
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

class Appliance {
public:
    string name;
    double power; // in Watts
    double hours; // daily usage

    Appliance() {}
    Appliance(string n, double p, double h) : name(n), power(p), hours(h) {}

    double energy() {
        return (power * hours) / 1000.0; // kWh
    }

    void display() {
        cout << "Name: " << name << ", Power: " << power << "W, Hours: " << hours << "h, Energy: " 
             << fixed << setprecision(2) << energy() << " kWh\n";
    }
};

// Save appliances to file
void saveToFile(vector<Appliance>& appliances) {
    ofstream fout("appliances.txt");
    for (auto& a : appliances) {
        fout << a.name << "," << a.power << "," << a.hours << endl;
    }
    fout.close();
}

// Load appliances from file
void loadFromFile(vector<Appliance>& appliances) {
    ifstream fin("appliances.txt");
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        size_t pos1 = line.find(',');
        size_t pos2 = line.rfind(',');
        if (pos1 != string::npos && pos2 != string::npos && pos1 != pos2) {
            string n = line.substr(0, pos1);
            double p = stod(line.substr(pos1 + 1, pos2 - pos1 -1));
            double h = stod(line.substr(pos2 + 1));
            appliances.push_back(Appliance(n, p, h));
        }
    }
    fin.close();
}

// Show billing
void showBilling(vector<Appliance>& appliances) {
    if (appliances.empty()) {
        cout << "No appliances registered.\n";
        return;
    }

    double tariff;
    do {
        cout << "Enter electricity tariff per kWh: ";
        cin >> tariff;
        if (tariff <= 0) cout << "Tariff must be positive. Try again.\n";
    } while (tariff <= 0);
    cin.ignore();

    double total = 0;
    ofstream fout("billing_summary.txt");
    fout << "Billing Summary:\n";
    cout << "Billing Summary:\n";

    for (auto& a : appliances) {
        double cost = a.energy() * tariff;
        cout << a.name << ": " << fixed << setprecision(2) << a.energy() << " kWh * " << tariff << " = " << cost << endl;
        fout << a.name << ": " << fixed << setprecision(2) << a.energy() << " kWh * " << tariff << " = " << cost << endl;
        total += cost;
    }

    cout << "Total electricity cost: " << total << endl;
    fout << "Total electricity cost: " << total << endl;
    fout.close();
}

int main() {
    vector<Appliance> appliances;
    loadFromFile(appliances);

    int choice;
    do {
        cout << "\nElectrical Load Monitoring System\n";
        cout << "1. Register Appliance\n";
        cout << "2. View All Appliances\n";
        cout << "3. Search Appliance by Name\n";
        cout << "4. Show Billing\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string n;
            double p, h;

            // Appliance name validation
            do {
                cout << "Enter appliance name: ";
                getline(cin, n);
                if (n.empty()) cout << "Name cannot be empty. Try again.\n";
            } while (n.empty());

            // Power validation
            do {
                cout << "Enter power (Watts): ";
                cin >> p;
                if (p <= 0) cout << "Power must be greater than 0. Try again.\n";
            } while (p <= 0);

            // Hours validation
            do {
                cout << "Enter daily usage hours: ";
                cin >> h;
                if (h < 0 || h > 24) cout << "Hours must be between 0 and 24. Try again.\n";
            } while (h < 0 || h > 24);

            cin.ignore();
            appliances.push_back(Appliance(n, p, h));
            cout << "Appliance registered successfully.\n";

        } else if (choice == 2) {
            if (appliances.empty()) cout << "No appliances registered.\n";
            else {
                cout << "All Appliances:\n";
                for (auto& a : appliances) a.display();
            }
        } else if (choice == 3) {
            string searchName;
            cout << "Enter appliance name to search: ";
            getline(cin, searchName);
            bool found = false;
            for (auto& a : appliances) {
                if (a.name == searchName) {
                    a.display();
                    found = true;
                }
            }
            if (!found) cout << "Appliance not found.\n";
        } else if (choice == 4) {
            showBilling(appliances);
        } else if (choice == 0) {
            saveToFile(appliances);
            cout << "Exiting program. Data saved.\n";
        } else {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
