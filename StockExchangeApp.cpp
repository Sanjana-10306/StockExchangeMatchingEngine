#include <iostream>
#include <limits>
#include "Exchange.h"

void showMenu(int currentUserId)
{
    std::cout << "\n========== STOCK EXCHANGE MATCHING ENGINE ==========\n";
    if (currentUserId != -1)
        std::cout << "Logged in as User ID: " << currentUserId << "\n";
    else
        std::cout << "Not logged in.\n";
    std::cout << "-----------------------------------------------------\n";
    std::cout << "1.  Register User\n";
    std::cout << "2.  Login User\n";
    std::cout << "3.  Logout\n";
    std::cout << "4.  Add Funds\n";
    std::cout << "5.  Deposit Shares\n";
    std::cout << "6.  Buy Stock\n";
    std::cout << "7.  Sell Stock\n";
    std::cout << "8.  Cancel Order\n";
    std::cout << "9.  View Portfolio\n";
    std::cout << "10. View Transactions\n";
    std::cout << "11. Display Order Book\n";
    std::cout << "12. View My Info\n";
    std::cout << "13. Exit\n";
    std::cout << "-----------------------------------------------------\n";
    std::cout << "Enter choice: ";
}

// Reads a valid integer from cin, clears buffer on bad input
int readInt(const std::string &prompt)
{
    int value;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value)
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a whole number.\n";
    }
}

// Reads a valid positive double from cin
double readDouble(const std::string &prompt)
{
    double value;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value && value > 0)
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a positive number.\n";
    }
}

// Reads a full line (handles names with spaces)
std::string readString(const std::string &prompt)
{
    std::string value;
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, value);
        if (!value.empty())
            return value;
        std::cout << "Input cannot be empty. Try again.\n";
    }
}

int main()
{
    Exchange exchange;
    exchange.loadData();

    int currentUserId = -1;

    while (true)
    {
        showMenu(currentUserId);

        int choice = readInt("");

        // -------- Register --------
        if (choice == 1)
        {
            std::string name = readString("Enter full name: ");
            double balance = readDouble("Enter initial balance: ");
            int id = exchange.registerUser(name, balance);
            if (id != -1)
                std::cout << "Registered successfully. Your User ID is: " << id << "\n";
        }

        // -------- Login --------
        else if (choice == 2)
        {
            if (currentUserId != -1)
            {
                std::cout << "Already logged in as User " << currentUserId
                          << ". Please logout first.\n";
                continue;
            }
            int id = readInt("Enter User ID: ");
            if (exchange.loginUser(id))
            {
                currentUserId = id;
                std::cout << "Login successful.\n";
                exchange.displayUserInfo(currentUserId);
            }
            else
            {
                std::cout << "User ID " << id << " not found.\n";
            }
        }

        // -------- Logout --------
        else if (choice == 3)
        {
            if (currentUserId == -1)
            {
                std::cout << "No user is currently logged in.\n";
                continue;
            }
            exchange.logoutUser();
            currentUserId = -1;
        }

        // -------- Add Funds --------
        else if (choice == 4)
        {
            if (currentUserId == -1)
            {
                std::cout << "Please login first.\n";
                continue;
            }
            double amount = readDouble("Enter amount to add: ");
            exchange.addFunds(currentUserId, amount);
        }

        // -------- Deposit Shares --------
        else if (choice == 5)
        {
            if (currentUserId == -1)
            {
                std::cout << "Please login first.\n";
                continue;
            }
            std::string symbol = readString("Enter stock symbol: ");
            int qty = readInt("Enter quantity to deposit: ");
            if (qty <= 0)
            {
                std::cout << "Quantity must be greater than zero.\n";
                continue;
            }
            exchange.depositShares(currentUserId, symbol, qty);
        }

        // -------- Buy Stock --------
        else if (choice == 6)
        {
            if (currentUserId == -1)
            {
                std::cout << "Please login first.\n";
                continue;
            }
            std::string symbol = readString("Enter stock symbol: ");
            int qty = readInt("Enter quantity: ");
            if (qty <= 0)
            {
                std::cout << "Quantity must be greater than zero.\n";
                continue;
            }
            double price = readDouble("Enter price per share: ");
            exchange.placeOrder(currentUserId, symbol, OrderType::BUY, qty, price);
        }

        // -------- Sell Stock --------
        else if (choice == 7)
        {
            if (currentUserId == -1)
            {
                std::cout << "Please login first.\n";
                continue;
            }
            std::string symbol = readString("Enter stock symbol: ");
            int qty = readInt("Enter quantity: ");
            if (qty <= 0)
            {
                std::cout << "Quantity must be greater than zero.\n";
                continue;
            }
            double price = readDouble("Enter price per share: ");
            exchange.placeOrder(currentUserId, symbol, OrderType::SELL, qty, price);
        }

        // -------- Cancel Order --------
        else if (choice == 8)
        {
            if (currentUserId == -1)
            {
                std::cout << "Please login first.\n";
                continue;
            }
            int orderId = readInt("Enter Order ID to cancel: ");
            exchange.cancelOrder(orderId, currentUserId);
        }

        // -------- View Portfolio --------
        else if (choice == 9)
        {
            if (currentUserId == -1)
            {
                std::cout << "Please login first.\n";
                continue;
            }
            exchange.displayPortfolio(currentUserId);
        }

        // -------- View Transactions --------
        else if (choice == 10)
        {
            if (currentUserId == -1)
            {
                std::cout << "Please login first.\n";
                continue;
            }
            std::cout << "1. View All Transactions\n";
            std::cout << "2. View My Transactions\n";
            int subChoice = readInt("Enter choice: ");
            if (subChoice == 1)
                exchange.displayAllTransactions();
            else if (subChoice == 2)
                exchange.displayUserTransactions(currentUserId);
            else
                std::cout << "Invalid choice.\n";
        }

        // -------- Display Order Book --------
        else if (choice == 11)
        {
            std::string symbol = readString("Enter stock symbol: ");
            exchange.displayOrderBook(symbol);
        }

        // -------- View My Info --------
        else if (choice == 12)
        {
            if (currentUserId == -1)
            {
                std::cout << "Please login first.\n";
                continue;
            }
            exchange.displayUserInfo(currentUserId);
        }

        // -------- Exit --------
        else if (choice == 13)
        {
            exchange.saveData();
            std::cout << "Goodbye!\n";
            break;
        }

        else
        {
            std::cout << "Invalid choice. Please enter a number between 1 and 13.\n";
        }
    }

    return 0;
}