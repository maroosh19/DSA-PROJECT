#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

// CYBER CAFE MANAGEMENT SYSTEM
// Three presentation modules for a team of three students.
// Data structures: Singly Linked List and Arrays.
// Algorithms: Linear Search and Bubble Sort.
//
// Complexity overview:
// Customer search (linear): Best O(1), Average/Worst O(n), Space O(1).
// Customer display: O(n) time, O(1) extra space.
// Computer lookup (linear): Best O(1), Average/Worst O(m), Space O(1).
// Bill sorting (bubble sort): Best O(n) with early-stop flag;
// Average/Worst O(n^2), Space O(1).
// Here n = number of customers/bills and m = number of computers.

const int MAX_COMPUTERS = 5;
const int MAX_SESSIONS = 100;
const int MAX_BILLS = 100;
const double HOURLY_RATE = 100.0;

// -------------------- DATA STRUCTURES --------------------

struct Customer {
    int id;
    string name;
    string phone;
    Customer* next;
};

struct Computer {
    int id;
    bool occupied;
    int customerId;
    int sessionMinutes;
};

struct Session {
    int customerId;
    int computerId;
    int minutes;
    bool billGenerated;
};

struct Bill {
    int billId;
    int customerId;
    int computerId;
    int minutes;
    double amount;
};

// -------------------- MAIN SYSTEM CLASS --------------------

class CyberCafe {
private:
    Customer* head;
    int nextCustomerId;

    Computer computers[MAX_COMPUTERS];
    Session sessions[MAX_SESSIONS];
    int sessionCount;

    Bill bills[MAX_BILLS];
    int billCount;
    int nextBillId;

    // Helper: find a customer using linear search in the linked list.
    Customer* findCustomer(int id) const {
        Customer* current = head;
        while (current != nullptr) {
            if (current->id == id)
                return current;
            current = current->next;
        }
        return nullptr;
    }

    // Helper: find a computer in the array.
    int findComputer(int id) const {
        for (int i = 0; i < MAX_COMPUTERS; i++) {
            if (computers[i].id == id)
                return i;
        }
        return -1;
    }

    void pauseScreen() const {
        cout << "\nPress ENTER to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

public:
    CyberCafe() : head(nullptr), nextCustomerId(1),
                  sessionCount(0), billCount(0), nextBillId(1) {
        for (int i = 0; i < MAX_COMPUTERS; i++) {
            computers[i] = {i + 1, false, -1, 0};
        }
    }

    ~CyberCafe() {
        Customer* current = head;
        while (current != nullptr) {
            Customer* next = current->next;
            delete current;
            current = next;
        }
    }

    // =========================================================
    // MODULE 1 - CUSTOMER MANAGEMENT (GIRL 1)
    // =========================================================

    void addCustomer() {
        string name, phone;

        cout << "Enter customer name: ";
        getline(cin >> ws, name);
        cout << "Enter phone number: ";
        getline(cin >> ws, phone);

        Customer* newNode = new Customer;
        newNode->id = nextCustomerId++;
        newNode->name = name;
        newNode->phone = phone;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
        } else {
            Customer* current = head;
            while (current->next != nullptr)
                current = current->next;
            current->next = newNode;
        }

        cout << "\nCustomer registered successfully!\n";
        cout << "Customer ID: " << newNode->id << "\n";
    }

    void displayCustomers() const {
        if (head == nullptr) {
            cout << "No customers registered yet.\n";
            return;
        }

        cout << "\nCUSTOMER RECORDS\n";
        cout << "ID\tName\t\tPhone\n";
        cout << "----------------------------------------\n";

        Customer* current = head;
        while (current != nullptr) {
            cout << current->id << "\t"
                 << current->name << "\t\t"
                 << current->phone << "\n";
            current = current->next;
        }
    }

