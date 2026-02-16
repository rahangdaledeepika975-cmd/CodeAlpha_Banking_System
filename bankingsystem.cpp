#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

class Transaction 
{
public:
    string type;
    double amount;

    Transaction(string t, double a)
     {
        type = t;
        amount = a;
    }
};

class Account 
{
private:
    int accountNumber;
    string customerName;
    double balance;
    vector<Transaction> transactions;

public:
    Account(int accNo, string name, double initialBalance)
     {
        accountNumber = accNo;
        customerName = name;
        balance = initialBalance;
    }

    int getAccountNumber() 
    {
        return accountNumber;
    }

    string getCustomerName() 
    {
        return customerName;
    }

    double getBalance() 
    {
        return balance;
    }

    void deposit(double amount) 
    {
        if (amount <= 0) 
        {
            cout << "Invalid deposit amount!" << endl;
            return;
        }
        balance += amount;
        transactions.push_back(Transaction("Deposit", amount));
        cout << "Amount deposited successfully."<<endl;
    }

    void withdraw(double amount) 
    {
        if (amount <= 0 || amount > balance) 
        {
            cout << "Invalid or insufficient balance!"<<endl;
            return;
        }
        balance -= amount;
        transactions.push_back(Transaction("Withdraw", amount));
        cout << "Amount withdrawn successfully."<<endl;
    }

    void transfer(Account &receiver, double amount)
     {
        if (amount <= 0 || amount > balance) 
        {
            cout << "Transfer failed! Insufficient balance."<<endl;
            return;
        }
        balance -= amount;
        receiver.balance += amount;

        transactions.push_back(Transaction("Transfer Sent", amount));
        receiver.transactions.push_back(Transaction("Transfer Received", amount));

        cout << "Transfer successful."<<endl;
    }

    void showTransactions()
     {

        cout << "Transaction History for " << customerName << ":"<<endl;
        for (auto &t : transactions)
         {
            cout << t.type << " : " << t.amount << endl;
        }
    }

    void displayAccountInfo() 
    {
        cout << "Account Number : " << accountNumber << endl;
        cout << "Customer Name  : " << customerName << endl;
        cout << "Balance        : " << fixed << setprecision(2) << balance << endl;
    }
};

int main() 
{

    vector<Account> accounts;
    int choice;

    do {
        cout << "========== BANKING SYSTEM =========="<<endl;
        cout << "1. Create Account"<<endl;
        cout << "2. Deposit"<<endl;
        cout << "3. Withdraw"<<endl;
        cout << "4. Transfer"<<endl;
        cout << "5. View Account Info"<<endl;
        cout << "6. View Transaction History"<<endl;
        cout << "0. Exit"<<endl;
        cout << "Enter choice: "<<endl;
        cin >> choice;

        if (choice == 1)
         {
            int accNo;
            string name;
            double balance;

            cout << "Enter Account Number: "<<endl;
            cin >> accNo;
            cout << "Enter Customer Name: "<<endl;
            cin >> name;
            cout << "Enter Initial Balance: "<<endl;
            cin >> balance;

            accounts.push_back(Account(accNo, name, balance));
            cout << "Account created successfully!"<<endl;
        }

        else if (choice >= 2 && choice <= 6) 
        {
            int accNo;
            cout << "Enter Account Number: "<<endl;
            cin >> accNo;

            bool found = false;

            for (auto &acc : accounts) 
            {
                if (acc.getAccountNumber() == accNo) 
                {
                    found = true;

                    if (choice == 2)
                     {
                        double amt;
                        cout << "Enter deposit amount: "<<endl;
                        cin >> amt;
                        acc.deposit(amt);
                    }

                    else if (choice == 3) 
                    {
                        double amt;
                        cout << "Enter withdrawal amount: "<<endl;
                        cin >> amt;
                        acc.withdraw(amt);
                    }

                    else if (choice == 4) 
                    {
                        int receiverAccNo;
                        double amt;
                        cout << "Enter Receiver Account Number: <<endl";
                        cin >> receiverAccNo;
                        cout << "Enter transfer amount: "<<endl;
                        cin >> amt;

                        for (auto &receiver : accounts)
                         {
                            if (receiver.getAccountNumber() == receiverAccNo) 
                            {
                                acc.transfer(receiver, amt);
                                break;
                            }
                        }
                    }

                    else if (choice == 5) 
                    {
                        acc.displayAccountInfo();
                    }

                    else if (choice == 6) 
                    {
                        acc.showTransactions();
                    }

                    break;
                }
            }

            if (!found)
             {
                cout << "Account not found!"<<endl;
            }
        }

    } 
    while (choice != 0);
    cout << "Thank you for using Banking System!"<<endl;
    return 0;
}
