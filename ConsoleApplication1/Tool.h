#pragma once
#ifndef TOOL_H
#define TOOL_H

#include <string>
using namespace std;

class Tool {
private:
    int id;
    string name;
    string category;
    double price;
    int quantity;
    int minStock;

public:
    Tool();
    Tool(int id, string name, string category, double price, int quantity, int minStock);

    int getId();
    string getName();
    string getCategory();
    double getPrice();
    int getQuantity();
    int getMinStock();

    void setPrice(double price);
    void setQuantity(int quantity);

    bool isLowStock();
};

#endif