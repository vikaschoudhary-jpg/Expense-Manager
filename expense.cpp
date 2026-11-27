
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <map>
#include <limits>
using namespace std;

struct Expense {
    int id;
    string month, category, note;
    double amount;
};

class ExpenseManager {
    vector<Expense> expenses;

    void loadExpenses() {
        expenses.clear();
        ifstream file("expenses.txt");
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            Expense e;
            string amount;

            getline(ss, line, '|');
            e.id = stoi(line);
            getline(ss, e.month, '|');
            getline(ss, e.category, '|');
            getline(ss, amount, '|');
            e.amount = stod(amount);
            getline(ss, e.note);

            expenses.push_back(e);
        }
        file.close();
    }

    void saveExpenses() {
        ofstream file("expenses.txt");
        for (auto e : expenses)
            file << e.id << "|" << e.month << "|"
                 << e.category << "|" << e.amount
                 << "|" << e.note << "\n";
        file.close();
    }

public:
    void addIncome() {
        string month, source;
        double amount;

        cout << "Enter month (YYYY-MM): ";
        getline(cin, month);
        cout << "Enter income source: ";
        getline(cin, source);
        cout << "Enter amount: ";
        cin >> amount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        ofstream file("income.txt", ios::app);
        file << month << "|" << source << "|" << amount << "\n";
        file.close();

        cout << "Income recorded successfully!\n";
    }

    void addExpense() {
        loadExpenses();
        Expense e;

        e.id = 1;
        for (auto x : expenses)
            if (x.id >= e.id) e.id = x.id + 1;

        cout << "Enter month (YYYY-MM): ";
        getline(cin, e.month);
        cout << "Enter category: ";
        getline(cin, e.category);
        cout << "Enter amount: ";
        cin >> e.amount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter description: ";
        getline(cin, e.note);

        expenses.push_back(e);
        saveExpenses();

        cout << "Expense added successfully! ID: " << e.id << "\n";
    }

    void viewExpenses() {
        loadExpenses();

        cout << "\nID\tMonth\t\tCategory\tAmount\n";
        for (auto e : expenses)
            cout << e.id << "\t" << e.month << "\t"
                 << e.category << "\t\t" << e.amount << "\n";
    }

    void editExpense() {
        loadExpenses();
        int id;
        cout << "Enter expense ID to edit: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (auto &e : expenses) {
            if (e.id == id) {
                cout << "Enter new month: ";
                getline(cin, e.month);
                cout << "Enter new category: ";
                getline(cin, e.category);
                cout << "Enter new amount: ";
                cin >> e.amount;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter new description: ";
                getline(cin, e.note);

                saveExpenses();
                cout << "Expense updated successfully!\n";
                return;
            }
        }
        cout << "Expense not found!\n";
    }

    void deleteExpense() {
        loadExpenses();
        int id;
        cout << "Enter expense ID to delete: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (auto it = expenses.begin(); it != expenses.end(); it++) {
            if (it->id == id) {
                expenses.erase(it);
                saveExpenses();
                cout << "Expense deleted successfully!\n";
                return;
            }
        }
        cout << "Expense not found!\n";
    }

    void setBudget() {
        string month;
        double budget;
        cout << "Enter month (YYYY-MM): ";
        getline(cin, month);
        cout << "Enter budget: ";
        cin >> budget;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        map<string, double> budgets;
        ifstream in("budget.txt");
        string m;
        double b;
        while (in >> m >> b)
            budgets[m] = b;
        in.close();

        budgets[month] = budget;

        ofstream out("budget.txt");
        for (auto x : budgets)
            out << x.first << " " << x.second << "\n";
        out.close();

        cout << "Budget saved successfully!\n";
    }

    void monthlyReport() {
        string month;
        cout << "Enter month (YYYY-MM): ";
        getline(cin, month);

        double income = 0, expense = 0, budget = 0;
        map<string, double> categories;

        ifstream in("income.txt");
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string m, source, amount;
            getline(ss, m, '|');
            getline(ss, source, '|');
            getline(ss, amount);
            if (m == month) income += stod(amount);
        }
        in.close();

        loadExpenses();
        for (auto e : expenses) {
            if (e.month == month) {
                expense += e.amount;
                categories[e.category] += e.amount;
            }
        }

        ifstream bf("budget.txt");
        string m;
        double b;
        while (bf >> m >> b)
            if (m == month) budget = b;
        bf.close();

        cout << "\n====== MONTHLY REPORT ======\n";
        cout << "Month: " << month << "\n";
        cout << "Total Income: Rs. " << income << "\n";
        cout << "Total Expenses: Rs. " << expense << "\n";
        cout << "Savings: Rs. " << income - expense << "\n";
        cout << "Budget: Rs. " << budget << "\n";

        cout << "\nCategory-wise Expenses:\n";
        for (auto x : categories)
            cout << x.first << ": Rs. " << x.second << "\n";

        if (budget > 0) {
            cout << "Budget Remaining: Rs. " << budget - expense << "\n";
            if (expense > budget)
                cout << "Warning: Budget exceeded!\n";
        }
        cout << "============================\n";
    }
};

int main() {
    ExpenseManager obj;
    int choice;

    do {
        cout << "\n===== PERSONAL EXPENSE MANAGEMENT =====\n";
        cout << "1. Record Income\n";
        cout << "2. Add Expense\n";
        cout << "3. View Expenses\n";
        cout << "4. Edit Expense\n";
        cout << "5. Delete Expense\n";
        cout << "6. Set Monthly Budget\n";
        cout << "7. Monthly Summary & Savings Report\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: obj.addIncome(); break;
            case 2: obj.addExpense(); break;
            case 3: obj.viewExpenses(); break;
            case 4: obj.editExpense(); break;
            case 5: obj.deleteExpense(); break;
            case 6: obj.setBudget(); break;
            case 7: obj.monthlyReport(); break;
            case 8: cout << "Thank you for using the system!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 8);

    return 0;
}
