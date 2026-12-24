#pragma once
#include <string>
#include <vector>
#include "Warehouse.h"

class DataStorage {
private:
    static std::vector<std::string> split(const std::string& line, char delimiter);
    static std::string sanitize(std::string str);

public:
    static bool save(const Warehouse& wh);
    static bool load(Warehouse& wh);
};
