#include "Portfolio.h"

Portfolio::Portfolio()
{
    userId = 0;
}

Portfolio::Portfolio(int ownerId)
{
    userId = ownerId;
}

int Portfolio::getUserId() const
{
    return userId;
}

void Portfolio::setUserId(int ownerId)
{
    userId = ownerId;
}

void Portfolio::addShares(const std::string &symbol, int quantity)
{
    holdings[symbol] += quantity;
}

bool Portfolio::removeShares(const std::string &symbol, int quantity)
{
    auto it = holdings.find(symbol);
    if (it == holdings.end() || it->second < quantity)
    {
        return false;
    }

    it->second -= quantity;

    // Drop the entry once it hits zero so empty stocks don't clutter the display
    if (it->second == 0)
    {
        holdings.erase(it);
    }

    return true;
}

bool Portfolio::hasShares(const std::string &symbol, int quantity) const
{
    auto it = holdings.find(symbol);
    if (it == holdings.end())
    {
        return false;
    }
    return it->second >= quantity;
}

int Portfolio::getQuantity(const std::string &symbol) const
{
    auto it = holdings.find(symbol);
    if (it == holdings.end())
    {
        return 0;
    }
    return it->second;
}

void Portfolio::displayPortfolio() const
{
    if (holdings.empty())
    {
        std::cout << "Portfolio is empty.\n";
        return;
    }

    std::cout << "----------------------------------------\n";
    std::cout << "Stock Symbol\tQuantity\n";
    for (const auto &entry : holdings)
    {
        std::cout << entry.first << "\t\t" << entry.second << "\n";
    }
    std::cout << "----------------------------------------\n";
}

const std::map<std::string, int> &Portfolio::getHoldings() const
{
    return holdings;
}