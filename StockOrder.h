#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <iostream>

// Order side
enum class OrderType
{
    BUY,
    SELL
};

// ============================================================
// Class: Order
// Represents a single buy or sell order in the order book
// ============================================================
class Order
{
private:
    int orderId;
    int userId;
    std::string stockSymbol;
    OrderType orderType;
    int quantity; // remaining quantity (decreases on partial fill)
    double price;
    long timestamp;

public:
    Order();
    Order(int id, int user, const std::string &symbol, OrderType type,
          int qty, double orderPrice, long time);

    // ---------------- Getters ----------------
    int getOrderId() const;
    int getUserId() const;
    std::string getStockSymbol() const;
    OrderType getOrderType() const;
    int getQuantity() const;
    double getPrice() const;
    long getTimestamp() const;

    // ---------------- Setters ----------------
    void setQuantity(int qty);

    // Reduce remaining quantity after a (partial) fill
    void reduceQuantity(int filledQty);

    // ---------------- Display ----------------
    void displayOrder() const;

    // ---------------- File Handling ----------------
    std::string toFileString() const;
    static Order fromFileString(const std::string &line);

    // ---------------- Helpers ----------------
    static std::string orderTypeToString(OrderType type);
    static OrderType stringToOrderType(const std::string &typeStr);
};

#endif // ORDER_H