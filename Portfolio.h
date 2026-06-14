#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include <string>
#include <map>
#include <iostream>

// ============================================================
// Class: Portfolio
// Holds the stock holdings of a single user
// ============================================================
class Portfolio
{
private:
    int userId;
    std::map<std::string, int> holdings; // symbol -> quantity

public:
    Portfolio();
    Portfolio(int ownerId);

    int getUserId() const;
    void setUserId(int ownerId);

    // Add shares to holdings (creates entry if not present)
    void addShares(const std::string &symbol, int quantity);

    // Remove shares from holdings; returns false if not enough shares
    bool removeShares(const std::string &symbol, int quantity);

    // Check if user has at least 'quantity' shares of 'symbol'
    bool hasShares(const std::string &symbol, int quantity) const;

    // Get quantity held for a given symbol (0 if not present)
    int getQuantity(const std::string &symbol) const;

    // Print all holdings to console
    void displayPortfolio() const;

    // Access underlying map (for saving to file)
    const std::map<std::string, int> &getHoldings() const;
};

#endif // PORTFOLIO_H