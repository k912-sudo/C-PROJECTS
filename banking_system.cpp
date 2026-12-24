#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    double balance = 0.0;
    int choice;
    double amount;

    while (true) {
        cout << "\n=== Simple Bank ===\n";
        cout << "1. Balance  2. Deposit  3. Withdraw  0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            cout << "Balance: $" << fixed << setprecision(2) << balance << "\n";
        } else if (choice == 2) {
            cout << "Deposit amount: $";
            cin >> amount;
            if (amount > 0) balance += amount;
            else cout << "Invalid amount.\n";
        } else if (choice == 3) {
            cout << "Withdraw amount: $";
            cin >> amount;
            if (amount > 0 && amount <= balance) balance -= amount;
            else cout << "Invalid amount or insufficient funds.\n";
        }
    }

    return 0;
}