#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <iostream>

// ============================================================
// Class: Transaction
// Represents a completed trade between two users
// ============================================================
class Transaction
{
private:
    int transactionId;
    int buyerId;
    int sellerId;
    std::string stockSymbol;
    int quantity;
    double price;
    long timestamp;

public:
    Transaction();
    Transaction(int id, int buyer, int seller, const std::string &symbol,
                int qty, double tradePrice, long time);

    // ---------------- Getters ----------------
    int getTransactionId() const;
    int getBuyerId() const;
    int getSellerId() const;
    std::string getStockSymbol() const;
    int getQuantity() const;
    double getPrice() const;
    long getTimestamp() const;

    // ---------------- Display ----------------
    void displayTransaction() const;

    // ---------------- File Handling ----------------
    std::string toFileString() const;
    static Transaction fromFileString(const std::string &line);
};

#endif // TRANSACTION_H