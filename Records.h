#pragma once
#include <string>

// Запись о продаже партии цветов
struct SaleRecord {
    std::string operationType;
    int saleId;
    std::string customer;
    std::string productName;
    int quantity;
    double unitSellPrice;
    double unitPurchasePrice;
    double totalBatchRevenue;
    double totalBatchCost;
};

// Запись о поставке (затраты на закупку)
struct SupplyRecord {
    std::string supplier;
    std::string productName;
    int quantity;
    double purchasePrice;
    double totalSupplyCost;
};
