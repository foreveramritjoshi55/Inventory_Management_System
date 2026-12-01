/*
    Project: ManuTrack
    Version: 1.0
    Language: C++17

    Description:
    A manufacturing inventory management system
    for managing up to 1,000 different products.

    Author: Amrit Joshi
*/

// Include libraries required for the program
#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

constexpr int MAX_PRODUCTS = 1000;
bool inputEnded = false;

struct Product {
    int id{};
    string name;
    string category;
    int quantity{};
    double unitPrice{};
};

// Read and validate an integer in the requested range.
int readInteger(const string& prompt, int minimum, int maximum) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            inputEnded = true;
            return minimum;
        }
        istringstream input(line);
        int value;
        char extra;
        if ((input >> value) && !(input >> extra) && value >= minimum && value <= maximum) {
            return value;
        }

        cout << "Invalid input. Enter a whole number from " << minimum
             << " to " << maximum << ".\n";
    }
}

// Read a non-empty line of text, allowing spaces in product names/categories.
string readText(const string& prompt) {
    while (true) {
        cout << prompt;
        string value;
        if (!getline(cin, value)) {
            inputEnded = true;
            return "";
        }
        if (value.find_first_not_of(" \t\r\n") != string::npos) return value;
        cout << "This field cannot be empty. Please try again.\n";
    }
}

// Read a finite, non-negative unit price.
double readPrice(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            inputEnded = true;
            return 0.0;
        }
        istringstream input(line);
        double value;
        char extra;
        if ((input >> value) && !(input >> extra) && isfinite(value) && value >= 0.0) {
            return value;
        }

        cout << "Invalid input. Enter a non-negative price.\n";
    }
}

// Main function: Program execution begins here
int main() {
    // Display the program title
    cout << "===== MANUTRACK V1.0 =====\n";
    cout << "Manufacturing Inventory Management\n\n";

    // Product variables will be declared here
    array<Product, MAX_PRODUCTS> products{};
    const int productCount = readInteger("How many products (1-1000)? ", 1, MAX_PRODUCTS);
    if (inputEnded) {
        cout << "\nInput ended. No inventory report was created.\n";
        return 0;
    }

    // Receive product information from the user
    for (int i = 0; i < productCount; ++i) {
        Product& product = products[i];
        cout << "\nProduct " << (i + 1) << " of " << productCount << "\n";

        while (true) {
            product.id = readInteger("Product ID (positive whole number): ", 1,
                                     numeric_limits<int>::max());
            if (inputEnded) {
                cout << "\nInput ended. No inventory report was created.\n";
                return 0;
            }
            bool duplicateId = false;
            for (int previous = 0; previous < i; ++previous) {
                if (products[previous].id == product.id) {
                    duplicateId = true;
                    break;
                }
            }
            if (!duplicateId) break;
            cout << "That product ID is already in use. Enter a unique ID.\n";
        }

        product.name = readText("Product name: ");
        if (inputEnded) {
            cout << "\nInput ended. No inventory report was created.\n";
            return 0;
        }

        product.category = readText("Category: ");
        if (inputEnded) {
            cout << "\nInput ended. No inventory report was created.\n";
            return 0;
        }

        product.quantity = readInteger("Quantity in stock (0 or more): ", 0,
                                       numeric_limits<int>::max());
        if (inputEnded) {
            cout << "\nInput ended. No inventory report was created.\n";
            return 0;
        }

        product.unitPrice = readPrice("Unit price ($): ");
        if (inputEnded) {
            cout << "\nInput ended. No inventory report was created.\n";
            return 0;
        }
    }

    // Validate product information: input helpers enforce valid values as entered.

    // Calculate the total product value
    double totalInventoryValue = 0.0;
    for (int i = 0; i < productCount; ++i) {
        totalInventoryValue += products[i].quantity * products[i].unitPrice;
    }

    // Display product information
    cout << "\n===== INVENTORY REPORT =====\n";
    size_t nameWidth = string("Product").size();
    size_t categoryWidth = string("Category").size();
    for (int i = 0; i < productCount; ++i) {
        nameWidth = max(nameWidth, products[i].name.size());
        categoryWidth = max(categoryWidth, products[i].category.size());
    }
    nameWidth += 2;
    categoryWidth += 2;

    cout << left << setw(10) << "ID" << setw(static_cast<int>(nameWidth)) << "Product"
         << setw(static_cast<int>(categoryWidth)) << "Category" << right << setw(10) << "Quantity"
         << setw(16) << "Unit Price" << setw(18) << "Stock Value" << '\n';
    const size_t reportWidth = 54 + nameWidth + categoryWidth;
    cout << string(reportWidth, '-') << '\n';

    for (int i = 0; i < productCount; ++i) {
        const Product& product = products[i];
        const double productValue = product.quantity * product.unitPrice;
        cout << left << setw(10) << product.id
             << setw(static_cast<int>(nameWidth)) << product.name
             << setw(static_cast<int>(categoryWidth)) << product.category
             << right << setw(10) << product.quantity
             << " $" << setw(14) << fixed << setprecision(2) << product.unitPrice
             << " $" << setw(16) << productValue << '\n';
    }

    cout << string(reportWidth, '-') << '\n';
    cout << "Products recorded: " << productCount << " / " << MAX_PRODUCTS << '\n';
    cout << "Total inventory value: $" << fixed << setprecision(2)
         << totalInventoryValue << '\n';

    // End the program successfully
    return 0;
}
