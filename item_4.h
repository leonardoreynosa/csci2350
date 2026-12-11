// CSCI 2350 - Assignment 4 - Task A
// Name: Leonardo
// class Item: one product at the CS Club snack stand.
// Write each member function inside the class. Run make 1 to check.
#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <stdexcept>
#include <string>

class Item
{
private:
    std::string name;
    int stock;
public:
    Item(std::string n, int s) : name(n), stock(s)
    {
        if (s < 0)
            throw std::runtime_error("Bad stock for " + n);
    }
    std::string getName() const { return name; }
    int getStock() const { return stock; }
    bool isLow() const
    {
        return stock < 5;
    }
    void sell(int quantity)
    {
        if (quantity > stock)
            throw std::runtime_error("Not enough " + name);
        stock -= quantity;
    }
    void print() const
    {
        std::cout << name << ": " << stock;
        if (isLow())
            std::cout << " (low)";
        std::cout << "\n";
    }
};

#endif
