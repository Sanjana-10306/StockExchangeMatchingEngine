# Stock Exchange Matching Engine

A console-based C++ application simulating a real stock exchange matching engine.

## Features
- User registration, login, and logout
- Buy and Sell order placement
- Real-time order matching engine using priority queues
- Partial order fill support
- Portfolio management
- Transaction history
- File persistence across sessions (users, orders, portfolios, transactions)
- Full input validation and edge case handling

## Tech Stack
- C++17
- Object Oriented Programming
- STL (priority_queue, map, vector)
- File Handling (ifstream, ofstream)

## How to Build
g++ -std=c++17 StockExchangeApp.cpp User.cpp Portfolio.cpp StockOrder.cpp Transaction.cpp Exchange.cpp -o exchange

## How to Run
./exchange
