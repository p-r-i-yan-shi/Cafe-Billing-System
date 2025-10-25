#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

class MenuItem {
public:
    int code;
    string name;
    float price;

    MenuItem(int c = 0, string n = "", float p = 0.0) {
        code = c;
        name = n;
        price = p;
    }

    void display() const {
        cout << left << setw(10) << code << setw(20) << name << "₹" << price << endl;
    }
};

class Cafe {
    vector<MenuItem> menu;

public:
    Cafe() {
        // Preloaded menu items
        menu.push_back(MenuItem(1, "Rajma Rice", 50));
        menu.push_back(MenuItem(2, "Pizza", 150));
        menu.push_back(MenuItem(3, "Fries", 60));
        menu.push_back(MenuItem(4, "Cheese Sandwich", 80));
        menu.push_back(MenuItem(5, "Cheese Pasta", 100));
        menu.push_back(MenuItem(6, "Ice tea", 50));
    }

    void showMenu() {
        cout << "\n------ Café Menu ------\n";
        cout << left << setw(10) << "Code" << setw(20) << "Item" << "Price\n";
        cout << "-----------------------------\n";
        for (auto &item : menu)
            item.display();
    }

    float takeOrder() {
        int code, qty;
        char ch;
        float total = 0;
        vector<pair<MenuItem, int>> orders;

        do {
            showMenu();
            cout << "\nEnter item code: ";
            cin >> code;
            cout << "Enter quantity: ";
            cin >> qty;

            bool found = false;
            for (auto &item : menu) {
                if (item.code == code) {
                    orders.push_back({item, qty});
                    total += item.price * qty;
                    found = true;
                    break;
                }
            }

            if (!found) cout << "Invalid item code!\n";

            cout << "\nAdd more items? (y/n): ";
            cin >> ch;
        } while (ch == 'y' || ch == 'Y');

        generateBill(orders, total);
        return total;
    }

    void generateBill(vector<pair<MenuItem, int>> &orders, float total) {
        float gst = total * 0.05;
        float finalAmount = total + gst;

        cout << "\n----------- Café Bill -----------\n";
        cout << left << setw(20) << "Item" << setw(10) << "Qty" << setw(10) << "Total\n";
        cout << "---------------------------------\n";
        for (auto &o : orders)
            cout << setw(20) << o.first.name << setw(10) << o.second << setw(10) << o.first.price * o.second << endl;

        cout << "\nSubtotal: ₹" << total;
        cout << "\nGST (5%): ₹" << gst;
        cout << "\nTotal Amount: ₹" << finalAmount;
        cout << "\n---------------------------------\n";
        cout << "Thank you! Visit Again ☕\n";
    }
};

int main() {
    Cafe cafe;
    int choice;

    cout << "===== Café Billing System =====\n";
    do {
        cout << "\n1. Show Menu\n2. Take Order\n3. Exit\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cafe.showMenu();
            break;
        case 2:
            cafe.takeOrder();
            break;
        case 3:
            cout << "\nExiting... Have a nice day ☀️\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 3);

    return 0;
}
