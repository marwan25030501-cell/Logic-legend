#include "Store.h"
#include <iostream>
#include <limits>
#include <fstream>

using namespace std;

// 👇 هنا تبدأ الدوال

void Store::addTool(Tool tool) {
    tools.push_back(tool);
}

vector<Tool> Store::getTools() {
    return tools;
}

Tool* Store::findToolById(int id) {
    for (auto& t : tools) {
        if (t.getId() == id)
            return &t;
    }
    return nullptr;
}

bool Store::sellTool(int id, int quantity) {
    Tool* t = findToolById(id);

    if (t && t->getQuantity() >= quantity) {
        t->setQuantity(t->getQuantity() - quantity);
        return true;
    }
    return false;
}

bool Store::deleteTool(int id) {
    for (auto it = tools.begin(); it != tools.end(); ++it) {
        if (it->getId() == id) {
            tools.erase(it);
            return true;
        }
    }
    return false;
}
void Store::addToolInteractive() {

    int id, quantity, minStock;
    double price;
    string name, category;

    cout << "Enter ID: ";
    cin >> id;

    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, name);

    cout << "Enter Category: ";
    getline(cin, category);

    cout << "Enter Price: ";
    cin >> price;

    cout << "Enter Quantity: ";
    cin >> quantity;

    cout << "Enter Min Stock: ";
    cin >> minStock;

    Tool newTool(id, name, category, price, quantity, minStock);

    tools.push_back(newTool);

    cout << "Tool Added Successfully!\n";
}


void Store::sellToolInteractive() {

    int id, qty;

    cout << "Enter Tool ID: ";
    cin >> id;

    cout << "Enter Quantity to sell: ";
    cin >> qty;

    Tool* tool = findToolById(id);

    if (tool != nullptr) {

        if (tool->getQuantity() >= qty) {
            tool->setQuantity(tool->getQuantity() - qty);
            cout << "Sold Successfully!\n";

            if (tool->isLowStock()) {
                cout << "Low Stock Warning!\n";
            }

        }
        else {
            cout << "Not enough stock!\n";
        }

    }
    else {
        cout << "Tool not found!\n";
    }
}

void Store::saveToFile() {

    ofstream file("tools.txt");

    for (auto t : tools) {
        file << t.getId() << ","
            << t.getName() << ","
            << t.getCategory() << ","
            << t.getPrice() << ","
            << t.getQuantity() << ","
            << t.getMinStock() << endl;
    }

    file.close();
}
void Store::loadFromFile() {

    ifstream file("tools.txt");

    if (!file) return;

    tools.clear();

    int id, quantity, minStock;
    double price;
    string name, category;
    char comma;

    while (file >> id >> comma) {

        getline(file, name, ',');
        getline(file, category, ',');

        file >> price >> comma >> quantity >> comma >> minStock;

        tools.push_back(Tool(id, name, category, price, quantity, minStock));
    }

    file.close();
}