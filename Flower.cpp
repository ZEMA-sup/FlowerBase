#include <algorithm>
#include <utility>
#include "Flower.h"


Flower::Flower(int id, std::string name, double purchasePrice, double sellPrice, int qty, int hoursLeft)
    : id(id), name(std::move(name)), purchasePrice(purchasePrice),
    basePrice(sellPrice), quantity(qty), hoursLeft(hoursLeft) {
}

double Flower::getActualPrice() const {
    if (hoursLeft <= 0) return 0.0;
    if (hoursLeft <= 24) return basePrice * 0.7; // Авто-скидка 30%
    return basePrice;
}

int Flower::getUrgencyLevel() const {
    if (hoursLeft <= 0) return 2;
    if (hoursLeft <= 24) return 1;
    return 0;
}

std::string Flower::getStatusText() const {
    if (hoursLeft <= 0) return "Просрочено (списать)";
    if (hoursLeft <= 24) return "Скидка 30%! Осталось " + std::to_string(hoursLeft) + " ч.";
    return "Свежий (" + std::to_string(hoursLeft) + " ч.)";
}

int Flower::getId() const { return id; }
const std::string& Flower::getName() const { return name; }
double Flower::getPurchasePrice() const { return purchasePrice; }
double Flower::getBasePrice() const { return basePrice; }
int Flower::getQuantity() const { return quantity; }
int Flower::getHoursLeft() const { return hoursLeft; }

void Flower::changeQuantity(int delta) {
    quantity = std::max(0, quantity + delta);
}
