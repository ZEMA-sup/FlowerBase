#pragma once
#include <string>

class Flower {
private:
    int id;
    std::string name;
    double purchasePrice; // Цена закупки
    double basePrice;     // Базовая цена продажи
    int quantity;
    int hoursLeft;        // Осталось часов свежести

public:
    Flower(int id, std::string name, double purchasePrice, double sellPrice, int qty, int hoursLeft);

    double getActualPrice() const;
    int getUrgencyLevel() const; // 0 - норма, 1 - уценка 30%, 2 - просрочено
    std::string getStatusText() const;

    int getId() const;
    const std::string& getName() const;
    double getPurchasePrice() const;
    double getBasePrice() const;
    int getQuantity() const;
    int getHoursLeft() const;

    void changeQuantity(int delta);
};
