#include <algorithm>
#include <cmath>
#include "Warehouse.h"
#include "DataStorage.h"

Warehouse::Warehouse() {
    loadAll();
}

Warehouse::~Warehouse() {
    saveAll();
}

void Warehouse::saveAll() const {
    DataStorage::save(*this);
}

void Warehouse::loadAll() {
    if (!DataStorage::load(*this)) {
        registerSupply("FloraOpt", "Роза Эквадор (красная)", 60, 140.0, 250.0, 72);
        registerSupply("HollandImport", "Тюльпан желтый", 50, 65.0, 120.0, 18);
        registerSupply("АгроМир", "Хризантема кустовая", 20, 95.0, 180.0, 0);
        registerSupply("FloraOpt", "Пион розовый", 35, 220.0, 390.0, 60);
    }
}

std::vector<Flower>& Warehouse::getProducts() { return products; }
const std::vector<Flower>& Warehouse::getProducts() const { return products; }
const std::vector<SaleRecord>& Warehouse::getSalesHistory() const { return salesHistory; }
const std::vector<SupplyRecord>& Warehouse::getSupplyHistory() const { return supplyHistory; }

Flower* Warehouse::findProductById(int id) {
    for (auto& p : products) {
        if (p.getId() == id) return &p;
    }
    return nullptr;
}

const Flower* Warehouse::findProductById(int id) const {
    for (const auto& p : products) {
        if (p.getId() == id) return &p;
    }
    return nullptr;
}

void Warehouse::addFlower(const std::string& name, double buyPrice, double sellPrice, int qty, int hours) {
    for (auto& p : products) {
        if (p.getName() == name && p.getUrgencyLevel() < 2 &&
            std::abs(p.getBasePrice() - sellPrice) < 0.01 &&
            std::abs(p.getPurchasePrice() - buyPrice) < 0.01) {
            p.changeQuantity(qty);
            return;
        }
    }
    products.emplace_back(nextProductId++, name, buyPrice, sellPrice, qty, hours);
}

void Warehouse::registerSupply(const std::string& supplier, const std::string& flowerName,
    int qty, double buyPrice, double sellPrice, int hours) {
    if (qty <= 0 || flowerName.empty()) return;
    addFlower(flowerName, buyPrice, sellPrice, qty, hours);
    supplyHistory.push_back({
        supplier.empty() ? "Без названия" : supplier,
        flowerName,
        qty,
        buyPrice,
        buyPrice * qty
        });
    saveAll();
}

void Warehouse::registerSale(const std::string& customer, const std::vector<std::pair<int, int>>& cart) {
    if (cart.empty()) return;
    std::string clientName = customer.empty() ? "Розничный покупатель" : customer;
    for (const auto& [productId, qty] : cart) {
        const Flower* p = findProductById(productId);
        if (!p) continue;
        double sellP = p->getActualPrice();
        double buyP = p->getPurchasePrice();
        salesHistory.push_back({
            nextSaleId++,
            clientName,
            p->getName(),
            qty,
            sellP,
            buyP,
            sellP * qty,
            buyP * qty
            });
    }
    saveAll();
}

void Warehouse::writeOffExpired() {
    products.erase(
        std::remove_if(products.begin(), products.end(),
            [](const Flower& p) { return p.getUrgencyLevel() == 2 || p.getQuantity() == 0; }),
        products.end()
    );
    saveAll();
}

double Warehouse::getTotalRevenue() const {
    double sum = 0.0;
    for (const auto& s : salesHistory) sum += s.totalBatchRevenue;
    return sum;
}

double Warehouse::getTotalExpenses() const {
    double sum = 0.0;
    for (const auto& sup : supplyHistory) sum += sup.totalSupplyCost;
    return sum;
}

double Warehouse::getNetProfit() const {
    return getTotalRevenue() - getTotalExpenses();
}

std::map<std::string, std::pair<int, double>> Warehouse::getSalesByFlowerType() const {
    std::map<std::string, std::pair<int, double>> summary;
    for (const auto& s : salesHistory) {
        summary[s.productName].first += s.quantity;
        summary[s.productName].second += s.totalBatchRevenue;
    }
    return summary;
}
