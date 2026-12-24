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
    std::replace(str.begin(), str.end(), '\n', ' ');
    std::replace(str.begin(), str.end(), '\r', ' ');

    return str;
}

bool DataStorage::save(const Warehouse& wh) {
    std::ofstream fProd("products.tmp");
    std::ofstream fSup("supplies.tmp");
    std::ofstream fSale("sales.tmp");

    // Проверяем открытие всех файлов.
    if (!fProd.is_open() || !fSup.is_open() || !fSale.is_open()) {
        return false;
    }

    // Сохраняем товары.
    for (const auto& p : wh.products) {
        fProd << p.getId() << ";"
            << sanitize(p.getName()) << ";"
            << p.getPurchasePrice() << ";"
            << p.getBasePrice() << ";"
            << p.getQuantity() << ";"
            << p.getHoursLeft() << "\n";
    }

    // Сохраняем историю поставок.
    for (const auto& s : wh.supplyHistory) {
        fSup << sanitize(s.supplier) << ";"
            << sanitize(s.productName) << ";"
            << s.quantity << ";"
            << s.purchasePrice << ";"
            << s.totalSupplyCost << "\n";
    }

    // Сохраняем историю продаж и списаний.
    for (const auto& s : wh.salesHistory) {
        fSale << sanitize(s.operationType) << ";"
            << s.saleId << ";"
            << sanitize(s.customer) << ";"
            << sanitize(s.productName) << ";"
            << s.quantity << ";"
            << s.unitSellPrice << ";"
            << s.unitPurchasePrice << ";"
            << s.totalBatchRevenue << ";"
            << s.totalBatchCost << "\n";
    }

    // Принудительно записываем буферы и проверяем результат.
    fProd.flush();
    fSup.flush();
    fSale.flush();

    bool success = fProd.good() && fSup.good() && fSale.good();

    fProd.close();
    fSup.close();
    fSale.close();

    if (!success) {
        std::filesystem::remove("products.tmp");
        std::filesystem::remove("supplies.tmp");
        std::filesystem::remove("sales.tmp");
        return false;
    }

    try {
        // Заменяем основные файлы временными.
        std::filesystem::remove("products.csv");
        std::filesystem::remove("supplies.csv");
        std::filesystem::remove("sales.csv");

        std::filesystem::rename("products.tmp", "products.csv");
        std::filesystem::rename("supplies.tmp", "supplies.csv");
        std::filesystem::rename("sales.tmp", "sales.csv");
    }
    catch (const std::filesystem::filesystem_error&) {
        // Удаляем оставшиеся временные файлы.
        std::filesystem::remove("products.tmp");
        std::filesystem::remove("supplies.tmp");
        std::filesystem::remove("sales.tmp");
        return false;
    }

    return true;
}

bool DataStorage::load(Warehouse& wh) {
    if (!std::filesystem::exists("products.csv")) {
        return false;
    }

    std::ifstream fProd("products.csv");
    std::ifstream fSup("supplies.csv");
    std::ifstream fSale("sales.csv");

    if (!fProd.is_open() || !fSup.is_open() || !fSale.is_open()) {
        return false;
    }


    wh.products.clear();
    wh.supplyHistory.clear();
    wh.salesHistory.clear();


    //product
    std::string line;
    int maxProdId = 0;
    while (std::getline(fProd, line)) {
        auto parts = split(line, ';');
        if (parts.size() < 6) continue;
        try {
            int id = std::stoi(parts[0]);
            if (id <= 0) continue;

            std::string name = parts[1];
            double buyPrice = std::stod(parts[2]);
            double sellPrice = std::stod(parts[3]);
            int qty = std::stoi(parts[4]);
            int hours = std::stoi(parts[5]);

            wh.products.emplace_back(id, name, buyPrice, sellPrice, qty, hours);
            if (id > maxProdId) maxProdId = id;
        }
        catch (const std::exception&) {
            continue; // Пропускаем повреждённую или устаревшую строку
        }
    }
    wh.nextProductId = maxProdId + 1;

    //supply
    while (std::getline(fSup, line)) {
        auto parts = split(line, ';');
        if (parts.size() < 5) continue;
        try {
            wh.supplyHistory.push_back({
                parts[0],
                parts[1],
                std::stoi(parts[2]),
                std::stod(parts[3]),
                std::stod(parts[4])
                });
        }
        catch (const std::exception&) {
            continue;
        }
    }


    //sale
    int maxSaleId = 0;
    while (std::getline(fSale, line)) {
        auto parts = split(line, ';');
        try {
            if (parts.size() >= 9) {
                // Новый формат
                int id = std::stoi(parts[1]);
                if (id <= 0) continue;

                wh.salesHistory.push_back({
                    parts[0],                  // operationType
                    id,                        // saleId
                    parts[2],                  // customer
                    parts[3],                  // productName
                    std::stoi(parts[4]),       // quantity
                    std::stod(parts[5]),       // unitSellPrice
                    std::stod(parts[6]),       // unitPurchasePrice
                    std::stod(parts[7]),       // totalBatchRevenue
                    std::stod(parts[8])        // totalBatchCost
                    });

                if (id > maxSaleId) maxSaleId = id;
            }
            else if (parts.size() >= 8) {
                // Старый формат: считаем записи продажами
                int id = std::stoi(parts[0]);

                wh.salesHistory.push_back({
                    "Продажа",
                    id,
                    parts[1],
                    parts[2],
                    std::stoi(parts[3]),
                    std::stod(parts[4]),
                    std::stod(parts[5]),
                    std::stod(parts[6]),
                    std::stod(parts[7])
                    });

                if (id > maxSaleId) maxSaleId = id;
            }
        }
        catch (const std::exception&) {
            continue;
        }
    }

    wh.nextSaleId = maxSaleId + 1;

    return true;
}
