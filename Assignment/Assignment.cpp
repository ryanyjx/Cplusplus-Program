#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const double TAX_RATE = 0.06;
const double SERVICE_CHARGE = 0.05;
const int PRODUCT_COUNT = 10;
const int MAX_ORDERS = 20;
const int MAX_REVIEWS = 50;

string categories[PRODUCT_COUNT] = {
    "Smartphone", "Smartphone", "Laptop", "Laptop", "Tablet",
    "Tablet", "Accessory", "Accessory", "Accessory", "Accessory"
};

string productNames[PRODUCT_COUNT] = {
    "iPhone 15", "Samsung Galaxy S23", "MacBook Air", "Dell XPS 13",
    "iPad Pro", "Samsung Galaxy Tab", "Wireless Earbuds", "Smartwatch",
    "Portable Charger", "Mechanical Keyboard"
};

double prices[PRODUCT_COUNT] = {
    4999.00, 3899.00, 5299.00, 4799.00,
    3299.00, 2599.00, 499.00, 1299.00,
    199.00, 399.00
};

int orderIndex[MAX_ORDERS];
int orderQty[MAX_ORDERS];
double orderSubtotal[MAX_ORDERS];
int orderCount = 0;

string reviewerName[MAX_REVIEWS];
int reviewerRating[MAX_REVIEWS];
string reviewerComment[MAX_REVIEWS];
int reviewCount = 0;

double dailySales = 0.0;

void showCatalogue() {
    cout << "\n===== PRODUCT CATALOGUE =====\n";
    for (int i = 0; i < PRODUCT_COUNT; i++) {
        cout << i + 1 << ". [" << categories[i] << "] " << productNames[i]
            << " - RM " << fixed << setprecision(2) << prices[i] << endl;
    }
}

// Apply promotion RYAN
double applyPromotion(double subtotal) {
    if (subtotal > 5000) {
        cout << "Promotion applied! 10% discount given.\n";
        return subtotal * 0.10;
    }
    return 0.0;
}

// Add customer review 
void addReview() {
    char ans;
    do {
        cout << "\nWould you like to leave a review? (Y/N): ";
        cin >> ans;
        ans = toupper(ans);
        if (ans != 'Y' && ans != 'N') {
            cout << "Invalid input! Please enter Y or N.\n";
        }
    } while (ans != 'Y' && ans != 'N');

    if (ans == 'Y') {
        if (reviewCount < MAX_REVIEWS) {
            cout << "Enter your name: ";
            cin.ignore();
            getline(cin, reviewerName[reviewCount]);

            int rating;
            while (true) {
                cout << "Enter rating (1-5): ";
                cin >> rating;
                if (cin.fail() || rating < 1 || rating > 5) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid rating! Please enter a number between 1 and 5.\n";
                }
                else {
                    reviewerRating[reviewCount] = rating;
                    break;
                }
            }

            cin.ignore();
            cout << "Enter your comment: ";
            getline(cin, reviewerComment[reviewCount]);
            reviewCount++;
            cout << "Thank you! Your review has been recorded.\n";
        }
        else {
            cout << "Review limit reached!\n";
        }
    }
}

// Show all reviews RYAN
void showReviews() {
    cout << "\n===== CUSTOMER REVIEWS =====\n";
    if (reviewCount == 0) {
        cout << "No reviews yet.\n";
        return;
    }
    for (int i = 0; i < reviewCount; i++) {
        cout << i + 1 << ". " << reviewerName[i]
            << " (Rating: " << reviewerRating[i] << "/5)\n"
            << "   \"" << reviewerComment[i] << "\"\n";
    }
}

// Process payment CHEE KEAN
void processPayment(double total) {
    char method;
    double paid;

    // Validate payment method
    do {
        cout << "\nSelect payment method (E= E-Wallet, C=Credit Card): ";
        cin >> method;
        method = toupper(method);
        if (method != 'E' && method != 'C') {
            cout << "Invalid payment method! Please choose E or C.\n";
        }
    } while (method != 'E' && method != 'C');

    // Validate payment amount
    while (true) {
        cout << "Enter amount paid: RM ";
        cin >> paid;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a numeric value.\n";
        }
        else if (paid < total) {
            cout << "Insufficient payment! Please try again.\n";
        }
        else {
            break;
        }
    }

    double change = paid - total;

    // Print receipt CHEE KEAN
    cout << "\n========= RECEIPT =========\n";
    cout << "Payment Method: " << method << endl;
    cout << "Total Paid: RM " << fixed << setprecision(2) << paid << endl;
    cout << "Change: RM " << fixed << setprecision(2) << change << endl;
    cout << "===========================\n";
}

