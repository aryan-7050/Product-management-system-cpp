#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cctype> // For toupper

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

using namespace std;

// ==== Class Definitions ====

class Item {
public:
    string name;
    float price;
    int quantity;

    Item(string n, float p, int q) : name(n), price(p), quantity(q) {}
};

class Category {
public:
    string name;
    vector<Item> items;

    Category(string n, vector<Item> i) : name(n), items(i) {}
};

class PurchasedItem {
public:
    string name;
    int quantity;
    float price;

    PurchasedItem(string n, int q, float p) : name(n), quantity(q), price(p) {}
};

// ==== Utility Functions ====

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void welcomeMessage() {
    clearScreen();
    cout << "=============================================\n";
    cout << "         WELCOME TO OUR GENERAL STORE        \n";
    cout << "=============================================\n";
    cout << "Press Enter to continue...\n";
    cin.ignore();
    cin.get();
}

void displayItems(const vector<Category>& categories) {
    clearScreen();
    cout << "-------------------------------\n";
    cout << "\n---  GENERAL STORE  ---\n";
    cout << "-------------------------------\n";

    for (size_t i = 0; i < categories.size(); ++i) {
        cout << "\nCategory " << i + 1 << ": " << categories[i].name << "\n";
        cout << left << setw(4) << "No." << setw(20) << "Item Name" << setw(10) << "Price" << setw(10) << "Stock" << "\n";
        for (size_t j = 0; j < categories[i].items.size(); ++j) {
            cout << left << setw(4) << j + 1
                 << setw(20) << categories[i].items[j].name
                 << "Rs" << fixed << setprecision(2) << setw(8) << categories[i].items[j].price
                 << setw(10) << categories[i].items[j].quantity << "\n";
        }
    }
}

void generateFinalBill(const vector<PurchasedItem>& cart) {
    clearScreen();
    cout << "*************** FINAL BILL ***************\n";
    cout << left << setw(20) << "Item" << setw(10) << "Qty" << setw(10) << "Price" << setw(10) << "Total" << "\n";
    cout << "------------------------------------------\n";

    float grandTotal = 0;

    for (const auto& item : cart) {
        float total = item.price * item.quantity;
        cout << left << setw(20) << item.name
             << setw(10) << item.quantity
             << "Rs" << setw(8) << fixed << setprecision(2) << item.price
             << "Rs" << setw(8) << total << "\n";
        grandTotal += total;
    }

    cout << "------------------------------------------\n";
    cout << right << setw(40) << "GRAND TOTAL: Rs" << fixed << setprecision(2) << grandTotal << "\n";
    cout << "\n-- THANK YOU --\n";
    cout << "-- Visit Again --\n";
}

// ==== Main Function ====

int main() {
    vector<Category> categories = {
        Category("Fruits", {
            Item("Apple", 50.0, 20),
            Item("Banana", 10.0, 30),
            Item("Mango", 60.0, 15)
        }),
        Category("Clothes", {
            Item("Shirt", 499.0, 10),
            Item("Jeans", 999.0, 5)
        }),
        Category("Utensils", {
            Item("Plate", 100.0, 25),
            Item("Glass", 50.0, 40)
        }),
        Category("Grocery", {
            Item("Oil", 100.0, 20),
            Item("Rice", 45.0, 50),
            Item("Wheat", 30.0, 40)
        })
    };

    vector<PurchasedItem> cart;

    welcomeMessage();

    char continueShopping;
    do {
        displayItems(categories);

        int catChoice, itemChoice, quantity;
        cout << "\nEnter category number (1-" << categories.size() << "): ";
        cin >> catChoice;

        if (catChoice < 1 || catChoice > static_cast<int>(categories.size())) {
            cout << "Invalid category selection!\n";
            continue;
        }

        Category& selectedCat = categories[catChoice - 1];
        cout << "Enter item number in " << selectedCat.name << ": ";
        cin >> itemChoice;

        if (itemChoice < 1 || itemChoice > static_cast<int>(selectedCat.items.size())) {
            cout << "Invalid item selection!\n";
            continue;
        }

        Item& selectedItem = selectedCat.items[itemChoice - 1];
        cout << "Enter quantity: ";
        cin >> quantity;

        if (quantity <= 0) {
            cout << "Please enter a valid quantity.\n";
            continue;
        }

        if (quantity <= selectedItem.quantity) {
            selectedItem.quantity -= quantity;
            cart.emplace_back(selectedItem.name, quantity, selectedItem.price);
            cout << selectedItem.name << " added to cart.\n";
        } else {
            cout << "Insufficient stock!\n";
        }

        cout << "\nDo you want to add more items? (Y/N): ";
        cin >> continueShopping;
        continueShopping = toupper(continueShopping);

    } while (continueShopping == 'Y');

    // Ask before generating bill
    char generate;
    cout << "\n Do you want to generate the final bill? (Y/N): ";
    cin >> generate;

    if (toupper(generate) == 'Y') {
        generateFinalBill(cart);
    } else {
        cout << "\nThank you for visiting Patil General Store!\n";
    }

    return 0;
}