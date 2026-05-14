#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;


// =============================================================
//  PRODUCT CLASS — Omar Ali Hassan + Basel Osama Mohamed
// =============================================================
class Product {
public:
    int    id;
    string name;
    double price;
    int    quantity;
    int    minStock;

    Product(int id, string name, double price, int quantity, int minStock)
        : id(id), name(name), price(price), quantity(quantity), minStock(minStock) {}

    string getName()     { return name; }
    int    getQuantity() { return quantity; }

    // Basel Osama Mohamed
    void updateQuantity(int amount) {
        quantity += amount;
        if (quantity < 0) quantity = 0;
    }

    // Omar Ali Hassan
    void display() {
        cout << id << "\t" << name << "\t" << price << "\t" << quantity << endl;
    }
};


// =============================================================
//  INVENTORYMANAGER CLASS — Omar Ali Hassan + Basel Osama Mohamed
// =============================================================
class InventoryManager {
public:
    vector<Product> products;
    int nextId = 1;

    // Omar Ali Hassan
    void addProduct(string newName, double newPrice, int newQuantity, int newMinStock = 5) {
        products.push_back(Product(nextId++, newName, newPrice, newQuantity, newMinStock));
        cout << "Added! ID = " << (nextId - 1) << endl;
    }

    // Omar Ali Hassan
    void removeProduct(int targetId) {
        for (int i = 0; i < (int)products.size(); i++) {
            if (products[i].id == targetId) {
                products.erase(products.begin() + i);
                cout << "Deleted.\n";
                return;
            }
        }
        cout << "ID not found!\n";
    }

    // Omar Ali Hassan
    void searchProduct(string targetName) {
        bool found = false;
        for (int i = 0; i < (int)products.size(); i++) {
            if (products[i].name == targetName) {
                cout << "Found it:\n";
                cout << "ID\tName\tPrice\tQty\n";
                cout << "---------------------------\n";
                products[i].display();
                found = true;
                break;
            }
        }
        if (!found) cout << "Not found.\n";
    }

    // Omar Ali Hassan
    void displayAll() {
        if (products.empty()) { cout << "Empty!\n"; return; }
        cout << "ID\tName\tPrice\tQty\n";
        cout << "---------------------------\n";
        for (int i = 0; i < (int)products.size(); i++)
            products[i].display();
    }

    // Basel Osama Mohamed
    Product* findById(int id) {
        for (Product& p : products)
            if (p.id == id) return &p;
        return nullptr;
    }
};


// =============================================================
//  ADMINMANAGER CLASS — Mahmoud Saad Elfiky
// =============================================================
class AdminManager {
private:
    string filename = "admins.txt";

public:

    // Mahmoud Saad Elfiky
    bool usernameExists(string username) {
        ifstream file(filename);
        string u, p;
        while (file >> u >> p)
            if (u == username) return true;
        return false;
    }

    // Mahmoud Saad Elfiky
    bool registerAdmin(string username, string password) {
        if (usernameExists(username)) {
            cout << "Username already exists!\n";
            return false;
        }
        ofstream file(filename, ios::app);
        file << username << " " << password << endl;
        cout << "Admin registered successfully!\n";
        return true;
    }

    // Mahmoud Saad Elfiky
    bool login(string username, string password) {
        ifstream file(filename);
        string u, p;
        while (file >> u >> p) {
            if (u == username && p == password) {
                cout << "Login successful!\n";
                return true;
            }
        }
        cout << "Invalid username or password!\n";
        return false;
    }

    // Mahmoud Saad Elfiky
    void checkStockAlerts(vector<Product>& products) {
        cout << "\n========== STOCK ALERTS ==========\n";
        bool found = false;
        for (Product& p : products) {
            if (p.getQuantity() < p.minStock) {
                cout << "  [!] Low stock: " << p.getName()
                     << " (Quantity: " << p.getQuantity() << ")\n";
                found = true;
            }
        }
        if (!found) cout << "  All products are sufficiently stocked.\n";
        cout << "==================================\n";
    }

    // Mahmoud Saad Elfiky
    void autoRestock(vector<Product>& products) {
        cout << "\n========== AUTO RESTOCK ==========\n";
        bool any = false;
        for (Product& p : products) {
            if (p.getQuantity() < p.minStock) {
                int needed = (p.minStock * 2) - p.getQuantity();
                p.updateQuantity(needed);
                cout << "  Restocked: " << p.getName()
                     << " to " << p.getQuantity() << " units\n";
                any = true;
            }
        }
        if (!any) cout << "  No restocking needed.\n";
        cout << "==================================\n";
    }
};


