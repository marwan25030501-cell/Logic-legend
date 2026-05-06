#include <iostream>
#include "Store.h"

using namespace std;

int main() {

    Store store;
    store.loadFromFile();
    int choice;

    while (true) {

        cout << "\n===== Electrical Store =====\n";
        cout << "1- Add Tool\n";
        cout << "2- View Tools\n";
        cout << "3- Sell Tool\n";
        cout << "4- Delete Tool\n";
        cout << "5- Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            store.addToolInteractive();
        }
        else if (choice == 2) {
            for (auto t : store.getTools()) {
                cout << t.getName() << " - " << t.getQuantity() << endl;
            }
        }
        else if (choice == 3) {
            store.sellToolInteractive();
        }
        else if (choice == 4) {
            int id;
            cout << "Enter Tool ID to delete: ";
            cin >> id;

            if (store.deleteTool(id)) {
                cout << "Deleted Successfully!\n";
            }
            else {
                cout << "Tool not found!\n";
            }
        }
        else if (choice == 5) {
            store.saveToFile();
            break;
        }
    }

    return 0;
}