// Print invoice CHEE KEAN
void printInvoice() {
    cout << "\n========= INVOICE =========\n";
    double subtotal = 0.0;

    for (int i = 0; i < orderCount; i++) {
        int idx = orderIndex[i];
        cout << i + 1 << ". " << productNames[idx] << " ("
            << orderQty[i] << " x RM"
            << fixed << setprecision(2) << prices[idx]
            << ") = RM " << orderSubtotal[i] << endl;
        subtotal += orderSubtotal[i];
    }

    double discount = applyPromotion(subtotal);
    double service = subtotal * SERVICE_CHARGE;
    double tax = subtotal * TAX_RATE;
    double total = subtotal - discount + service + tax;

    cout << "---------------------------\n";
    cout << "Subtotal: RM " << subtotal << endl;
    if (discount > 0)
        cout << "Promotion Discount: -RM " << discount << endl;
    cout << "Service Charge (5%): RM " << service << endl;
    cout << "Tax (6%): RM " << tax << endl;
    cout << "TOTAL: RM " << total << endl;

    processPayment(total);
    dailySales += total;
    addReview();
}

// Daily sales report CHEE KEAN
void dailyReport() {
    cout << "\n===== DAILY SALES REPORT =====\n";
    cout << "Total Sales Today: RM " << fixed << setprecision(2) << dailySales << endl;
}

// Take order
void takeOrder() {
    char more;
    orderCount = 0;

    do {
        showCatalogue();
        int item, qty;

        // Validate item input
        while (true) {
            cout << "Enter item number (1-" << PRODUCT_COUNT << "): ";
            cin >> item;
            if (cin.fail() || item < 1 || item > PRODUCT_COUNT) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid item! Please enter a number between 1 and " << PRODUCT_COUNT << ".\n";
            }
            else break;
        }

        // Validate quantity input
        while (true) {
            cout << "Enter quantity: ";
            cin >> qty;
            if (cin.fail() || qty <= 0) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid quantity! Must be a positive number.\n";
            }
            else break;
        }

        orderIndex[orderCount] = item - 1;
        orderQty[orderCount] = qty;
        orderSubtotal[orderCount] = qty * prices[item - 1];
        orderCount++;

        if (orderCount < MAX_ORDERS) {
            do {
                cout << "Add more items? (Y/N): ";
                cin >> more;
                more = toupper(more);
                if (more != 'Y' && more != 'N') {
                    cout << "Invalid choice! Please enter Y or N.\n";
                }
            } while (more != 'Y' && more != 'N');
        }
        else {
            more = 'N';
        }

    } while (more == 'Y' && orderCount < MAX_ORDERS);

    if (orderCount > 0) {
        printInvoice();
    }
    else {
        cout << "No items ordered.\n";
    }
}

// Main menu
void mainMenu() {//WEILI
    int choice;
    do {
        cout << "\n===== MAIN MENU =====\n";
        cout << "1. Order Entry\n";
        cout << "2. Daily Report\n";
        cout << "3. Show Customer Reviews\n";
        cout << "4. Exit\n";

        while (true) {
            cout << "Enter choice: ";
            cin >> choice;
            if (cin.fail() || choice < 1 || choice > 4) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid choice! Please enter a number between 1 and 4.\n";
            }
            else break;
        }

        switch (choice) {
        case 1: takeOrder(); break;
        case 2: dailyReport(); break;
        case 3: showReviews(); break;
        case 4: cout << "Thank you for Visiting NINJAZ GADGETS!\n"; break;
        }
    } while (choice != 4);
}

int main() {//WEI LI
    cout << setw(87) << "NN    NN  .  GGGGGGGG " << endl;
    cout << setw(87) << "NNN   NN  .  GG       " << endl;
    cout << setw(87) << "NNNN  NN  .  GG       " << endl;
    cout << setw(87) << "NNNNN NN  .  GG GGGGG " << endl;
    cout << setw(87) << "NN NNNNN  .  GG     G " << endl;
    cout << setw(87) << "NN  NNNN  .  GG     G " << endl;
    cout << setw(87) << "NN   NNN  .  GG     G " << endl;
    cout << setw(87) << "NN    NN  .  GGGGGGGG " << endl << endl;
    cout << setw(94) << "================================= \n";
    cout << setw(94) << "   WELCOME TO NINJAZ GADGETS     \n";
    cout << setw(94) << "=================================\n\n";
    mainMenu();
    return 0;
}