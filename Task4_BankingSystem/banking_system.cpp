#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

// CLASS 1: Transaction

class Transaction {
public:
    string type;    // Deposit, Withdrawal, Transfer
    double amount;
    string date;

    Transaction(string t, double a) {
        type = t;
        amount = a;

        // Get current date/time
        time_t now = time(0);
        date = ctime(&now);
        date.pop_back(); 
    }

    void display() {
        cout << "  [" << type << "] Amount: Rs." << amount
             << " | Date: " << date << endl;
    }
};

// CLASS 2: Account

class Account {
public:
    int accountNumber;
    double balance;
    vector<Transaction> history;

    Account(int accNo, double initialBalance) {
        accountNumber = accNo;
        balance = initialBalance;
    }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "  Invalid amount.\n";
            return;
        }
        balance += amount;
        history.push_back(Transaction("Deposit", amount));
        cout << "  Deposit successful! New balance: Rs." << balance << endl;
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "  Invalid amount.\n";
            return;
        }
        if (amount > balance) {
            cout << "  Insufficient balance!\n";
            return;
        }
        balance -= amount;
        history.push_back(Transaction("Withdrawal", amount));
        cout << "  Withdrawal successful! New balance: Rs." << balance << endl;
    }

    void showBalance() {
        cout << "  Account No: " << accountNumber
             << " | Balance: Rs." << balance << endl;
    }

    void showHistory() {
        if (history.empty()) {
            cout << "  No transactions yet.\n";
            return;
        }
        cout << "  Transaction History for Account " << accountNumber << ":\n";
        for (auto& t : history)
            t.display();
    }
};

// CLASS 3: Customer

class Customer {
public:
    int customerID;
    string name;
    Account* account; // pointer to their account

    Customer(int id, string n, int accNo, double initialBalance) {
        customerID = id;
        name = n;
        account = new Account(accNo, initialBalance);
    }

    ~Customer() {
        delete account;
    }

    void displayInfo() {
        cout << "  Customer: " << name
             << " | ID: " << customerID << endl;
        account->showBalance();
    }
};

// TRANSFER FUNCTION (between two accounts)

void transfer(Account* from, Account* to, double amount) {
    if (amount <= 0) {
        cout << "  Invalid amount.\n";
        return;
    }
    if (amount > from->balance) {
        cout << "  Insufficient balance for transfer!\n";
        return;
    }
    from->balance -= amount;
    to->balance += amount;
    from->history.push_back(Transaction("Transfer Out", amount));
    to->history.push_back(Transaction("Transfer In", amount));
    cout << "  Transfer successful! Rs." << amount << " transferred.\n";
}

// HELPER: Find customer by account number

Customer* findCustomer(vector<Customer*>& customers, int accNo) {
    for (auto& c : customers)
        if (c->account->accountNumber == accNo)
            return c;
    return nullptr;
}

// MAIN MENU

int main() {
    vector<Customer*> customers;
    int nextCustomerID = 1;
    int nextAccNo = 1001;

    int choice;

    cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "   WELCOME TO CODEBANK\n";
    cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";

    do {
        cout << "\n=== MAIN MENU ===\n";
        cout << "1. Create New Customer & Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Transfer Funds\n";
        cout << "5. Check Balance\n";
        cout << "6. View Transaction History\n";
        cout << "7. Display All Customers\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string name;
            double initialDeposit;
            cout << "  Enter customer name: ";
            cin.ignore();
            getline(cin, name);
            cout << "  Enter initial deposit amount: Rs.";
            cin >> initialDeposit;
            Customer* c = new Customer(nextCustomerID++, name, nextAccNo++, initialDeposit);
            customers.push_back(c);
            cout << "  Account created! Account No: " << c->account->accountNumber
                 << " | Customer ID: " << c->customerID << endl;

        } else if (choice == 2) {
            int accNo; double amt;
            cout << "  Enter account number: ";
            cin >> accNo;
            Customer* c = findCustomer(customers, accNo);
            if (!c) { cout << "  Account not found.\n"; continue; }
            cout << "  Enter deposit amount: Rs.";
            cin >> amt;
            c->account->deposit(amt);

        } else if (choice == 3) {
            int accNo; double amt;
            cout << "  Enter account number: ";
            cin >> accNo;
            Customer* c = findCustomer(customers, accNo);
            if (!c) { cout << "  Account not found.\n"; continue; }
            cout << "  Enter withdrawal amount: Rs.";
            cin >> amt;
            c->account->withdraw(amt);

        } else if (choice == 4) {
            int fromAcc, toAcc; double amt;
            cout << "  Enter your account number: ";
            cin >> fromAcc;
            cout << "  Enter recipient account number: ";
            cin >> toAcc;
            Customer* from = findCustomer(customers, fromAcc);
            Customer* to = findCustomer(customers, toAcc);
            if (!from || !to) { cout << "  One or both accounts not found.\n"; continue; }
            cout << "  Enter transfer amount: Rs.";
            cin >> amt;
            transfer(from->account, to->account, amt);

        } else if (choice == 5) {
            int accNo;
            cout << "  Enter account number: ";
            cin >> accNo;
            Customer* c = findCustomer(customers, accNo);
            if (!c) { cout << "  Account not found.\n"; continue; }
            c->displayInfo();

        } else if (choice == 6) {
            int accNo;
            cout << "  Enter account number: ";
            cin >> accNo;
            Customer* c = findCustomer(customers, accNo);
            if (!c) { cout << "  Account not found.\n"; continue; }
            c->account->showHistory();

        } else if (choice == 7) {
            if (customers.empty()) { cout << "  No customers yet.\n"; continue; }
            cout << "  --- All Customers ---\n";
            for (auto& c : customers)
                c->displayInfo();

        } else if (choice != 8) {
            cout << "  Invalid choice. Try again.\n";
        }

    } while (choice != 8);

    // Cleanup memory
    for (auto& c : customers)
        delete c;

    cout << "\n  Thank you for using CodeBank!\n";
    return 0;
}