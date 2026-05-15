// Source: https://github.com/Abeni0101/CPP-Pharmacy-management-system-with-OOP/blob/main/main.cpp
// Modified for OOP assignment: method separation, additional methods, and clean main()

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>

using namespace std;

class Medicine {
protected:
    string MedName[10];
    int stock[10];
    float price[10];

public:
    Medicine(); // Constructor

    void initializeData();
    void displayInventory();
    bool checkStock(int index, int amount);
    void updateStock(int index, int amount);
    float getPrice(int index);
    string getName(int index);
};

// Pemisahan Konten (Proses) dari Deklarasi
Medicine::Medicine() {
    initializeData();
}

void Medicine::initializeData() {
    string names[] = {"Antibiotics", "Vitamin C", "Acid Free C", "Panadol", "Paracetamol", "Maxi Cal", "Amino Zinc", "Burnex", "Fabuloss 5", "Royal Propollen"};
    int stocks[] = {10, 33, 4, 6, 55, 98, 101, 299, 300, 10};
    float prices[] = {9.99, 5.00, 15.50, 17.99, 4.00, 10.00, 20.00, 6.00, 7.99, 8.99};
    
    for(int i = 0; i < 10; i++) {
        MedName[i] = names[i];
        stock[i] = stocks[i];
        price[i] = prices[i];
    }
}

void Medicine::displayInventory() {
    cout << "\n" << setfill('=') << setw(60) << "" << endl;
    cout << setfill(' ') << left << setw(5) << "ID" << setw(20) << "Medicine Name" << setw(15) << "Stock" << "Price" << endl;
    cout << setfill('-') << setw(60) << "" << setfill(' ') << endl;
    for(int i = 0; i < 10; i++) {
        cout << left << setw(5) << i + 1 << setw(20) << MedName[i] << setw(15) << stock[i] << price[i] << " Birr" << endl;
    }
}

bool Medicine::checkStock(int index, int amount) {
    return (stock[index] >= amount);
}

void Medicine::updateStock(int index, int amount) {
    stock[index] -= amount;
}

float Medicine::getPrice(int index) { return price[index]; }
string Medicine::getName(int index) { return MedName[index]; }

class PharmacySystem {
private:
    Medicine med;
    string currentUser;

public:
  
    void startSystem();         // Pengganti logika di main
    void loginSection();
    void userMenu();
    void employeeMenu();
    void processOrder();        // Method untuk transaksi
    void validatePayment(float total); // Method untuk logika uang
    void saveTransaction(string name, int qty, float total);
    void viewSummary();
    void giveFeedback();
    void viewFeedback();
    void modifyMedicine();
    void exitMessage();
};

void PharmacySystem::startSystem() {
    int choice;
    do {
        system("cls");
        cout << "\t PHARMACY MANAGEMENT SYSTEM\n";
        cout << "\t============================\n";
        cout << "1. Employee Login\n2. User Section\n3. Exit\nChoice: ";
        cin >> choice;
        
        if (choice == 1) loginSection();
        else if (choice == 2) userMenu();
    } while (choice != 3);
    exitMessage();
}

void PharmacySystem::loginSection() {
    string pass;
    cout << "Enter Employee Passcode: ";
    cin >> pass;
    if (pass == "1111") employeeMenu();
    else cout << "Access Denied!\n";
    system("pause");
}

void PharmacySystem::userMenu() {
    int choice;
    do {
        system("cls");
        cout << "-- USER MENU --\n1. Buy Medicine\n2. Give Feedback\n3. Back\nChoice: ";
        cin >> choice;
        if (choice == 1) processOrder();
        if (choice == 2) giveFeedback();
    } while (choice != 3);
}

void PharmacySystem::processOrder() {
    int id, qty;
    system("cls");
    med.displayInventory();
    cout << "\nEnter Medicine ID: "; cin >> id;
    if (id < 1 || id > 10) return;
    
    cout << "Enter Quantity: "; cin >> qty;
    
    if (med.checkStock(id-1, qty)) {
        float total = med.getPrice(id-1) * qty;
        cout << "Total Amount: " << total << " Birr" << endl;
        validatePayment(total);
        med.updateStock(id-1, qty);
        saveTransaction(med.getName(id-1), qty, total);
    } else {
        cout << "Insufficient stock!\n";
    }
    system("pause");
}

void PharmacySystem::validatePayment(float total) {
    float pay;
    do {
        cout << "Insert Payment (Exact amount " << total << "): ";
        cin >> pay;
        if (pay != total) cout << "Payment failed. Please insert the exact amount.\n";
    } while (pay != total);
    cout << "Payment Accepted!\n";
}

void PharmacySystem::saveTransaction(string mName, int qty, float total) {
    ofstream file("summary.txt", ios::app);
    file << "Medicine: " << mName << " | Qty: " << qty << " | Total: " << total << " Birr\n";
    file.close();
}

void PharmacySystem::employeeMenu() {
    int choice;
    do {
        system("cls");
        cout << "-- EMPLOYEE MENU --\n1. View Inventory\n2. View Sales Summary\n3. View Feedback\n4. Back\nChoice: ";
        cin >> choice;
        if (choice == 1) { med.displayInventory(); system("pause"); }
        if (choice == 2) viewSummary();
        if (choice == 3) viewFeedback();
    } while (choice != 4);
}

void PharmacySystem::viewSummary() {
    system("cls");
    ifstream file("summary.txt");
    string line;
    cout << "--- SALES SUMMARY ---\n";
    while (getline(file, line)) cout << line << endl;
    file.close();
    system("pause");
}

void PharmacySystem::giveFeedback() {
    string f;
    cout << "Enter Feedback: "; cin.ignore(); getline(cin, f);
    ofstream file("feedback.txt", ios::app);
    file << "Feedback: " << f << "\n";
    file.close();
    cout << "Thank you!\n"; system("pause");
}

void PharmacySystem::viewFeedback() {
    system("cls");
    ifstream file("feedback.txt");
    string line;
    cout << "--- CLIENT FEEDBACK ---\n";
    while (getline(file, line)) cout << line << endl;
    file.close();
    system("pause");
}

void PharmacySystem::exitMessage() {
    cout << "\nExiting System. Thank you for using our pharmacy.\n";
}

int main() {
    // Main hanya membuat object dan memanggil method utama
    PharmacySystem pharmacy;
    pharmacy.startSystem(); 
    return 0;
}
