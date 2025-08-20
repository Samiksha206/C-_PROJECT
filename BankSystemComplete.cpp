#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// This is the Account class to store account information
class Account {
private:
    int accountNumber;
    string name;
    char type; // S for Savings, C for Current
    double balance;

public:
    // Default constructor - makes empty account
    Account() : accountNumber(0), name(""), type('S'), balance(0.0) {}
    // Constructor with parameters - makes account with given values
    Account(int accNo, string nm, char tp, double bal)
        : accountNumber(accNo), name(nm), type(tp), balance(bal) {}
    // Destructor
    ~Account() {}
    
    // Functions to set account information
    void setAccountNumber(int accNo) { accountNumber = accNo; }
    void setName(const string& nm) { name = nm; }
    void setType(char tp) { type = tp; }
    void setBalance(double bal) { balance = bal; }
    
    // Functions to get account information
    int getAccountNumber() const { return accountNumber; }
    string getName() const { return name; }
    char getType() const { return type; }
    double getBalance() const { return balance; }
    
    // Function to add money to account
    void deposit(double amount) { balance += amount; }
    // Function to take money from account
    bool withdraw(double amount) {
        if (balance >= amount) {
            balance -= amount;
            return true;
        }
        return false;
    }
    // Function to show account details on screen
    void display() const {
        cout << left << setw(8) << accountNumber 
             << left << setw(15) << name 
             << left << setw(8) << type 
             << fixed << setprecision(2) << balance << endl;
    }
};


// This class manages all the bank accounts
class BankManager {
private:
    vector<Account> accounts; // List to store all accounts
    
    // Function to read accounts from file
    void loadAccounts() {
        accounts.clear();
        ifstream fin("accounts.dat", ios::binary);
        if (!fin) return; // If file doesn't exist, just return
        
        Account acc;
        while (fin.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
            accounts.push_back(acc);
        }
        fin.close();
    }
    
    // Function to save accounts to file
    void saveAccounts() {
        ofstream fout("accounts.dat", ios::binary | ios::trunc);
        for (const auto& acc : accounts) {
            fout.write(reinterpret_cast<const char*>(&acc), sizeof(Account));
        }
        fout.close();
    }

public:
    // Constructor - loads accounts when program starts
    BankManager() { loadAccounts(); }
    // Destructor - saves accounts when program ends
    ~BankManager() { saveAccounts(); }
    
    // Function to get accounts list for reports
    const vector<Account>& getAccounts() const { return accounts; }
    
