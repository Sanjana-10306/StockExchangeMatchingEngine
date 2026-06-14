#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>
#include <fstream>

// Stores basic account information for a registered user
class User
{
private:
    int userId;
    std::string name;
    double accountBalance;

public:
    User();

    User(int id, const std::string &userName, double balance);

    int getUserId() const;
    std::string getName() const;
    double getAccountBalance() const;

    void setName(const std::string &userName);

    void addFunds(double amount);

    // Returns false if balance is insufficient
    bool deductFunds(double amount);

    void displayUserInfo() const;

    // Converts user data into a single line for storage
    std::string toFileString() const;

    // Reconstructs a User object from stored data
    static User fromFileString(const std::string &line);
};

#endif