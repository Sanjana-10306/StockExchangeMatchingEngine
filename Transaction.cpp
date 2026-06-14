#include "Transaction.h"
#include <sstream>

Transaction::Transaction()
{
    transactionId = 0;
    buyerId = 0;
    sellerId = 0;
    stockSymbol = "";
    quantity = 0;
    price = 0.0;
    timestamp = 0;
}

Transaction::Transaction(int id, int buyer, int seller, const std::string &symbol,
                         int qty, double tradePrice, long time)
{
    transactionId = id;
    buyerId = buyer;
    sellerId = seller;
    stockSymbol = symbol;
    quantity = qty;
    price = tradePrice;
    timestamp = time;
}

int Transaction::getTransactionId() const
{
    return transactionId;
}

int Transaction::getBuyerId() const
{
    return buyerId;
}

int Transaction::getSellerId() const
{
    return sellerId;
}

std::string Transaction::getStockSymbol() const
{
    return stockSymbol;
}

int Transaction::getQuantity() const
{
    return quantity;
}

double Transaction::getPrice() const
{
    return price;
}

long Transaction::getTimestamp() const
{
    return timestamp;
}

void Transaction::displayTransaction() const
{
    std::cout << "Txn #" << transactionId
              << " | Buyer: " << buyerId
              << " | Seller: " << sellerId
              << " | " << stockSymbol
              << " | Qty: " << quantity
              << " | Price: " << price
              << " | Time: " << timestamp << "\n";
}

std::string Transaction::toFileString() const
{
    // Format: transactionId|buyerId|sellerId|symbol|quantity|price|timestamp
    std::ostringstream oss;
    oss << transactionId << "|" << buyerId << "|" << sellerId << "|"
        << stockSymbol << "|" << quantity << "|" << price << "|" << timestamp;
    return oss.str();
}

Transaction Transaction::fromFileString(const std::string &line)
{
    std::istringstream iss(line);
    std::string token;
    Transaction t;

    std::getline(iss, token, '|');
    t.transactionId = std::stoi(token);

    std::getline(iss, token, '|');
    t.buyerId = std::stoi(token);

    std::getline(iss, token, '|');
    t.sellerId = std::stoi(token);

    std::getline(iss, token, '|');
    t.stockSymbol = token;

    std::getline(iss, token, '|');
    t.quantity = std::stoi(token);

    std::getline(iss, token, '|');
    t.price = std::stod(token);

    std::getline(iss, token, '|');
    t.timestamp = std::stol(token);

    return t;
}