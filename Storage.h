#pragma once
#include <fstream>
#include <sstream>
#include <filesystem>
#include "Models.h"

class DataStorage {
private:
    static std::vector<std::string> split(const std::string& line, char delimiter) {
        std::vector<std::string> tokens;
        std::stringstream ss(line);
        std::string item;
        while (std::getline(ss, item, delimiter)) {
            tokens.push_back(item);
        }
        return tokens;
    }

    // Заменяем возможные ';' в вводе пользователя, чтобы не сломать формат CSV
    static std::string sanitize(std::string str) {
        std::replace(str.begin(), str.end(), ';', ',');
        return str;
    }

public:
    static void save(const Warehouse& wh) {
        // 1. Сохранение товаров склада
        std::ofstream fProd("products.csv");
        if (fProd.is_open()) {
            for (const auto& p : wh.products) {
                fProd << p->getCategoryName() << ";"
                    << p->getId() << ";"
                    << sanitize(p->getName()) << ";"
                    << p->getBasePrice() << ";"
                    << p->getQuantity() << ";"
                    << p->getExtraParam() << "\n";
            }
        }

        // 2. Сохранение поставок
        std::ofstream fSup("supplies.csv");
        if (fSup.is_open()) {
            for (const auto& s : wh.supplyHistory) {
                fSup << sanitize(s.supplier) << ";"
                    << sanitize(s.productName) << ";"
                    << s.quantity << ";"
                    << s.purchasePrice << "\n";
            }
        }

        // 3. Сохранение продаж
        std::ofstream fSale("sales.csv");
        if (fSale.is_open()) {
            for (const auto& s : wh.salesHistory) {
                fSale << s.saleId << ";"
                    << sanitize(s.customer) << ";"
                    << sanitize(s.productName) << ";"
                    << s.quantity << ";"
                    << s.unitPrice << ";"
                    << s.totalBatchPrice << "\n";
            }
        }
    }

    static bool load(Warehouse& wh) {
        if (!std::filesystem::exists("products.csv")) {
            return false; // Файла ещё нет (первый запуск)
        }

        wh.products.clear();
        wh.supplyHistory.clear();
        wh.salesHistory.clear();

        // 1. Загрузка товаров
        std::ifstream fProd("products.csv");
        std::string line;
        int maxProdId = 0;
        while (std::getline(fProd, line)) {
            auto parts = split(line, ';');
            if (parts.size() < 6) continue;
            std::string type = parts[0];
            int id = std::stoi(parts[1]);
            std::string name = parts[2];
            double price = std::stod(parts[3]);
            int qty = std::stoi(parts[4]);
            int extra = std::stoi(parts[5]);

            if (type == "Срезка") {
                wh.products.push_back(std::make_unique<CutFlower>(id, name, price, qty, extra));
            }
            else {
                wh.products.push_back(std::make_unique<PottedPlant>(id, name, price, qty, extra));
            }
            if (id > maxProdId) maxProdId = id;
        }
        wh.nextProductId = maxProdId + 1;

        // 2. Загрузка поставок
        std::ifstream fSup("supplies.csv");
        while (std::getline(fSup, line)) {
            auto parts = split(line, ';');
            if (parts.size() < 4) continue;
            wh.supplyHistory.push_back({ parts[0], parts[1], std::stoi(parts[2]), std::stod(parts[3]) });
        }

        // 3. Загрузка продаж
        std::ifstream fSale("sales.csv");
        int maxSaleId = 0;
        while (std::getline(fSale, line)) {
            auto parts = split(line, ';');
            if (parts.size() < 6) continue;
            int id = std::stoi(parts[0]);
            wh.salesHistory.push_back({ id, parts[1], parts[2], std::stoi(parts[3]), std::stod(parts[4]), std::stod(parts[5]) });
            if (id > maxSaleId) maxSaleId = id;
        }
        wh.nextSaleId = maxSaleId + 1;

        return true;
    }
};

// Реализация методов Warehouse
inline Warehouse::Warehouse() {
    loadAll();
}

inline Warehouse::~Warehouse() {
    saveAll();
}

inline void Warehouse::saveAll() const {
    DataStorage::save(*this);
}

inline void Warehouse::loadAll() {
    if (!DataStorage::load(*this)) {
        // Стартовые данные, если запуск первый
        addCutFlower("Роза Эквадор (красная)", 250.0, 50, 72);
        addCutFlower("Тюльпан желтый", 120.0, 40, 18);
        addCutFlower("Хризантема кустовая", 180.0, 15, 0);
        addPottedPlant("Орхидея Фаленопсис", 1500.0, 10, 12);
        saveAll();
    }
}
