/* Coding adapted from Eska Rasid's version, recreated and tested by myself, Long Pham.
Vending Machine coding programmed in C++ using Object-Oriented Programming (OOP) and arrays after 35th version. 
Self learning sources: sololearn.com (certificate gained), w3schools (C++ section), YouTube C++ tutorials, Cplusplus.com forum.*/

// Standard input/output stream library: lets me use cout and cin.
#include <iostream>

// Input/output manipulator library: I use this for the numbers in my prices, always show 2 decimal places (like £0.99).
#include <iomanip>

// String library: gives me the string data type and functions, so I can easily handle text input, display messages and item names.
#include <string>

// String stream library: lets me convert user input from text to numbers (stops the programme crashing if user types words), 
// error message will be displayed.
#include <sstream>

// Vector library: allows dynamic arrays to handle multiple items in one list.
#include <vector>

// If running on Windows, this library lets me call system commands (like changing console encoding for correct £ symbols).
#ifdef _WIN32
#include <cstdlib>
#endif
/* Global scope area of the coding, because these variables are declared outside of any function, as it is away from main() function.*/
// Class function, each vending machine item is an object of class Item, storing item name, price, stock quantity and basket quantity.
// Using O.O.P principles, I group related data and functions together in a single class, making it easier to manage items in programs coding.
class Item {
private:
    std::string name;   // Variable for item name (Set to private to protect data integrity).
    double price;       // Variable for item price (Set to private to protect data integrity).
    int stock;          // Variable for stock quantity available  (Set to private to protect data integrity).
    int basketQty;      // Variable for how many the customers basket item/s (Set to private to protect data integrity).

public: /*Using public to allow access to name, price, stock and basketQuantity from other parts of the 
          coding when called upon.  Constructor to create each item with name, price, and stock checks.*/
    Item(std::string n, double p, int s)
        : name(n), price(p), stock(s), basketQty(0) {}

    // Getter methods used for safe read-only access for public, due to having changed class to private.
    std::string getName() const { return name; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }
    int getBasketQty() const { return basketQty; }

    // Boolean function to add items to basket with stock check if stock is true OR false.
    bool addToBasket(int quantity) {
        if (quantity <= 0 || quantity > stock) return false;
        stock -= quantity;
        basketQty += quantity;
        return true;
    }

    // Boolean function to return items from basket back to stock.
    bool returnFromBasket(int quantity) {
        if (quantity <= 0 || quantity > basketQty) return false;
        stock += quantity;
        basketQty -= quantity;
        return true;
    }

    // Using double data type to calculate total cost of item/s in basket.
    double totalCost() const {
        return basketQty * price;
    }

    // Reset basket after payment.
    void resetBasket() {
        basketQty = 0;
    }
}; // End of Item class.

// Using void function, as it does not return a value, just to display the menu on screen.
void displayMenu(const std::vector<Item>& items) {
    std::cout << "\n ____________Long's Vending Machine____________\n";
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << "|" << (i + 1) << ") " << std::setw(22) << std::left << items[i].getName()
                  << " £" << std::fixed << std::setprecision(2) << items[i].getPrice()
                  << " (Stock: " << items[i].getStock() << ")    |\n";
    }
    std::cout << "| 9)_____________ EXIT                          |\n";
    std::cout << "|10)_____________ PAYMENT (card or cash)        |\n";
    std::cout << "|11)_____________ RETURN ITEM/S                 |\n";
    std::cout << "|___________________15/09/2025__________________\n";
}

// Using data type double for Basket summary and discount.
double printBasketSummary(const std::vector<Item>& items) {
    double total = 0.0;
    std::cout << "\n--- Basket Item Summary ---\n";
    for (const auto& item : items) {
        if (item.getBasketQty() > 0) {
            std::cout << item.getBasketQty() << " x " << item.getName() << " - £"
                      << std::fixed << std::setprecision(2) << item.totalCost() << "\n";
            total += item.totalCost();
        }
    }
    // Calculation to offer discount for all purchases equal to £15 or more.
    if (total >= 15.0) {
        double discount = total * 0.07; // 7% discount.
        std::cout << "Discount (7%): - £" << discount << "\n";
        total -= discount;
    }
    std::cout << "----------------------\nPlease pay Total: £" << std::fixed << std::setprecision(2) << total << "\n";
    return total;
} // End of printBasketSummary function.

// Simulates an actual Cash payment transaction.
double handleCashPayment(double total) {
    double inserted = 0.0;
    while (inserted < total) {
        std::cout << "Please insert money (£): ";
        std::string input;
        std::getline(std::cin, input);
        double amt = 0;
        std::stringstream(input) >> amt;
        if (amt <= 0) {
            std::cout << "Invalid amount. Try again.\n";
            continue;
        }
        inserted += amt;
        if (inserted < total) {
            std::cout << "Outstanding sum. You still owe: £" << std::fixed << std::setprecision(2) << (total - inserted) << "\n";
        }
    }
    return inserted;
} // End of handleCashPayment function.

