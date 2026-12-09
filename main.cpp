#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

class Vehicle {
public:
    string vehicleNumber;
    string ownerName;
    string vehicleType;
    int hours;
    bool occupied;

    Vehicle() {
        occupied = false;
    }
};

class ParkingLot {
private:
    vector<Vehicle> slots;
    int totalSlots;

public:
    ParkingLot(int n) {
        totalSlots = n;
        slots.resize(n);
    }

    int calculateFee(string type, int hours) {
        if (type == "Bike" || type == "bike")
            return hours * 20;
        else if (type == "Car" || type == "car")
            return hours * 50;
        else if (type == "Bus" || type == "bus")
            return hours * 100;
        else
            return hours * 40;
    }

    void parkVehicle() {
        int slot = -1;

        for (int i = 0; i < totalSlots; i++) {
            if (!slots[i].occupied) {
                slot = i;
                break;
            }
        }

        if (slot == -1) {
            cout << "\nParking Lot Full!\n";
            return;
        }

        cout << "\nEnter Vehicle Number: ";
        cin >> slots[slot].vehicleNumber;

        cout << "Enter Owner Name: ";
        cin.ignore();
        getline(cin, slots[slot].ownerName);

        cout << "Enter Vehicle Type (Bike/Car/Bus): ";
        cin >> slots[slot].vehicleType;

        cout << "Enter Parking Hours: ";
        cin >> slots[slot].hours;

        slots[slot].occupied = true;

        cout << "\nVehicle Parked Successfully!";
        cout << "\nAllocated Slot: " << slot + 1 << endl;
    }

    void removeVehicle() {
        string number;
        cout << "\nEnter Vehicle Number: ";
        cin >> number;

        for (int i = 0; i < totalSlots; i++) {
            if (slots[i].occupied && slots[i].vehicleNumber == number) {

                int fee = calculateFee(slots[i].vehicleType, slots[i].hours);

                cout << "\nVehicle Found!";
                cout << "\nOwner : " << slots[i].ownerName;
                cout << "\nType  : " << slots[i].vehicleType;
                cout << "\nHours : " << slots[i].hours;
                cout << "\nParking Fee = Rs. " << fee << endl;

                slots[i].occupied = false;

                cout << "\nVehicle Removed Successfully!\n";
                return;
            }
        }

        cout << "\nVehicle Not Found!\n";
    }

    void searchVehicle() {
        string number;
        cout << "\nEnter Vehicle Number: ";
        cin >> number;

        for (int i = 0; i < totalSlots; i++) {

            if (slots[i].occupied && slots[i].vehicleNumber == number) {

                cout << "\nVehicle Found";
                cout << "\nSlot Number : " << i + 1;
                cout << "\nOwner       : " << slots[i].ownerName;
                cout << "\nType        : " << slots[i].vehicleType;
                cout << "\nHours       : " << slots[i].hours << endl;
                return;
            }
        }

        cout << "\nVehicle Not Found!\n";
    }

    void displayVehicles() {

        bool found = false;

        cout << "\n================ PARKED VEHICLES ================\n";

        cout << left
             << setw(8) << "Slot"
             << setw(15) << "Vehicle No"
             << setw(20) << "Owner"
             << setw(10) << "Type"
             << setw(8) << "Hours"
             << endl;

        for (int i = 0; i < totalSlots; i++) {

            if (slots[i].occupied) {

                found = true;

                cout << left
                     << setw(8) << i + 1
                     << setw(15) << slots[i].vehicleNumber
                     << setw(20) << slots[i].ownerName
                     << setw(10) << slots[i].vehicleType
                     << setw(8) << slots[i].hours
                     << endl;
            }
        }

        if (!found)
            cout << "\nNo Vehicles Parked.\n";
    }

    void availableSlots() {

        int count = 0;

        for (int i = 0; i < totalSlots; i++) {

            if (!slots[i].occupied)
                count++;
        }

        cout << "\nAvailable Slots = " << count << "/" << totalSlots << endl;
    }
};

int main() {

    int n;

    cout << "========== Parking Lot Management System ==========\n";

    cout << "Enter Total Parking Slots: ";
    cin >> n;

    ParkingLot parking(n);

    int choice;

    do {

        cout << "\n";
        cout << "==============================\n";
        cout << "1. Park Vehicle\n";
        cout << "2. Remove Vehicle\n";
        cout << "3. Search Vehicle\n";
        cout << "4. Display Parked Vehicles\n";
        cout << "5. Available Slots\n";
        cout << "6. Exit\n";
        cout << "==============================\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            parking.parkVehicle();
            break;

        case 2:
            parking.removeVehicle();
            break;

        case 3:
            parking.searchVehicle();
            break;

        case 4:
            parking.displayVehicles();
            break;

        case 5:
            parking.availableSlots();
            break;

        case 6:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}