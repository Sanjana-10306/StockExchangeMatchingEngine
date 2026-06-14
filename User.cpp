#include "User.h"
#include <sstream>

User::User()
{
    userId = 0;
    name = "";
    accountBalance = 0.0;
}

User::User(int id, const std::string &userName, double balance)
{
    userId = id;
    name = userName;
    accountBalance = balance;
}

int User::getUserId() const
{
    return userId;
}

std::string User::getName() const
{
    return name;
}

double User::getAccountBalance() const
{
    return accountBalance;
}

void User::setName(const std::string &userName)
{
    name = userName;
}

void User::addFunds(double amount)
{
    accountBalance += amount;
}

bool User::deductFunds(double amount)
{
    // Don't allow balance to go negative
    if (amount > accountBalance)
    {
        return false;
    }
    accountBalance -= amount;
    return true;
}

void User::displayUserInfo() const
{
    std::cout << "----------------------------------------\n";
    std::cout << "User ID   : " << userId << "\n";
    std::cout << "Name      : " << name << "\n";
    std::cout << "Balance   : Rs. " << accountBalance << "\n";
    std::cout << "----------------------------------------\n";
}

std::string User::toFileString() const
{
    // Format: userId|name|balance
    std::ostringstream oss;
    oss << userId << "|" << name << "|" << accountBalance;
    return oss.str();
}

User User::fromFileString(const std::string &line)
{
    std::istringstream iss(line);
    std::string token;
    User u;

    std::getline(iss, token, '|');
    u.userId = std::stoi(token);

    std::getline(iss, token, '|');
    u.name = token;

    std::getline(iss, token, '|');
    u.accountBalance = std::stod(token);

    return u;
}