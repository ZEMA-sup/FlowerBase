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

bool Warehouse::saveAll() const {
    return DataStorage::save(*this);
}

void Warehouse::loadAll() {
    if (!DataStorage::load(*this)) {
        registerSupply("FloraOpt", "Роза Эквадор (красная)", 60, 140.0, 250.0, 72);
        registerSupply("HollandImport", "Тюльпан желтый", 50, 65.0, 120.0, 18);
        registerSupply("АгроМир", "Хризантема кустовая", 20, 95.0, 180.0, 0);
        registerSupply("FloraOpt", "Пион розовый", 35, 220.0, 390.0, 60);
    }
}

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
    if (qty <= 0 || name.empty()) return;

    products.emplace_back(
        nextProductId++,
        name,
        buyPrice,
        sellPrice,
        qty,
        hours
    );
}

void Warehouse::registerSupply(const std::string& supplier, const std::string& flowerName,
    int qty, double buyPrice, double sellPrice, int hours) {
    if (qty <= 0 || flowerName.empty() || buyPrice < 0 || sellPrice < 0 || hours < 0) return;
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

bool Warehouse::registerSale(const std::string& customer, const std::vector<std::pair<int, int>>& cart){
    if (cart.empty()) return false;

    // Суммируем количество по каждому товару.
    std::map<int, int> requested;

    for (const auto& [productId, qty] : cart) {
        if (qty <= 0) return false;

        requested[productId] += qty;
    }

    //проверяем все позиции.
    for (const auto& [productId, qty] : requested) {
        const Flower* p = findProductById(productId);

        if (!p || p->getUrgencyLevel() == 2 ||
            qty > p->getQuantity()) {
            return false;
        }
    }

    std::string clientName = customer.empty()
        ? "Розничный покупатель"
        : customer;

    size_t oldHistorySize = salesHistory.size();
    int oldNextSaleId = nextSaleId;

    // Только после успешной проверки списываем товары.
    for (const auto& [productId, qty] : requested) {
        Flower* p = findProductById(productId);
        p->changeQuantity(-qty);
    }

    // Записываем историю продаж.
    for (const auto& [productId, qty] : cart) {
        const Flower* p = findProductById(productId);

        double sellP = p->getActualPrice();
        double buyP = p->getPurchasePrice();

        salesHistory.push_back({
            "Продажа",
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

    if (!saveAll()) {
        // Возвращаем товары на склад.
        for (const auto& [productId, qty] : requested) {
            Flower* p = findProductById(productId);
            if (p) {
                p->changeQuantity(qty);
            }
        }

        // Отменяем добавленные записи.
        salesHistory.resize(oldHistorySize);
        nextSaleId = oldNextSaleId;

        return false;
    }

    return true;
}

void Warehouse::writeOffExpired() {
    auto it = products.begin();

    while (it != products.end()) {
        if (it->getUrgencyLevel() == 2) {

            int quantity = it->getQuantity();
            double buyPrice = it->getPurchasePrice();

            // Записываем списание в историю.
            salesHistory.push_back({
                "Списание",
                nextSaleId++,
                "Склад",
                it->getName(),
                quantity,
                0.0,
                buyPrice,
                0.0,
                buyPrice * quantity
                });

            // Удаляем просроченную партию.
            it = products.erase(it);
        }
        else if (it->getQuantity() == 0) {
            // Партии с нулевым остатком удаляем без записи списания.
            it = products.erase(it);
        }
        else {
            ++it;
        }
    }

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
        if (s.operationType != "Продажа") continue;

        summary[s.productName].first += s.quantity;
        summary[s.productName].second += s.totalBatchRevenue;
    }
    return summary;
}
