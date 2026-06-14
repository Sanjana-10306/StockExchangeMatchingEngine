#include "Exchange.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>
#include <algorithm>

// ------------------------------------------------------------
// Comparators
// ------------------------------------------------------------
bool BuyOrderCompare::operator()(const Order &a, const Order &b) const
{
    if (a.getPrice() != b.getPrice())
    {
        return a.getPrice() < b.getPrice();
    }
    return a.getTimestamp() > b.getTimestamp();
}

bool SellOrderCompare::operator()(const Order &a, const Order &b) const
{
    if (a.getPrice() != b.getPrice())
    {
        return a.getPrice() > b.getPrice();
    }
    return a.getTimestamp() > b.getTimestamp();
}

Exchange::Exchange()
{
    nextUserId = 1;
    nextOrderId = 1;
    nextTransactionId = 1;
}

long Exchange::getCurrentTimestamp() const
{
    return static_cast<long>(std::time(nullptr));
}

// ================== USER MANAGEMENT ==================

bool Exchange::usernameExists(const std::string &name) const
{
    for (const auto &pair : users)
    {
        if (pair.second.getName() == name)
        {
            return true;
        }
    }
    return false;
}

int Exchange::registerUser(const std::string &name, double initialBalance)
{
    if (usernameExists(name))
    {
        std::cout << "Username '" << name << "' already exists. Please choose another.\n";
        return -1;
    }
    if (initialBalance < 0)
    {
        std::cout << "Initial balance cannot be negative.\n";
        return -1;
    }

    int id = nextUserId++;
    users[id] = User(id, name, initialBalance);
    portfolios[id] = Portfolio(id);
    return id;
}

bool Exchange::loginUser(int userId)
{
    return users.find(userId) != users.end();
}

void Exchange::logoutUser()
{
    std::cout << "Logged out successfully.\n";
}

bool Exchange::userExists(int userId) const
{
    return users.find(userId) != users.end();
}

void Exchange::displayUserInfo(int userId) const
{
    auto it = users.find(userId);
    if (it == users.end())
    {
        std::cout << "User not found.\n";
        return;
    }
    it->second.displayUserInfo();
}

void Exchange::addFunds(int userId, double amount)
{
    if (amount <= 0)
    {
        std::cout << "Amount must be greater than zero.\n";
        return;
    }
    auto it = users.find(userId);
    if (it != users.end())
    {
        it->second.addFunds(amount);
        std::cout << "New balance: Rs. " << it->second.getAccountBalance() << "\n";
    }
}

// ================== PORTFOLIO ==================

void Exchange::depositShares(int userId, const std::string &symbol, int quantity)
{
    if (!userExists(userId))
    {
        std::cout << "User not found.\n";
        return;
    }
    if (quantity <= 0)
    {
        std::cout << "Quantity must be greater than zero.\n";
        return;
    }
    portfolios[userId].addShares(symbol, quantity);
    std::cout << quantity << " shares of " << symbol << " deposited successfully.\n";
}

void Exchange::displayPortfolio(int userId) const
{
    auto it = portfolios.find(userId);
    if (it == portfolios.end())
    {
        std::cout << "Portfolio not found.\n";
        return;
    }
    it->second.displayPortfolio();
}

// ================== ORDER MANAGEMENT ==================

int Exchange::placeOrder(int userId, const std::string &symbol, OrderType type,
                         int quantity, double price)
{
    if (!userExists(userId))
    {
        std::cout << "Invalid user.\n";
        return -1;
    }
    if (quantity <= 0)
    {
        std::cout << "Quantity must be greater than zero.\n";
        return -1;
    }
    if (price <= 0)
    {
        std::cout << "Price must be greater than zero.\n";
        return -1;
    }
    if (symbol.empty())
    {
        std::cout << "Stock symbol cannot be empty.\n";
        return -1;
    }

    if (type == OrderType::SELL)
    {
        if (!portfolios[userId].hasShares(symbol, quantity))
        {
            std::cout << "Insufficient shares to place sell order.\n";
            return -1;
        }
    }

    if (type == OrderType::BUY)
    {
        double requiredFunds = price * quantity;
        if (users[userId].getAccountBalance() < requiredFunds)
        {
            std::cout << "Insufficient balance. Required: Rs. " << requiredFunds
                      << ", Available: Rs. " << users[userId].getAccountBalance() << "\n";
            return -1;
        }
    }

    int id = nextOrderId++;
    Order newOrder(id, userId, symbol, type, quantity, price, getCurrentTimestamp());

    if (type == OrderType::BUY)
    {
        buyBooks[symbol].push(newOrder);
    }
    else
    {
        sellBooks[symbol].push(newOrder);
    }
    activeOrders[id] = newOrder;

    std::cout << "Order placed successfully. Order ID: " << id << "\n";
    matchOrders(symbol);
    return id;
}

