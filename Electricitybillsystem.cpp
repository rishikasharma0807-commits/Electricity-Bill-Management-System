/*
    ELECTRICITY BILL MANAGEMENT SYSTEM
    -----------------------------------
    Concepts used: Class & Object, Arrays, Functions, File Handling
    Features: Units Input, Automatic Bill Calculation, Customer Details Save
*/

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX_CUSTOMERS = 50;
const string FILENAME = "customers.txt";

// ---------------- Customer Class ----------------
class Customer {
private:
    int customerId;
    string name;
    int units;
    float billAmount;

public:
    // Default constructor (needed for array of objects)
    Customer() {
        customerId = 0;
        name = "";
        units = 0;
        billAmount = 0.0;
    }

    // Constructor used when adding a new customer
    Customer(int id, string n, int u) {
        customerId = id;
        name = n;
        units = u;
        billAmount = 0.0;
        calculateBill();   // bill is computed automatically on creation
    }

    // Automatic bill calculation using slab-wise rates
    // Slab 1: 0-100 units    -> Rs 3.50/unit
    // Slab 2: 101-200 units  -> Rs 4.50/unit
    // Slab 3: 201-400 units  -> Rs 6.00/unit
    // Slab 4: above 400      -> Rs 7.00/unit
    // Plus a fixed meter charge of Rs 50
    void calculateBill() {
        float fixedCharge = 50.0;
        float amount = 0.0;
        int remainingUnits = units;

        if (remainingUnits > 0) {
            int slab1 = min(remainingUnits, 100);
            amount += slab1 * 3.50;
            remainingUnits -= slab1;
        }
        if (remainingUnits > 0) {
            int slab2 = min(remainingUnits, 100); // next 100 (101-200)
            amount += slab2 * 4.50;
            remainingUnits -= slab2;
        }
        if (remainingUnits > 0) {
            int slab3 = min(remainingUnits, 200); // next 200 (201-400)
            amount += slab3 * 6.00;
            remainingUnits -= slab3;
        }
        if (remainingUnits > 0) {
            amount += remainingUnits * 7.00;       // above 400
        }

        billAmount = amount + fixedCharge;
    }

    // Getters
    int getId()         { return customerId; }
    string getName()    { return name; }
    int getUnits()      { return units; }
    float getBill()     { return billAmount; }

    // Display one customer's bill
    void displayBill() {
        cout << "Customer ID: " << customerId
             << " | Name: " << name
             << " | Units Consumed: " << units
             << " | Bill Amount: Rs " << billAmount << endl;
    }

    // Convert customer record into a single line of text (for saving to file)
    string toFileString() {
        return to_string(customerId) + "," + name + "," +
               to_string(units) + "," + to_string(billAmount);
    }
};

// ---------------- Global Array of Customer Objects ----------------
Customer customers[MAX_CUSTOMERS];
int customerCount = 0;

// ---------------- Function Prototypes ----------------
void addCustomer();
void showAllBills();
int  findCustomerIndex(int id);
void saveToFile();
void loadFromFile();
void displayMenu();

// ---------------- Main Function ----------------
int main() {
    loadFromFile();   // load any previously saved customer data on startup

    int choice;
    do {
        displayMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addCustomer();  break;
            case 2: showAllBills(); break;
            case 3: saveToFile();   break;
            case 4: cout << "Exiting program. Goodbye!" << endl; break;
            default: cout << "Invalid choice! Try again." << endl;
        }
        cout << endl;

    } while (choice != 4);

    return 0;
}

// ---------------- Function Definitions ----------------

void displayMenu() {
    cout << "===== Electricity Bill Management System =====" << endl;
    cout << "1. Add Customer & Generate Bill" << endl;
    cout << "2. Show All Customer Bills" << endl;
    cout << "3. Save Customer Details to File" << endl;
    cout << "4. Exit" << endl;
}

void addCustomer() {
    if (customerCount >= MAX_CUSTOMERS) {
        cout << "Customer list is full!" << endl;
        return;
    }

    int id, units;
    string name;

    cout << "Enter Customer ID: ";
    cin >> id;

    if (findCustomerIndex(id) != -1) {
        cout << "A customer with this ID already exists!" << endl;
        return;
    }

    cout << "Enter Customer Name (single word, no spaces): ";
    cin >> name;

    cout << "Enter Units Consumed: ";
    cin >> units;

    customers[customerCount] = Customer(id, name, units);
    customerCount++;

    cout << "Customer added and bill generated successfully!" << endl;
    customers[customerCount - 1].displayBill();
}

void showAllBills() {
    if (customerCount == 0) {
        cout << "No customers added yet!" << endl;
        return;
    }

    cout << "----- All Customer Bills -----" << endl;
    for (int i = 0; i < customerCount; i++) {
        customers[i].displayBill();
    }
}

int findCustomerIndex(int id) {
    for (int i = 0; i < customerCount; i++) {
        if (customers[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

// Saves all current customer records to a text file (overwrites old file)
void saveToFile() {
    ofstream outFile(FILENAME);

    if (!outFile) {
        cout << "Error: Could not open file for saving!" << endl;
        return;
    }

    for (int i = 0; i < customerCount; i++) {
        outFile << customers[i].toFileString() << endl;
    }

    outFile.close();
    cout << "Customer details saved to '" << FILENAME << "' successfully!" << endl;
}

// Loads customer records from the text file when the program starts
void loadFromFile() {
    ifstream inFile(FILENAME);

    if (!inFile) {
        // No existing file yet — that's fine on first run
        return;
    }

    string line;
    while (getline(inFile, line) && customerCount < MAX_CUSTOMERS) {
        int id, units;
        string name;
        float bill;

        // Parse comma-separated values: id,name,units,bill
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);
        size_t pos3 = line.find(',', pos2 + 1);

        if (pos1 == string::npos || pos2 == string::npos || pos3 == string::npos)
            continue; // skip malformed lines

        id    = stoi(line.substr(0, pos1));
        name  = line.substr(pos1 + 1, pos2 - pos1 - 1);
        units = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
        bill  = stof(line.substr(pos3 + 1));

        customers[customerCount] = Customer(id, name, units);
        customerCount++;
    }

    inFile.close();

    if (customerCount > 0) {
        cout << "Loaded " << customerCount << " existing customer record(s) from file." << endl << endl;
    }
}