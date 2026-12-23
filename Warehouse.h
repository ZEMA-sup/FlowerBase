#pragma once
#include <string>
#include <vector>
#include <map>
#include <utility>
#include "Flower.h"
#include "Records.h"

class Warehouse {
private:
    std::vector<Flower> products;
    std::vector<SaleRecord> salesHistory;
    std::vector<SupplyRecord> supplyHistory;
    int nextProductId = 1;
    int nextSaleId = 1;

    friend class DataStorage;

public:
    Warehouse();
    ~Warehouse();

    void saveAll() const;
    void loadAll();

    std::vector<Flower>& getProducts();
    const std::vector<Flower>& getProducts() const;
    const std::vector<SaleRecord>& getSalesHistory() const;
    const std::vector<SupplyRecord>& getSupplyHistory() const;

    void addFlower(const std::string& name, double buyPrice, double sellPrice, int qty, int hours);
    void registerSupply(const std::string& supplier, const std::string& flowerName,
        int qty, double buyPrice, double sellPrice, int hours);
    void registerSale(const std::string& customer, const std::vector<std::pair<int, int>>& cart);
    void writeOffExpired();

    Flower* findProductById(int id);
    const Flower* findProductById(int id) const;

    double getTotalRevenue() const;
    double getTotalExpenses() const;
    double getNetProfit() const;
    std::map<std::string, std::pair<int, double>> getSalesByFlowerType() const;
};