// Only the order owner can cancel their own order
bool Exchange::cancelOrder(int orderId, int requestingUserId)
{
    auto it = activeOrders.find(orderId);
    if (it == activeOrders.end())
    {
        std::cout << "Order not found or already filled.\n";
        return false;
    }
    if (it->second.getUserId() != requestingUserId)
    {
        std::cout << "You can only cancel your own orders.\n";
        return false;
    }
    activeOrders.erase(it);
    std::cout << "Order " << orderId << " cancelled successfully.\n";
    return true;
}

void Exchange::displayOrderBook(const std::string &symbol) const
{
    std::cout << "\n--- Order Book for " << symbol << " ---\n";

    std::cout << "BUY ORDERS:\n";
    if (buyBooks.count(symbol))
    {
        auto buyCopy = buyBooks.at(symbol);
        bool any = false;
        while (!buyCopy.empty())
        {
            Order o = buyCopy.top();
            buyCopy.pop();
            if (activeOrders.count(o.getOrderId()))
            {
                o.displayOrder();
                any = true;
            }
        }
        if (!any)
            std::cout << "No active buy orders.\n";
    }
    else
    {
        std::cout << "No active buy orders.\n";
    }

    std::cout << "SELL ORDERS:\n";
    if (sellBooks.count(symbol))
    {
        auto sellCopy = sellBooks.at(symbol);
        bool any = false;
        while (!sellCopy.empty())
        {
            Order o = sellCopy.top();
            sellCopy.pop();
            if (activeOrders.count(o.getOrderId()))
            {
                o.displayOrder();
                any = true;
            }
        }
        if (!any)
            std::cout << "No active sell orders.\n";
    }
    else
    {
        std::cout << "No active sell orders.\n";
    }
}

// ================== MATCHING ENGINE ==================

void Exchange::matchOrders(const std::string &symbol)
{
    auto &buyBook = buyBooks[symbol];
    auto &sellBook = sellBooks[symbol];

    while (!buyBook.empty() && !sellBook.empty())
    {
        Order topBuy = buyBook.top();
        Order topSell = sellBook.top();

        // Discard cancelled orders
        if (!activeOrders.count(topBuy.getOrderId()))
        {
            buyBook.pop();
            continue;
        }
        if (!activeOrders.count(topSell.getOrderId()))
        {
            sellBook.pop();
            continue;
        }

        // Prevent a user from matching against their own order
        if (topBuy.getUserId() == topSell.getUserId())
        {
            break;
        }

        if (topBuy.getPrice() < topSell.getPrice())
        {
            break;
        }

        double tradePrice = topSell.getPrice();
        int tradeQty = std::min(topBuy.getQuantity(), topSell.getQuantity());

        int buyerId = topBuy.getUserId();
        int sellerId = topSell.getUserId();

        double totalCost = tradePrice * tradeQty;

        // Final balance check at execution time (handles partial fill scenarios)
        if (users[buyerId].getAccountBalance() < totalCost)
        {
            std::cout << "Buyer has insufficient balance at execution time. Order skipped.\n";
            buyBook.pop();
            activeOrders.erase(topBuy.getOrderId());
            break;
        }

        // Final share check at execution time
        if (!portfolios[sellerId].hasShares(symbol, tradeQty))
        {
            std::cout << "Seller has insufficient shares at execution time. Order skipped.\n";
            sellBook.pop();
            activeOrders.erase(topSell.getOrderId());
            break;
        }

        users[buyerId].deductFunds(totalCost);
        users[sellerId].addFunds(totalCost);

        portfolios[buyerId].addShares(symbol, tradeQty);
        portfolios[sellerId].removeShares(symbol, tradeQty);

        Transaction txn(nextTransactionId++, buyerId, sellerId, symbol,
                        tradeQty, tradePrice, getCurrentTimestamp());
        transactionHistory.push_back(txn);

        std::cout << "Trade executed: " << tradeQty << " " << symbol
                  << " @ Rs." << tradePrice
                  << " | Buyer: User " << buyerId
                  << " | Seller: User " << sellerId << "\n";

        buyBook.pop();
        sellBook.pop();

        topBuy.reduceQuantity(tradeQty);
        topSell.reduceQuantity(tradeQty);

        // Push back partially filled orders
        if (topBuy.getQuantity() > 0)
        {
            buyBook.push(topBuy);
            activeOrders[topBuy.getOrderId()] = topBuy;
        }
        else
        {
            activeOrders.erase(topBuy.getOrderId());
        }

        if (topSell.getQuantity() > 0)
        {
            sellBook.push(topSell);
            activeOrders[topSell.getOrderId()] = topSell;
        }
        else
        {
            activeOrders.erase(topSell.getOrderId());
        }
    }
}

