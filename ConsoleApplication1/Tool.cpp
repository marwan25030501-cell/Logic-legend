#include "Tool.h"

Tool::Tool() {}

Tool::Tool(int id, string name, string category, double price, int quantity, int minStock) {
    this->id = id;
    this->name = name;
    this->category = category;
    this->price = price;
    this->quantity = quantity;
    this->minStock = minStock;
}

int Tool::getId() { return id; }
string Tool::getName() { return name; }
string Tool::getCategory() { return category; }
double Tool::getPrice() { return price; }
int Tool::getQuantity() { return quantity; }
int Tool::getMinStock() { return minStock; }

void Tool::setPrice(double price) {
    this->price = price;
}

void Tool::setQuantity(int quantity) {
    this->quantity = quantity;
}

bool Tool::isLowStock() {
    return quantity <= minStock;
}