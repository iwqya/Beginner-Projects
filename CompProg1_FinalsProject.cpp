
#include <iostream>
#include <iomanip>
#include <fstream> // file pointer, directs the code to read / write files
#include <string>
#include <conio.h> // used for getch()
using namespace std;

// User structure, used to identify the active user
struct User {
    string name;
    int bank_number;
    int pin;
    double balance; // Persistent balance (updated after per transaction / session)
    };

// Log-in function
    bool login(User &currentUser) {
        ifstream users("users.txt"); // searches for user file
        if (!users) {
            cout << "No users found. Please sign up first.\n";
            cout << "Press any key to exit...";
            getch();
            return false;
        }
        int attempts = 0;
        bool success = false;
        // 3 attempts for log-in
        while (attempts < 3) {
            int bankNum, enteredPin;
            cout << "\nEnter Bank Number: ";
            cin >> bankNum;
            cout << "Enter PIN: ";
            cin >> enteredPin;
            // allows text file to be read again
            users.clear();
            users.seekg(0, ios::beg);
            User temp;
            while (users >> temp.bank_number >> temp.pin >> temp.balance) {
                users.ignore();
                getline(users, temp.name);
                    if (temp.bank_number == bankNum && temp.pin == enteredPin) {
                        currentUser = temp;
                        cout << "\nLog-in successful! Welcome, " << currentUser.name << "!\n";
                        success = true;
                        break;
                    }
            }
            if (success) {
                break;
            }
            if (!success) {
                attempts++;
                cout << "\nIncorrect Bank Number or PIN. ";
                if (attempts < 3) {
                    cout << "Try again (" << 3 - attempts << " attempts left).\n";
                }
                else {
                    cout << "Maximum attempts reached. Access denied.\n";
                    cout << "Press any key to exit...";
                    getch();
                }
            }
        }
        if (!success) {
            cout << "Press any key to exit...";
            getch();
        }
        return success;
    }

// Sign-Up Function
    void signup() {
        ofstream outusers("users.txt", ios::app); // prepares the file to be written on
        User newUser;
        cout << "\nEnter Name (Format: LastName, FirstName Initial.): ";
        cin.ignore();
        getline(cin, newUser.name);
        cout << "Enter new Bank Number: ";
        cin >> newUser.bank_number;
        cout << "Set a 4-digit PIN: ";
        cin >> newUser.pin;
        newUser.balance = 10000; // Starting balance
        outusers << newUser.bank_number << " " << newUser.pin << " " << newUser.balance << " " << newUser.name << endl; // writes new user in external text file
        cout << "\nSign-up successful! You can now log in.\n";
    }

// Banking Functions
    double Deposit(double balance, double amount, int bank_number) {
        if (amount >= 0) {
            balance += amount;
            cout << "\nDeposit Successful! Added " << amount << " to your account.\n";
            cout << "Total Balance: " << balance << endl;
            ofstream outusers("history_" + to_string(bank_number) + ".txt", ios::app); // saves deposit history in bank account history
            outusers << "Deposit: +" << amount << " | Balance: " << balance << endl;
        }
        else {
            cout << "\nDeposit Error! Enter a valid amount.\n";
        }
        return balance;
    }

    double Withdraw(double balance, double amount, int bank_number) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "\nWithdrawal Successful! Deducted " << amount << " from your account.\n";
            cout << "Total Balance: " << balance << endl;
            ofstream outusers("history_" + to_string(bank_number) + ".txt", ios::app); // saves withdrawal history in bank account history
            outusers << "Withdrawal: -" << amount << " | Balance: " << balance << endl;
        }
        else {
            cout << "\nWithdrawal Error! Enter a valid amount within your balance.\n";
        }
        return balance;
    }
       
    double BalanceInquiry(double balance) {
        cout << "\nYour current balance is: " << balance << endl;
        return balance;
    }

    void ShowTransactionHistory(int bank_number) {
        ifstream infile("history_" + to_string(bank_number) + ".txt");
        if (!infile) {
            cout << "\nNo transaction history found.\n";
            return;
        }
        string line;
        cout << "\n--- Transaction History ---\n";
        while (getline(infile, line)) {
            cout << line << endl;
        }
    cout << "----------------------------\n";
    }

// Update User's balance in records
    void UpdateUserBalance(User currentUser) {
        ifstream infile("users.txt");
        ofstream tempFile("temp.txt");
        User temp;
        while (infile >> temp.bank_number >> temp.pin >> temp.balance) {
            getline(infile, temp.name);
            if (temp.bank_number == currentUser.bank_number) {
                temp.balance = currentUser.balance; // Update balance
            }
        tempFile << temp.bank_number << " " << temp.pin << " " << temp.balance << " " << temp.name << endl;
        }
        infile.close();
        tempFile.close();
        remove("users.txt");
        rename("temp.txt", "users.txt");
    }

// Main Code
    int main() {
        User currentUser;
        int loginChoice;

        cout << "=========================================\n";
        cout << " Welcome to Simple Banking \n";
        cout << "=========================================\n";

        cout << "\n1 - Log-in\n2 - Sign-up\n\nChoice: ";

        cin >> loginChoice;

        if (loginChoice == 1) {
            if (!login(currentUser))
            return 0;
        }
        else if (loginChoice == 2) {
            signup();
            if (!login(currentUser))
            return 0;
        }
        else {
            cout << "\nInvalid option. Press any key to exit...";
            getch();
            return 0;
        }

        double deposit, withdraw;
        int transaction;
        char choice1;
        double totalDeposits = 0, totalWithdrawals = 0;

        do {  
            cout << "\n------------------------------------\n";
            cout << " Transactions \n";
            cout << "------------------------------------\n";
            cout << "1 - Deposit" << endl;
            cout << "2 - Withdrawal" << endl;
            cout << "3 - Check Balance" << endl;
            cout << "4 - Transaction History" << endl;
            cout << "------------------------------------\n";
            cout << "Enter your choice: ";

            cin >> transaction;
            cout << fixed << setprecision(2);

            // Directs the user to the transaction of their choice
            switch (transaction) {

                case 1:
                cout << "\nEnter Amount to be deposited: ";
                cin >> deposit;
                currentUser.balance = Deposit(currentUser.balance, deposit, currentUser.bank_number);
                totalDeposits += deposit;
                break;

                case 2:
                cout << "\nEnter Amount to be withdrawn: ";
                cin >> withdraw;
                currentUser.balance = Withdraw(currentUser.balance, withdraw, currentUser.bank_number);
                totalWithdrawals += withdraw;
                break;

                case 3:
                BalanceInquiry(currentUser.balance);
                break;

                case 4:
                ShowTransactionHistory(currentUser.bank_number);
                break;

                default:
                cout << "\nInvalid Input! Please choose a valid option.\n";
                break;
            }

            cout << "\nDo you want to perform another transaction? (Y / N): ";
            cin >> choice1;

        } while (choice1 != 'N' && choice1 != 'n');

    // Update persistent balance
    UpdateUserBalance(currentUser);

    // Session Summary Report
    cout << "\n=================================================\n";
    cout << " Session Summary \n";
    cout << "==================================================\n";
    cout << "Name\t\t\t: " << currentUser.name << endl;
    cout << "Bank Number\t\t: " << currentUser.bank_number << endl;
    cout << "Total Deposits\t\t: " << totalDeposits << endl;
    cout << "Total Withdrawals\t: " << totalWithdrawals << endl;
    cout << "Final Balance\t\t: " << currentUser.balance << endl;
    cout << "==================================================\n";
    cout << "Thank you!\n";
    cout << "Press any key to exit..." << endl;
    getch();
    return 0;
}