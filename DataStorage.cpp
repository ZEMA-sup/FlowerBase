#include "DataStorage.h"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>

std::vector<std::string> DataStorage::split(const std::string& line, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, delimiter)) {
        tokens.push_back(item);
    }
    return tokens;
}

std::string DataStorage::sanitize(std::string str) {
    std::replace(str.begin(), str.end(), ';', ',');
    return str;
}

void DataStorage::save(const Warehouse& wh) {
    std::ofstream fProd("products.csv");
    if (fProd.is_open()) {
        for (const auto& p : wh.products) {
            fProd << p.getId() << ";"
                << sanitize(p.getName()) << ";"
                << p.getPurchasePrice() << ";"
                << p.getBasePrice() << ";"
                << p.getQuantity() << ";"
                << p.getHoursLeft() << "\n";
        }
    }

    std::ofstream fSup("supplies.csv");
    if (fSup.is_open()) {
        for (const auto& s : wh.supplyHistory) {
            fSup << sanitize(s.supplier) << ";"
                << sanitize(s.productName) << ";"
                << s.quantity << ";"
                << s.purchasePrice << ";"
                << s.totalSupplyCost << "\n";
        }
    }

    std::ofstream fSale("sales.csv");
    if (fSale.is_open()) {
        for (const auto& s : wh.salesHistory) {
            fSale << s.saleId << ";"
                << sanitize(s.customer) << ";"
                << sanitize(s.productName) << ";"
                << s.quantity << ";"
                << s.unitSellPrice << ";"
                << s.unitPurchasePrice << ";"
                << s.totalBatchRevenue << ";"
                << s.totalBatchCost << "\n";
        }
    }
}

bool DataStorage::load(Warehouse& wh) {
    if (!std::filesystem::exists("products.csv")) {
        return false;
    }

    wh.products.clear();
    wh.supplyHistory.clear();
    wh.salesHistory.clear();

    std::ifstream fProd("products.csv");
    std::string line;
    int maxProdId = 0;
    while (std::getline(fProd, line)) {
        auto parts = split(line, ';');
        if (parts.size() < 6) continue;
        try {
            int id = std::stoi(parts[0]);
            std::string name = parts[1];
            double buyPrice = std::stod(parts[2]);
            double sellPrice = std::stod(parts[3]);
            int qty = std::stoi(parts[4]);
            int hours = std::stoi(parts[5]);

            wh.products.emplace_back(id, name, buyPrice, sellPrice, qty, hours);
            if (id > maxProdId) maxProdId = id;
        }
        catch (...) {
            continue; // Пропускаем повреждённую или устаревшую строку
        }
    }
    wh.nextProductId = maxProdId + 1;

    std::ifstream fSup("supplies.csv");
    while (std::getline(fSup, line)) {
        auto parts = split(line, ';');
        if (parts.size() < 5) continue;
        wh.supplyHistory.push_back({
            parts[0], parts[1], std::stoi(parts[2]), std::stod(parts[3]), std::stod(parts[4])
            });
    }

    std::ifstream fSale("sales.csv");
    int maxSaleId = 0;
    while (std::getline(fSale, line)) {
        auto parts = split(line, ';');
        if (parts.size() < 8) continue;
        int id = std::stoi(parts[0]);
        wh.salesHistory.push_back({
            id, parts[1], parts[2], std::stoi(parts[3]),
            std::stod(parts[4]), std::stod(parts[5]), std::stod(parts[6]), std::stod(parts[7])
            });
        if (id > maxSaleId) maxSaleId = id;
    }
    wh.nextSaleId = maxSaleId + 1;

    return true;
}