// Simulates an actual card payment transaction.
void handleCardPayment(double total) {
    std::cout << "Processing card payment of £" << std::fixed << std::setprecision(2) << total << "...\n";
    std::cout << "Card payment approved! Thank you for using Long's Vending Machine.\n";
} // End of handleCardPayment function.

// Dispense/Display item/s purchased.
void dispenseItems(std::vector<Item>& items, double change) {
    std::cout << "\nDispensing Items:\n";
    for (auto& item : items) {
        if (item.getBasketQty() > 0) {
            std::cout << item.getBasketQty() << " x " << item.getName() << "\n";
            item.resetBasket();
        }
    }
    // If change is greater than zero, display the figure.
    if (change > 0)
        std::cout << "Your change: £" << std::fixed << std::setprecision(2) << change << "\n";
    std::cout << "Thank you for your purchase!\n";
} // End of dispenseItems function.

// Main function of the program when executed.
int main() {
#ifdef _WIN32
    system("chcp 65001");
#endif

// Initialising items using vector constructor to create item lists in the menu, including prices and stock quantities.
    std::vector<Item> items = {
        Item("Water", 0.99, 35),
        Item("Cookies (3 in pack)", 1.50, 10),
        Item("Crisps", 0.75, 50),
        Item("Chocolate (3 in pack)", 0.80, 15),
        Item("Coca-Cola can", 1.05, 45),
        Item("Coffee (black)", 2.00, 20),
        Item("Coffee with milk", 2.45, 20),
        Item("Coffee milk & sugar", 2.75, 20)
    }; // End of items vector initialisation.

    std::string input;
    int choice = 0;  // Local scope variable defined in main() function, which can only be used in main().

    // While loop is used, because of not knowing how many times user wants to purchase from the vending machine or just exit program.
    while (true) {
        displayMenu(items);
        std::cout << "Choose a number from the menu: ";
        std::getline(std::cin, input);
        std::stringstream(input) >> choice;

        // Exit program.
        if (choice == 9) break;

        // Nested if statement for payment options.  An if statement within an if statement.
        if (choice == 10) {
            double total = printBasketSummary(items);
            if (total == 0) {
                std::cout << "Basket is empty.\n";
                continue;
            }
            std::cout << "\nPay with:\n1. Cash\n2. Card\nChoice: ";
            std::getline(std::cin, input);
            int payOpt = std::stoi(input);
            double paid = 0;
            if (payOpt == 1) paid = handleCashPayment(total);
            else handleCardPayment(total), paid = total;

            double change = paid - total;
            dispenseItems(items, change);
            break;  
        } // End of payment process.

        // Return items from basket back to stock.
        if (choice == 11) {
            std::cout << "Return which item? (1 to 8): ";
            std::getline(std::cin, input);
            int idx = std::stoi(input) - 1;
            if (idx >= 0 && idx < (int)items.size()) {
                std::cout << "How many to return: ";
                std::getline(std::cin, input);
                int qty = std::stoi(input);
                if (!items[idx].returnFromBasket(qty)) {
                    std::cout << "Invalid quantity or none in basket.\n";
                }
            } else {
                std::cout << "Invalid selection.\n";
            }
            continue;
        }

        // Asking user for quantity they want to purchase. 
        if (choice >= 1 && choice <= (int)items.size()) {
            int idx = choice - 1;
            std::cout << "How many " << items[idx].getName() << " would you like to purchase? ";
            std::getline(std::cin, input);
            int qty = std::stoi(input);
            if (items[idx].addToBasket(qty)) {
                std::cout << qty << " x " << items[idx].getName() << " added to basket.\n";
                printBasketSummary(items);

                // Upsell feature for coffee items options 6, 7, and 8. 
                if ((idx >= 5 && idx <= 7) && items[1].getBasketQty() == 0 && items[3].getBasketQty() == 0) {
                    std::cout << "\nWould you like to add a snack with your coffee?\n";
                    std::cout << "PRESS 2 for Cookie (£1.50), or PRESS 4 for Chocolate (£0.80), or PRESS ENTER to skip: ";
                    std::getline(std::cin, input);
                    int upsellChoice = 0;
                    std::stringstream(input) >> upsellChoice;
                    if ((upsellChoice == 2 || upsellChoice == 4) && upsellChoice - 1 < (int)items.size()) {
                        int snackIdx = upsellChoice - 1;
                        if (items[snackIdx].getStock() > 0 && items[snackIdx].addToBasket(1)) {
                            std::cout << "1 x " << items[snackIdx].getName() << " added to basket.\n";
                            printBasketSummary(items);
                        } else {
                            std::cout << "Sorry, that snack is out of stock.\n";  // Error handling.
                        }
                    }
                }
            } else {
                std::cout << "Invalid quantity or out of stock.\n"; // Error handling.
            }
        } else {
            std::cout << "Invalid menu option.\n"; // Error handling.
        }
    }
    return 0;
} // End of main function.