// =============================================================
//  UI CLASS — Adham Mostafa Abdelwahed + Basel Osama Mohamed
// =============================================================
class UI {
private:
    InventoryManager& inv;
    AdminManager&     adm;
    bool loggedIn = false;

    // Adham Mostafa Abdelwahed
    void printHeader(const string& title) {
        cout << "\n" << string(52, '=') << "\n";
        cout << "   Inventory & Warehouse Management System\n";
        cout << "   " << title << "\n";
        cout << string(52, '=') << "\n\n";
    }

    // Basel Osama Mohamed
    void printMessage(string msg) {
        cout << "\n>> " << msg << "\n";
    }

    // Basel Osama Mohamed
    string getInput(string prompt) {
        cout << "  " << prompt;
        string s;
        getline(cin, s);
        return s;
    }

    // Basel Osama Mohamed
    int getIntInput(string prompt) {
        cout << "  " << prompt;
        int n;
        while (!(cin >> n)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  [!] Invalid input. Enter a whole number: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return n;
    }

    // Basel Osama Mohamed
    double getDoubleInput(string prompt) {
        cout << "  " << prompt;
        double n;
        while (!(cin >> n)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  [!] Invalid input. Enter a decimal number: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return n;
    }

public:
    UI(InventoryManager& i, AdminManager& a) : inv(i), adm(a) {}

    // Adham Mostafa Abdelwahed
    void showLoginMenu() {
        printHeader("-- Login --");
        string username = getInput("Username : ");
        string password = getInput("Password : ");
        loggedIn = adm.login(username, password);
    }

    // Adham Mostafa Abdelwahed
    void showRegisterMenu() {
        printHeader("-- Register New Admin --");
        string username = getInput("New Username : ");
        string password = getInput("New Password : ");
        adm.registerAdmin(username, password);
    }

    // Adham Mostafa Abdelwahed
    void showInventoryMenu() {
        int choice;
        do {
            printHeader("-- Inventory Menu --");
            cout << "  [1] Add Product\n";
            cout << "  [2] Remove Product\n";
            cout << "  [3] Search Product\n";
            cout << "  [4] View All Products\n";
            cout << "  [5] Check Stock Alerts\n";
            cout << "  [6] Auto Restock\n";
            cout << "  [0] Logout\n\n";
            choice = getIntInput("Select option: ");

            switch (choice) {
                case 1: {
                    string name  = getInput("Product Name  : ");
                    double price = getDoubleInput("Price         : ");
                    int    qty   = getIntInput("Quantity      : ");
                    int    min   = getIntInput("Min Stock     : ");
                    inv.addProduct(name, price, qty, min);
                    break;
                }
                case 2: {
                    int id = getIntInput("Product ID to remove: ");
                    inv.removeProduct(id);
                    break;
                }
                case 3: {
                    string name = getInput("Product name to search: ");
                    inv.searchProduct(name);
                    break;
                }
                case 4: inv.displayAll();                    break;
                case 5: adm.checkStockAlerts(inv.products); break;
                case 6: adm.autoRestock(inv.products);      break;
                case 0:
                    loggedIn = false;
                    printMessage("Logged out successfully.");
                    break;
                default:
                    printMessage("Invalid option. Try again.");
            }

            if (choice != 0) {
                cout << "\n  Press ENTER to continue...";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

        } while (choice != 0);
    }

    // Adham Mostafa Abdelwahed
    void showMainMenu() {
        int choice;
        do {
            printHeader("-- Main Menu --");
            cout << "  [1] Login\n";
            cout << "  [2] Register\n";
            cout << "  [0] Exit\n\n";
            choice = getIntInput("Select option: ");

            switch (choice) {
                case 1:
                    showLoginMenu();
                    if (loggedIn) showInventoryMenu();
                    break;
                case 2:
                    showRegisterMenu();
                    break;
                case 0:
                    printMessage("Goodbye!");
                    break;
                default:
                    printMessage("Invalid option. Try again.");
            }
        } while (choice != 0);
    }
};

int main() {
    InventoryManager inv;
    AdminManager     adm;
    UI               ui(inv, adm);

    ui.showMainMenu();

    return 0;
}