    // Function to add a new account
    void addAccount() {
        int accNo; 
        string nm; 
        char tp; 
        double bal;
        
        cout << "Enter Account Number: "; 
        if (!(cin >> accNo)) {
            cout << "Invalid input! Please enter a valid account number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        
        // Check if account already exists
        if (searchAccount(accNo) != -1) {
            cout << "Account already exists!\n"; 
            return;
        }
        
        cout << "Enter Name: "; 
        cin.ignore(); 
        getline(cin, nm);
        
        if (nm.empty()) {
            cout << "Name cannot be empty!\n";
            return;
        }
        
        cout << "Enter Type (S for Savings / C for Current): "; 
        cin >> tp;
        
        if (tp != 'S' && tp != 's' && tp != 'C' && tp != 'c') {
            cout << "Invalid account type! Please enter S or C.\n";
            return;
        }
        cout << "Enter Initial Balance: "; 
        if (!(cin >> bal) || bal < 0) {
            cout << "Invalid balance! Please enter a valid positive amount.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        
        // Make sure type is uppercase
        if (tp == 's') tp = 'S';
        if (tp == 'c') tp = 'C';
        
        accounts.push_back(Account(accNo, nm, tp, bal));
        saveAccounts();
        cout << "Account added successfully!\n";
        cout << "Account Number: " << accNo << ", Name: " << nm << ", Type: " << tp << ", Balance: $" << fixed << setprecision(2) << bal << "\n";
    }
    
    // Function to show all accounts
    void displayAllAccounts() const {
        if (accounts.empty()) {
            cout << "No accounts found!\n";
            return;
        }
        
        cout << left << setw(8) << "AccNo" 
             << left << setw(15) << "Name" 
             << left << setw(8) << "Type" 
             << "Balance\n";
        cout << "--------------------------------------------\n";
        
        for (const auto& acc : accounts) {
            acc.display();
        }
    }
    
    // Function to find an account by account number
    int searchAccount(int accNo) const {
        for (size_t i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accNo) {
                return i; // Return position in list
            }
        }
        return -1; // Not found
    }
    
    // Function to change account details
    void updateAccount() {
        int accNo; 
        cout << "Enter Account Number to update: "; 
        cin >> accNo;
        
        int idx = searchAccount(accNo);
        if (idx == -1) { 
            cout << "Account not found!\n"; 
            return; 
        }
        
        string nm; 
        char tp; 
        double bal;
        
        cout << "Enter New Name: "; 
        cin.ignore(); 
        getline(cin, nm);
        
        cout << "Enter New Type (S for Savings / C for Current): "; 
        cin >> tp;
        cout << "Enter New Balance: "; 
        cin >> bal;
        
        accounts[idx].setName(nm);
        accounts[idx].setType(tp);
        accounts[idx].setBalance(bal);
        saveAccounts();
        cout << "Account updated successfully!\n";
    }
    
    // Function to remove an account
    void deleteAccount() {
        int accNo; 
        cout << "Enter Account Number to delete: "; 
        cin >> accNo;
        
        int idx = searchAccount(accNo);
        if (idx == -1) { 
            cout << "Account not found!\n"; 
            return; 
        }
        
        accounts.erase(accounts.begin() + idx);
        saveAccounts();
        cout << "Account deleted successfully!\n";
    }
    
    // Function to add money to an account
    void depositAmount() {
        int accNo; 
        double amt;
        
        cout << "Enter Account Number: "; 
        cin >> accNo;
        
        int idx = searchAccount(accNo);
        if (idx == -1) { 
            cout << "Account not found!\n"; 
            return; 
        }
        
        cout << "Enter Amount to Deposit: "; 
        cin >> amt;
        
        if (amt <= 0) {
            cout << "Invalid amount! Please enter a positive value.\n";
            return;
        }
        
        accounts[idx].deposit(amt);
        saveAccounts();
        cout << "Amount deposited successfully!\n";
        cout << "New Balance: $" << fixed << setprecision(2) << accounts[idx].getBalance() << "\n";
    }
    
    // Function to take money from an account
    void withdrawAmount() {
        int accNo; 
        double amt;
        
        cout << "Enter Account Number: "; 
        cin >> accNo;
        
        int idx = searchAccount(accNo);
        if (idx == -1) { 
            cout << "Account not found!\n"; 
            return; 
        }
        
        cout << "Current Balance: $" << fixed << setprecision(2) << accounts[idx].getBalance() << "\n";
        cout << "Enter Amount to Withdraw: "; 
        cin >> amt;
        
        if (amt <= 0) {
            cout << "Invalid amount! Please enter a positive value.\n";
            return;
        }
        
        if (accounts[idx].withdraw(amt)) {
            saveAccounts();
            cout << "Amount withdrawn successfully!\n";
            cout << "New Balance: $" << fixed << setprecision(2) << accounts[idx].getBalance() << "\n";
        } else {
            cout << "Insufficient balance! Cannot withdraw $" << fixed << setprecision(2) << amt << "\n";
        }
    }
    
    // Function to get a specific account
    Account* getAccount(int accNo) {
        int idx = searchAccount(accNo);
        if (idx != -1) {
            return &accounts[idx];
        }
        return nullptr;
    }
};

// This class creates reports about all accounts
class Report {
private:
    const vector<Account>& accounts; // Reference to accounts list
public:
    Report(const vector<Account>& accs) : accounts(accs) {}
    
    // Function to show complete report
    void display() const {
        cout << "===========================================\n";
        cout << "           SYSTEM REPORT                  \n";
        cout << "===========================================\n";
        displayAllAccounts();
        showStatistics();
    }
    
    // Function to show all accounts in report
    void displayAllAccounts() const {
        if (accounts.empty()) {
            cout << "No accounts found!\n";
            return;
        }
        cout << left << setw(8) << "AccNo"
             << left << setw(15) << "Name"
             << left << setw(8) << "Type"
             << "Balance\n";
        cout << "--------------------------------------------\n";
        for (const auto& acc : accounts) {
            acc.display();
        }
    }
    
