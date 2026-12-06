
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>

using namespace std;

struct Component {
    int id;
    string name;
    string category;
    int quantity;
    double price;
};

vector<Component> components;

// Save component records to file
void saveData() {
    ofstream file("components.txt");

    for (const auto &c : components) {
        file << c.id << "|"
             << c.name << "|"
             << c.category << "|"
             << c.quantity << "|"
             << c.price << endl;
    }

    file.close();
}

// Load saved records from file
void loadData() {
    ifstream file("components.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string id, name, category, quantity, price;

        if (getline(ss, id, '|') &&
            getline(ss, name, '|') &&
            getline(ss, category, '|') &&
            getline(ss, quantity, '|') &&
            getline(ss, price)) {

            try {
                Component c;
                c.id = stoi(id);
                c.name = name;
                c.category = category;
                c.quantity = stoi(quantity);
                c.price = stod(price);

                components.push_back(c);
            }
            catch (...) {
                // Skip invalid records
            }
        }
    }

    file.close();
}

// Find component by ID
int findComponent(int id) {
    for (int i = 0; i < (int)components.size(); i++) {
        if (components[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Add new component
void addComponent() {
    Component c;

    cout << "\nEnter Component ID: ";
    cin >> c.id;

    if (findComponent(c.id) != -1) {
        cout << "This ID already exists!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Component Name: ";
    getline(cin, c.name);

    cout << "Enter Category: ";
    getline(cin, c.category);

    cout << "Enter Quantity: ";
    cin >> c.quantity;

    cout << "Enter Price per Unit: ";
    cin >> c.price;

    if (c.name.empty() || c.category.empty() ||
        c.quantity < 0 || c.price < 0) {
        cout << "Invalid component details!\n";
        return;
    }

    components.push_back(c);
    saveData();

    cout << "\nComponent added successfully!\n";
}

// Display all components
void displayComponents() {
    if (components.empty()) {
        cout << "\nNo components available.\n";
        return;
    }

    cout << "\n========== COMPONENT INVENTORY ==========\n";

    for (const auto &c : components) {
        cout << "\nID: " << c.id;
        cout << "\nName: " << c.name;
        cout << "\nCategory: " << c.category;
        cout << "\nQuantity: " << c.quantity;
        cout << "\nPrice: Rs. " << c.price;
        cout << "\n-----------------------------------------";
    }
    cout << endl;
}

// Search component
void searchComponent() {
    int id;

    cout << "\nEnter Component ID to search: ";
    cin >> id;

    int index = findComponent(id);

    if (index == -1) {
        cout << "\nComponent not found!\n";
        return;
    }

    Component c = components[index];

    cout << "\nComponent Found!";
    cout << "\nName: " << c.name;
    cout << "\nCategory: " << c.category;
    cout << "\nQuantity: " << c.quantity;
    cout << "\nPrice: Rs. " << c.price << endl;
}

// Update component quantity
void updateComponent() {
    int id, newQuantity;

    cout << "\nEnter Component ID: ";
    cin >> id;

    int index = findComponent(id);

    if (index == -1) {
        cout << "\nComponent not found!\n";
        return;
    }

    cout << "Current Quantity: "
         << components[index].quantity << endl;

    cout << "Enter New Quantity: ";
    cin >> newQuantity;

    if (newQuantity < 0) {
        cout << "Invalid quantity!\n";
        return;
    }

    components[index].quantity = newQuantity;
    saveData();

    cout << "\nQuantity updated successfully!\n";
}

// Delete component
void deleteComponent() {
    int id;

    cout << "\nEnter Component ID to delete: ";
    cin >> id;

    int index = findComponent(id);

    if (index == -1) {
        cout << "\nComponent not found!\n";
        return;
    }

    components.erase(components.begin() + index);
    saveData();

    cout << "\nComponent deleted successfully!\n";
}

// Main program
int main() {
    loadData();

    int choice;

    do {
        cout << "\n\n========================================";
        cout << "\n ELECTRONIC COMPONENT INVENTORY SYSTEM";
        cout << "\n========================================";
        cout << "\n1. Add Component";
        cout << "\n2. Display Components";
        cout << "\n3. Search Component";
        cout << "\n4. Update Quantity";
        cout << "\n5. Delete Component";
        cout << "\n6. Exit";
        cout << "\n========================================";
        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cout << "\nInvalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addComponent();
                break;

            case 2:
                displayComponents();
                break;

            case 3:
                searchComponent();
                break;

            case 4:
                updateComponent();
                break;

            case 5:
                deleteComponent();
                break;

            case 6:
                saveData();
                cout << "\nThank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
