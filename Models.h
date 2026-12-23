#pragma once
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <map>

// Базовый абстрактный класс товара
class Product {
protected:
    int id;
    std::string name;
    double basePrice;
    int quantity;

public:
    Product(int id, std::string name, double price, int qty)
        : id(id), name(std::move(name)), basePrice(price), quantity(qty) {
    }

    virtual ~Product() = default;

    virtual double getActualPrice() const = 0;
    virtual std::string getStatusText() const = 0;
    virtual int getUrgencyLevel() const = 0;
    virtual std::string getCategoryName() const = 0;
    virtual int getExtraParam() const = 0; // Часы свежести или диаметр горшка (для сохранения)

    int getId() const { return id; }
    std::string getName() const { return name; }
    double getBasePrice() const { return basePrice; }
    int getQuantity() const { return quantity; }
    void changeQuantity(int delta) { quantity = std::max(0, quantity + delta); }
};

// Срезанные цветы
class CutFlower : public Product {
private:
    int hoursLeft;

public:
    CutFlower(int id, std::string name, double price, int qty, int hoursLeft)
        : Product(id, std::move(name), price, qty), hoursLeft(hoursLeft) {
    }

    double getActualPrice() const override {
        if (hoursLeft <= 0) return 0.0;
        if (hoursLeft <= 24) return basePrice * 0.7;
        return basePrice;
    }

    int getUrgencyLevel() const override {
        if (hoursLeft <= 0) return 2;
        if (hoursLeft <= 24) return 1;
        return 0;
    }

    std::string getStatusText() const override {
        if (hoursLeft <= 0) return "Просрочено (списать)";
        if (hoursLeft <= 24) return "Уценка 30%! Осталось " + std::to_string(hoursLeft) + " ч.";
        return "Свежий (" + std::to_string(hoursLeft) + " ч.)";
    }

    std::string getCategoryName() const override { return "Срезка"; }
    int getExtraParam() const override { return hoursLeft; }
};

// Горшечные растения
class PottedPlant : public Product {
private:
    int potSizeCm;

public:
    PottedPlant(int id, std::string name, double price, int qty, int potSize)
        : Product(id, std::move(name), price, qty), potSizeCm(potSize) {
    }

    double getActualPrice() const override { return basePrice; }
    int getUrgencyLevel() const override { return 0; }
    std::string getStatusText() const override {
        return "Горшок " + std::to_string(potSizeCm) + " см";
    }
    std::string getCategoryName() const override { return "Горшечное"; }
    int getExtraParam() const override { return potSizeCm; }
};

struct SaleRecord {
    int saleId;
    std::string customer;
    std::string productName;
    int quantity;
    double unitPrice;
    double totalBatchPrice;
};

struct SupplyRecord {
    std::string supplier;
    std::string productName;
    int quantity;
    double purchasePrice;
};

class Warehouse {
private:
    std::vector<std::unique_ptr<Product>> products;
    std::vector<SaleRecord> salesHistory;
    std::vector<SupplyRecord> supplyHistory;
    int nextProductId = 1;
    int nextSaleId = 1;

    friend class DataStorage; // Разрешаем классу хранения прямой доступ при загрузке

public:
    Warehouse();
    ~Warehouse();

    void saveAll() const;
    void loadAll();

    const std::vector<std::unique_ptr<Product>>& getProducts() const { return products; }
    const std::vector<SaleRecord>& getSalesHistory() const { return salesHistory; }
    const std::vector<SupplyRecord>& getSupplyHistory() const { return supplyHistory; }

    void addCutFlower(const std::string& name, double price, int qty, int hours) {
        for (auto& p : products) {
            if (p->getName() == name && p->getUrgencyLevel() < 2) {
                p->changeQuantity(qty);
                return;
            }
        }
        products.push_back(std::make_unique<CutFlower>(nextProductId++, name, price, qty, hours));
    }

    void addPottedPlant(const std::string& name, double price, int qty, int potSize) {
        for (auto& p : products) {
            if (p->getName() == name) {
                p->changeQuantity(qty);
                return;
            }
        }
        products.push_back(std::make_unique<PottedPlant>(nextProductId++, name, price, qty, potSize));
    }

    void registerSupply(const std::string& supplier, const std::string& flowerName,
        int qty, double sellPrice, int hoursOrPot, bool isCutFlower) {
        if (qty <= 0 || flowerName.empty()) return;
        if (isCutFlower) addCutFlower(flowerName, sellPrice, qty, hoursOrPot);
        else addPottedPlant(flowerName, sellPrice, qty, hoursOrPot);

        supplyHistory.push_back({ supplier.empty() ? "Без названия" : supplier, flowerName, qty, sellPrice * 0.6 });
        saveAll();
    }

    void registerSale(const std::string& customer, const std::vector<std::pair<Product*, int>>& cart) {
        if (cart.empty()) return;
        std::string clientName = customer.empty() ? "Розничный покупатель" : customer;
        for (const auto& item : cart) {
            Product* p = item.first;
            int qty = item.second;
            double price = p->getActualPrice();
            salesHistory.push_back({ nextSaleId++, clientName, p->getName(), qty, price, price * qty });
        }
        saveAll();
    }

    void writeOffExpired() {
        products.erase(
            std::remove_if(products.begin(), products.end(),
                [](const std::unique_ptr<Product>& p) { return p->getUrgencyLevel() == 2 || p->getQuantity() == 0; }),
            products.end()
        );
        saveAll();
    }

    double getTotalRevenue() const {
        double sum = 0.0;
        for (const auto& s : salesHistory) sum += s.totalBatchPrice;
        return sum;
    }

    std::map<std::string, std::pair<int, double>> getSalesByFlowerType() const {
        std::map<std::string, std::pair<int, double>> summary;
        for (const auto& s : salesHistory) {
            summary[s.productName].first += s.quantity;
            summary[s.productName].second += s.totalBatchPrice;
        }
        return summary;
    }
};
