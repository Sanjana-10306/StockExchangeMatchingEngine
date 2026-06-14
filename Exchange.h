#ifndef EXCHANGE_H
#define EXCHANGE_H

#include <string>
#include <vector>
#include <map>
#include <queue>
#include "User.h"
#include "Portfolio.h"
#include "StockOrder.h"
#include "Transaction.h"

struct BuyOrderCompare
{
    bool operator()(const Order &a, const Order &b) const;
};

struct SellOrderCompare
{
    bool operator()(const Order &a, const Order &b) const;
};

class Exchange
{
private:
    std::map<int, User> users;
    std::map<int, Portfolio> portfolios;

    std::map<std::string, std::priority_queue<Order, std::vector<Order>, BuyOrderCompare>> buyBooks;
    std::map<std::string, std::priority_queue<Order, std::vector<Order>, SellOrderCompare>> sellBooks;

    std::map<int, Order> activeOrders;
    std::vector<Transaction> transactionHistory;

    int nextUserId;
    int nextOrderId;
    int nextTransactionId;

    long getCurrentTimestamp() const;
    void matchOrders(const std::string &symbol);

    // Check if a username already exists
    bool usernameExists(const std::string &name) const;

public:
    Exchange();

    // ---------------- User Management ----------------
    int registerUser(const std::string &name, double initialBalance);
    bool loginUser(int userId);
    void logoutUser();
    void displayUserInfo(int userId) const;
    void addFunds(int userId, double amount);

    // ---------------- Order Management ----------------
    int placeOrder(int userId, const std::string &symbol, OrderType type,
                   int quantity, double price);
    bool cancelOrder(int orderId, int requestingUserId);
    void displayOrderBook(const std::string &symbol) const;

    // ---------------- Portfolio ----------------
    void displayPortfolio(int userId) const;

    // Admin/testing: deposit shares directly into a user's portfolio
    void depositShares(int userId, const std::string &symbol, int quantity);

    // ---------------- Transactions ----------------
    void displayAllTransactions() const;
    void displayUserTransactions(int userId) const;

    // ---------------- Validation ----------------
    bool userExists(int userId) const;

    // ---------------- File Handling ----------------
    void loadData();
    void saveData();
};

#endif // EXCHANGE_H