// ================== TRANSACTIONS ==================

void Exchange::displayAllTransactions() const
{
    if (transactionHistory.empty())
    {
        std::cout << "No transactions yet.\n";
        return;
    }
    for (const auto &txn : transactionHistory)
    {
        txn.displayTransaction();
    }
}

void Exchange::displayUserTransactions(int userId) const
{
    bool found = false;
    for (const auto &txn : transactionHistory)
    {
        if (txn.getBuyerId() == userId || txn.getSellerId() == userId)
        {
            txn.displayTransaction();
            found = true;
        }
    }
    if (!found)
    {
        std::cout << "No transactions found for this user.\n";
    }
}

// ================== FILE HANDLING ==================

void Exchange::loadData()
{
    std::ifstream userFile("users.txt");
    if (userFile.is_open())
    {
        std::string line;
        while (std::getline(userFile, line))
        {
            if (line.empty())
                continue;
            User u = User::fromFileString(line);
            users[u.getUserId()] = u;
            if (u.getUserId() >= nextUserId)
            {
                nextUserId = u.getUserId() + 1;
            }
            if (portfolios.find(u.getUserId()) == portfolios.end())
            {
                portfolios[u.getUserId()] = Portfolio(u.getUserId());
            }
        }
        userFile.close();
    }

    std::ifstream portfolioFile("portfolios.txt");
    if (portfolioFile.is_open())
    {
        std::string line;
        while (std::getline(portfolioFile, line))
        {
            if (line.empty())
                continue;
            size_t sep = line.find('|');
            int userId = std::stoi(line.substr(0, sep));
            std::string holdingsStr = line.substr(sep + 1);

            Portfolio p(userId);
            std::stringstream ss(holdingsStr);
            std::string entry;
            while (std::getline(ss, entry, ','))
            {
                if (entry.empty())
                    continue;
                size_t colon = entry.find(':');
                std::string symbol = entry.substr(0, colon);
                int qty = std::stoi(entry.substr(colon + 1));
                p.addShares(symbol, qty);
            }
            portfolios[userId] = p;
        }
        portfolioFile.close();
    }

    std::ifstream orderFile("orders.txt");
    if (orderFile.is_open())
    {
        std::string line;
        while (std::getline(orderFile, line))
        {
            if (line.empty())
                continue;
            Order o = Order::fromFileString(line);
            if (o.getOrderType() == OrderType::BUY)
            {
                buyBooks[o.getStockSymbol()].push(o);
            }
            else
            {
                sellBooks[o.getStockSymbol()].push(o);
            }
            activeOrders[o.getOrderId()] = o;
            if (o.getOrderId() >= nextOrderId)
            {
                nextOrderId = o.getOrderId() + 1;
            }
        }
        orderFile.close();
    }

    std::ifstream txnFile("transactions.txt");
    if (txnFile.is_open())
    {
        std::string line;
        while (std::getline(txnFile, line))
        {
            if (line.empty())
                continue;
            Transaction t = Transaction::fromFileString(line);
            transactionHistory.push_back(t);
            if (t.getTransactionId() >= nextTransactionId)
            {
                nextTransactionId = t.getTransactionId() + 1;
            }
        }
        txnFile.close();
    }

    std::cout << "Data loaded successfully.\n";
}

void Exchange::saveData()
{
    std::ofstream userFile("users.txt");
    for (const auto &pair : users)
    {
        userFile << pair.second.toFileString() << "\n";
    }
    userFile.close();

    std::ofstream portfolioFile("portfolios.txt");
    for (const auto &pair : portfolios)
    {
        portfolioFile << pair.first << "|";
        const auto &holdings = pair.second.getHoldings();
        bool first = true;
        for (const auto &h : holdings)
        {
            if (!first)
                portfolioFile << ",";
            portfolioFile << h.first << ":" << h.second;
            first = false;
        }
        portfolioFile << "\n";
    }
    portfolioFile.close();

    std::ofstream orderFile("orders.txt");
    for (const auto &pair : activeOrders)
    {
        if (pair.second.getQuantity() > 0)
        {
            orderFile << pair.second.toFileString() << "\n";
        }
    }
    orderFile.close();

    std::ofstream txnFile("transactions.txt");
    for (const auto &txn : transactionHistory)
    {
        txnFile << txn.toFileString() << "\n";
    }
    txnFile.close();

    std::cout << "Data saved successfully.\n";
}