    void searchCustomer() const {
        int id;
        cout << "Enter customer ID: ";
        cin >> id;

        Customer* result = findCustomer(id);

        if (result != nullptr) {
            cout << "\nCustomer found!\n";
            cout << "ID: " << result->id << "\n";
            cout << "Name: " << result->name << "\n";
            cout << "Phone: " << result->phone << "\n";
        } else {
            cout << "Customer not found.\n";
        }
    }

    void customerModule() {
        int choice;
        do {
            cout << "\n========== MODULE 1: CUSTOMER MANAGEMENT ==========\n";
            cout << "1. Add Customer\n";
            cout << "2. Display Customers\n";
            cout << "3. Search Customer\n";
            cout << "0. Back to Main Menu\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: addCustomer(); break;
                case 2: displayCustomers(); break;
                case 3: searchCustomer(); break;
                case 0: break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }

    // =========================================================
    // MODULE 2 - COMPUTER MANAGEMENT (GIRL 2)
    // =========================================================

    void displayComputers() const {
        cout << "\nCOMPUTER STATUS\n";
        cout << "PC ID\tStatus\t\tCustomer ID\n";
        cout << "----------------------------------------\n";

        for (int i = 0; i < MAX_COMPUTERS; i++) {
            cout << computers[i].id << "\t"
                 << (computers[i].occupied ? "Occupied" : "Available")
                 << "\t\t";
            if (computers[i].occupied)
                cout << computers[i].customerId;
            else
                cout << "-";
            cout << "\n";
        }
    }

    void assignComputer() {
        int customerId, computerId;

        cout << "Enter registered customer ID: ";
        cin >> customerId;

        if (findCustomer(customerId) == nullptr) {
            cout << "Customer does not exist. Register the customer first.\n";
            return;
        }

        cout << "Enter computer ID (1-5): ";
        cin >> computerId;

        int index = findComputer(computerId);
        if (index == -1) {
            cout << "Invalid computer ID.\n";
            return;
        }

        if (computers[index].occupied) {
            cout << "This computer is already occupied.\n";
            return;
        }

        computers[index].occupied = true;
        computers[index].customerId = customerId;
        computers[index].sessionMinutes = 0;

        cout << "Computer " << computerId
             << " assigned to customer " << customerId << ".\n";
    }

    void releaseComputer() {
        int computerId, minutes;

        cout << "Enter computer ID to release: ";
        cin >> computerId;

        int index = findComputer(computerId);
        if (index == -1) {
            cout << "Invalid computer ID.\n";
            return;
        }

        if (!computers[index].occupied) {
            cout << "This computer is already available.\n";
            return;
        }

        cout << "Enter session duration in minutes: ";
        cin >> minutes;

        if (minutes <= 0) {
            cout << "Duration must be greater than zero.\n";
            return;
        }

        if (sessionCount == MAX_SESSIONS) {
            cout << "Session storage is full. Cannot release this session.\n";
            return;
        }

        sessions[sessionCount++] = {
            computers[index].customerId, computerId, minutes, false
        };

        cout << "Session completed and saved for billing.\n";

        computers[index].occupied = false;
        computers[index].customerId = -1;
        computers[index].sessionMinutes = 0;
    }

    void computerModule() {
        int choice;
        do {
            cout << "\n========== MODULE 2: COMPUTER MANAGEMENT ==========\n";
            cout << "1. Display Computers\n";
            cout << "2. Assign Computer\n";
            cout << "3. Release Computer\n";
            cout << "0. Back to Main Menu\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: displayComputers(); break;
                case 2: assignComputer(); break;
                case 3: releaseComputer(); break;
                case 0: break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }

    // =========================================================
    // MODULE 3 - BILLING MANAGEMENT (GIRL 3)
    // =========================================================

    void generateBill() {
        int customerId;
        cout << "Enter customer ID for billing: ";
        cin >> customerId;

        int sessionIndex = -1;
        for (int i = 0; i < sessionCount; i++) {
            if (sessions[i].customerId == customerId &&
                !sessions[i].billGenerated) {
                sessionIndex = i;
                break;
            }
        }

        if (sessionIndex == -1) {
            cout << "No unbilled completed session found for this customer.\n";
            return;
        }

        if (billCount == MAX_BILLS) {
            cout << "Bill storage is full.\n";
            return;
        }

        double amount = (sessions[sessionIndex].minutes / 60.0) * HOURLY_RATE;

        bills[billCount++] = {
            nextBillId++,
            customerId,
            sessions[sessionIndex].computerId,
            sessions[sessionIndex].minutes,
            amount
        };

        sessions[sessionIndex].billGenerated = true;

        cout << fixed << setprecision(2);
        cout << "\n========== CUSTOMER BILL ==========\n";
        cout << "Bill ID: " << bills[billCount - 1].billId << "\n";
        cout << "Customer ID: " << customerId << "\n";
        cout << "Computer ID: " << sessions[sessionIndex].computerId << "\n";
        cout << "Duration: " << sessions[sessionIndex].minutes << " minutes\n";
        cout << "Hourly rate: Rs. " << HOURLY_RATE << "\n";
        cout << "Total amount: Rs. " << amount << "\n";
        cout << "===================================\n";
    }

    void displayBills() const {
        if (billCount == 0) {
            cout << "No bills generated yet.\n";
            return;
        }

        cout << fixed << setprecision(2);
        cout << "\nBILL RECORDS\n";
        cout << "Bill ID\tCustomer\tPC ID\tMinutes\tAmount\n";
        cout << "------------------------------------------------\n";

        for (int i = 0; i < billCount; i++) {
            cout << bills[i].billId << "\t"
                 << bills[i].customerId << "\t\t"
                 << bills[i].computerId << "\t"
                 << bills[i].minutes << "\tRs. "
                 << bills[i].amount << "\n";
        }
    }

    void sortBills() {
        if (billCount < 2) {
            cout << "At least two bills are needed for sorting.\n";
            return;
        }

        // Bubble Sort: arrange bills from lowest to highest amount.
        for (int i = 0; i < billCount - 1; i++) {
            bool swapped = false;

            for (int j = 0; j < billCount - i - 1; j++) {
                if (bills[j].amount > bills[j + 1].amount) {
                    Bill temp = bills[j];
                    bills[j] = bills[j + 1];
                    bills[j + 1] = temp;
                    swapped = true;
                }
            }

            if (!swapped)
                break;
        }

        cout << "Bills sorted from lowest to highest amount.\n";
        displayBills();
    }

    void billingModule() {
        int choice;
        do {
            cout << "\n========== MODULE 3: BILLING MANAGEMENT ==========\n";
            cout << "1. Generate Bill\n";
            cout << "2. Display Bills\n";
            cout << "3. Sort Bills by Amount\n";
            cout << "0. Back to Main Menu\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: generateBill(); break;
                case 2: displayBills(); break;
                case 3: sortBills(); break;
                case 0: break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }

    // -------------------- MAIN MENU --------------------

    void run() {
        int choice;

        do {
            cout << "\n============================================\n";
            cout << "       CYBER CAFE MANAGEMENT SYSTEM\n";
            cout << "============================================\n";
            cout << "1. Customer Management\n";
            cout << "2. Computer Management\n";
            cout << "3. Billing Management\n";
            cout << "0. Exit System\n";
            cout << "--------------------------------------------\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Please enter a number.\n";
                continue;
            }

            switch (choice) {
                case 1: customerModule(); break;
                case 2: computerModule(); break;
                case 3: billingModule(); break;
                case 0:
                    cout << "\nThank you for using Cyber Cafe Management System!\n";
                    break;
                default:
                    cout << "Invalid choice. Select 0-3.\n";
            }
        } while (choice != 0);
    }
};

int main() {
    CyberCafe cafe;
    cafe.run();
    return 0;
}
