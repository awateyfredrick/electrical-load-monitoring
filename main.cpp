// Week 1 & 2: Appliance class + energy calculation
#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Appliance Class
class Appliance {
public:
    string name;
    double power;
    double hours;

    // Constructor
    Appliance(string n, double p, double h) {
        name = n;
        power = p;
        hours = h;
    }

    // Week 2: Energy calculation method
    double calculateEnergy() {
        return (power * hours) / 1000;  // kWh
    }

    // Display appliance info with energy
    void display() {
        cout << "Name: " << name
             << ", Power: " << power << "W"
             << ", Hours: " << hours << "h"
             << ", Energy: " << calculateEnergy() << " kWh"
             << endl;
    }
};

// Global appliance list
vector<Appliance> appliances;

// Week 1: Register Appliance
void registerAppliance() {
    string name;
    double power, hours;

    cout << "Enter appliance name: ";
    cin >> name;

    cout << "Enter power (Watts): ";
    cin >> power;

    cout << "Enter daily usage hours: ";
    cin >> hours;

    appliances.push_back(Appliance(name, power, hours));
    cout << "Appliance registered successfully.\n";
}

// Week 1: View Appliances
void viewAppliances() {
    cout << "\nAll Appliances:\n";
    for (int i = 0; i < appliances.size(); i++) {
        appliances[i].display();
    }
}

// Week 2: Total Energy
double totalEnergy() {
    double sum = 0;
    for (int i = 0; i < appliances.size(); i++) {
        sum += appliances[i].calculateEnergy();
    }
    return sum;
}

// Week 3: Billing Calculation
double calculateCost(double tariff) {
    return totalEnergy() * tariff;
}

void displayBilling(double tariff) {
    cout << "\nElectricity Billing Summary\n";
    cout << "---------------------------\n";
    for (int i = 0; i < appliances.size(); i++) {
        cout << appliances[i].name
             << ": " << appliances[i].calculateEnergy() << " kWh" << endl;
    }
    cout << "Total Energy: " << totalEnergy() << " kWh" << endl;
    cout << "Tariff per kWh: $" << tariff << endl;
    cout << "Total Cost: $" << calculateCost(tariff) << endl;
}

// Main Program
int main() {
    int choice;
    double tariff = 0;

    do {
        cout << "\nElectrical Load Monitoring System\n";
        cout << "1. Register Appliance\n";
        cout << "2. View All Appliances\n";
        cout << "3. Enter Tariff & View Billing\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                registerAppliance();
                break;
            case 2:
                viewAppliances();
                cout << "Total Energy Consumption: " << totalEnergy() << " kWh" << endl;
                break;
            case 3:
                cout << "Enter electricity tariff per kWh: ";
                cin >> tariff;
                displayBilling(tariff);
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while(choice != 0);

    return 0;
}