    // Function to calculate and show statistics
    void showStatistics() const {
        if (accounts.empty()) {
            cout << "\nNo accounts to report.\n";
            return;
        }
        int total = accounts.size();
        double maxBal = accounts[0].getBalance();
        int maxIdx = 0;
        double sum = 0.0;
        // Loop through all accounts to find totals and maximum
        for (size_t i = 0; i < accounts.size(); ++i) {
            double bal = accounts[i].getBalance();
            sum += bal;
            if (bal > maxBal) {
                maxBal = bal;
                maxIdx = i;
            }
        }
        cout << "\n===========================================\n";
        cout << "               STATISTICS                  \n";
        cout << "===========================================\n";
        cout << "Total Accounts: " << total << "\n";
        cout << "Total Bank Balance: $" << fixed << setprecision(2) << sum << "\n";
        cout << "Average Balance: $" << fixed << setprecision(2) << (sum / total) << "\n";
        cout << "\nAccount with Highest Balance:\n";
        cout << left << setw(8) << "AccNo"
             << left << setw(15) << "Name"
             << left << setw(8) << "Type"
             << "Balance\n";
        cout << "--------------------------------------------\n";
        accounts[maxIdx].display();
        cout << "===========================================\n";
    }
};

// Function to get valid menu choice from user
int getValidChoice() {
    int choice;
    while (true) {
        cout << "Enter your choice (1-9): ";
        if (cin >> choice && choice >= 1 && choice <= 9) {
            return choice;
        }
        cout << "Invalid input! Please enter a number between 1 and 9.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Main function - this is where the program starts
int main() {
    BankManager manager; // Create bank manager object
    Report report(manager.getAccounts()); // Create report object
    int choice;

    cout << "Welcome to Bank Account Management System!\n";

    // Main program loop
    do {
        cout << "\n======================================\n";
        cout << "   BANK ACCOUNT MANAGEMENT SYSTEM    \n";
        cout << "======================================\n";
        cout << "1. Add Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Search Account\n";
        cout << "4. Update Account\n";
        cout << "5. Delete Account\n";
        cout << "6. Deposit Amount\n";
        cout << "7. Withdraw Amount\n";
        cout << "8. Show Report\n";
        cout << "9. Exit\n";
        cout << "======================================\n";

        choice = getValidChoice();

        // Handle user's menu choice
        switch (choice) {
            case 1:
                cout << "\n--- ADD NEW ACCOUNT ---\n";
                manager.addAccount();
                break;

            case 2:
                cout << "\n--- ALL ACCOUNTS ---\n";
                manager.displayAllAccounts();
                break;

            case 3: {
                cout << "\n--- SEARCH ACCOUNT ---\n";
                int accNo;
                cout << "Enter Account Number to search: ";
                if (cin >> accNo) {
                    Account* acc = manager.getAccount(accNo);
                    if (acc != nullptr) {
                        cout << "\n--- ACCOUNT FOUND ---\n";
                        cout << left << setw(8) << "AccNo" 
                             << left << setw(15) << "Name" 
                             << left << setw(8) << "Type" 
                             << "Balance\n";
                        cout << "--------------------------------------------\n";
                        acc->display();
                    } else {
                        cout << "Account not found!\n";
                    }
                } else {
                    cout << "Invalid account number!\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                break;
            }

            case 4:
                cout << "\n--- UPDATE ACCOUNT ---\n";
                manager.updateAccount();
                break;

            case 5:
                cout << "\n--- DELETE ACCOUNT ---\n";
                manager.deleteAccount();
                break;

            case 6:
                cout << "\n--- DEPOSIT AMOUNT ---\n";
                manager.depositAmount();
                break;

            case 7:
                cout << "\n--- WITHDRAW AMOUNT ---\n";
                manager.withdrawAmount();
                break;

            case 8:
                cout << "\n--- SYSTEM REPORT ---\n";
                report.display();
                break;

            case 9:
                cout << "\n--- THANK YOU FOR USING OUR SYSTEM ---\n";
                cout << "Exiting...\n";
                break;
        }

        // Wait for user to press Enter before showing menu again (except when exiting)
        if (choice != 9) {
            cout << "\nPress Enter to continue...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }

    } while (choice != 9); // Keep showing menu until user chooses to exit

    cout << "\nProgram terminated successfully.\n";
    return 0; // End of program
}
