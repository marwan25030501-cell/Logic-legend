#pragma once
#include <vector>
#include "Tool.h"

class Store {

private:
    std::vector<Tool> tools;

public:
    void addTool(Tool tool);
    std::vector<Tool> getTools();
    Tool* findToolById(int id);
    bool sellTool(int id, int quantity);

    void addToolInteractive();
    void sellToolInteractive();
    bool deleteTool(int id);
    void saveToFile();
    void loadFromFile();
};