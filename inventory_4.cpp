// CSCI 2350 - Assignment 4 - Tasks B and C
// Name: Leonardo
// findItem is supplied. You write loadStock, printStock, and applySales.
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "inventory.h"

// Supplied. Returns the index of the item with this name.
// Throws a std::runtime_error when no item has that name.
std::size_t findItem(const std::vector<Item>& items, std::string name)
{
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        if (items[i].getName() == name)
            return i;
    }
    throw std::runtime_error("No item named " + name);
}

// ---------- Task B ----------

std::vector<Item> loadStock(std::string fileName)
{
    std::ifstream file(fileName);
    if (!file)
        throw std::runtime_error("Cannot open " + fileName);

    std::vector<Item> items;
    std::string header;
    std::getline(file, header);

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream fields(line);
        std::string name;
        int stock;
        std::getline(fields, name, ',');
        fields >> stock;
        items.push_back(Item(name, stock));
    }
    return items;
}

void printStock(const std::vector<Item>& items)
{
    int lowCount = 0;
    for (const Item& item : items)
    {
        item.print();
        if (item.isLow())
            ++lowCount;
    }
    std::cout << "Low items: " << lowCount << "\n";
}

// ---------- Task C ----------

int applySales(std::vector<Item>& items, std::string fileName)
{
    std::ifstream file(fileName);
    if (!file)
        throw std::runtime_error("Cannot open " + fileName);

    std::string header;
    std::getline(file, header);

    int sold = 0;
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream fields(line);
        std::string buyer;
        std::string itemName;
        int quantity;
        std::getline(fields, buyer, ',');
        std::getline(fields, itemName, ',');
        fields >> quantity;

        try
        {
            std::size_t index = findItem(items, itemName);
            items[index].sell(quantity);
            ++sold;
        }
        catch (const std::runtime_error& e)
        {
            std::cout << "Skipped " << buyer << ": " << e.what() << "\n";
        }
    }
    return sold;
}
