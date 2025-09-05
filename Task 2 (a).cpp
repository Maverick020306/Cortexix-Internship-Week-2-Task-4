#include <iostream>
#include <fstream>
#include <vector>
using namespace std;
class BankAccount
{
	public:
    	int accountNumber;
    	string name;
    	double balance;
    	BankAccount(int accNo = 0, string n = "", double b = 0.0) 
		{
        	accountNumber = accNo;
        	name = n;
        	balance = b;
    	}
    	void deposit(double amount) 
		{
        	balance += amount;
        	cout << "Amount deposited successfully.\n";
    	}
    	void withdraw(double amount) 
		{
        	if (amount <= balance) 
			{
            	balance -= amount;
            	cout << "Amount withdrawn successfully.\n";
        	} 
		else 
			{
            	cout << "Insufficient balance.\n";
        	}
    	}
    	void checkBalance() 
		{
        	cout << "Account Number: " << accountNumber
             << "\nName: " << name
             << "\nBalance: " << balance << "\n";
    	}
};
// Global accounts list
vector<BankAccount> accounts;
// Save all accounts to file
void saveAccounts() 
{
    ofstream file("accounts.txt");
    for (auto &acc : accounts) 
	{
        file << acc.accountNumber << " " << acc.name << " " << acc.balance << endl;
    }
    file.close();
}
// Load accounts from file
void loadAccounts() 
{
    ifstream file("accounts.txt");
    int accNo;
    string name;
    double balance;
    while (file >> accNo >> name >> balance) 
	{
        accounts.push_back(BankAccount(accNo, name, balance));
    }
    file.close();
}
// Find account by number
BankAccount* findAccount(int accNo)
{
    for (auto &acc : accounts) 
	{
        if (acc.accountNumber == accNo) return &acc;
    }
    return nullptr;
}
int main() 
{
    loadAccounts(); // Load existing accounts from file
    int choice;
    do 
	{
        cout << "\n===== Banking System Menu =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        if (choice == 1) 
		{
            int accNo;
            string name;
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter Name: ";
            cin >> name;
            accounts.push_back(BankAccount(accNo, name, 0));
            cout << "Account created successfully.\n";
            saveAccounts();
        }
        else if (choice == 2) 
		{
            int accNo; double amount;
            cout << "Enter Account Number: ";
            cin >> accNo;
            BankAccount* acc = findAccount(accNo);
            if (acc) 
			{
                cout << "Enter Amount to Deposit: ";
                cin >> amount;
                acc->deposit(amount);
                saveAccounts();
            } 
			else 
			{
                cout << "Account not found.\n";
            }
        }
        else if (choice == 3) 
		{
            int accNo; double amount;
            cout << "Enter Account Number: ";
            cin >> accNo;
            BankAccount* acc = findAccount(accNo);
            if (acc) 
			{
                cout << "Enter Amount to Withdraw: ";
                cin >> amount;
                acc->withdraw(amount);
                saveAccounts();
            } 
			else 
			{
                cout << "Account not found.\n";
            }
        }
        else if (choice == 4) 
		{
            int accNo;
            cout << "Enter Account Number: ";
            cin >> accNo;
            BankAccount* acc = findAccount(accNo);
            if (acc) 
			{
                acc->checkBalance();
            } 
			else 
			{
                cout << "Account not found.\n";
            }
        }
        else if (choice == 5) 
		{
            cout << "Exiting... Data saved.\n";
            saveAccounts();
        }
        else
		{
            cout << "Invalid choice. Please try again.\n";
        }
    } 
	while (choice != 5);
    return 0;
}

