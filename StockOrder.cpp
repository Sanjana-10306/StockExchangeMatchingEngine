#include "StockOrder.h"
#include <sstream>

Order::Order()
{
    orderId = 0;
    userId = 0;
    stockSymbol = "";
    orderType = OrderType::BUY;
    quantity = 0;
    price = 0.0;
    timestamp = 0;
}

Order::Order(int id, int user, const std::string &symbol, OrderType type,
             int qty, double orderPrice, long time)
{
    orderId = id;
    userId = user;
    stockSymbol = symbol;
    orderType = type;
    quantity = qty;
    price = orderPrice;
    timestamp = time;
}

int Order::getOrderId() const
{
    return orderId;
}

int Order::getUserId() const
{
    return userId;
}

std::string Order::getStockSymbol() const
{
    return stockSymbol;
}

OrderType Order::getOrderType() const
{
    return orderType;
}

int Order::getQuantity() const
{
    return quantity;
}

double Order::getPrice() const
{
    return price;
}

long Order::getTimestamp() const
{
    return timestamp;
}

void Order::setQuantity(int qty)
{
    quantity = qty;
}

void Order::reduceQuantity(int filledQty)
{
    quantity -= filledQty;
    if (quantity < 0)
    {
        quantity = 0;
    }
}

void Order::displayOrder() const
{
    std::cout << "Order #" << orderId
              << " | User " << userId
              << " | " << stockSymbol
              << " | " << orderTypeToString(orderType)
              << " | Qty: " << quantity
              << " | Price: " << price
              << " | Time: " << timestamp << "\n";
}

std::string Order::toFileString() const
{
    // Format: orderId|userId|symbol|type|quantity|price|timestamp
    std::ostringstream oss;
    oss << orderId << "|" << userId << "|" << stockSymbol << "|"
        << orderTypeToString(orderType) << "|" << quantity << "|"
        << price << "|" << timestamp;
    return oss.str();
}

Order Order::fromFileString(const std::string &line)
{
    std::istringstream iss(line);
    std::string token;
    Order o;

    std::getline(iss, token, '|');
    o.orderId = std::stoi(token);

    std::getline(iss, token, '|');
    o.userId = std::stoi(token);

    std::getline(iss, token, '|');
    o.stockSymbol = token;

    std::getline(iss, token, '|');
    o.orderType = stringToOrderType(token);

    std::getline(iss, token, '|');
    o.quantity = std::stoi(token);

    std::getline(iss, token, '|');
    o.price = std::stod(token);

    std::getline(iss, token, '|');
    o.timestamp = std::stol(token);

    return o;
}

std::string Order::orderTypeToString(OrderType type)
{
    return (type == OrderType::BUY) ? "BUY" : "SELL";
}

OrderType Order::stringToOrderType(const std::string &typeStr)
{
    return (typeStr == "BUY") ? OrderType::BUY : OrderType::SELL;
}