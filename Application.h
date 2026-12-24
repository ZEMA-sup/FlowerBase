#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <utility>
#include <optional>
#include "Warehouse.h"
#include "Button.h"
#include "TextBox.h"

enum class Tab { Warehouse, Supply, Sales, Reports };

class Application {
private:
    sf::RenderWindow window;
    sf::Font font;
    Warehouse warehouse;
    Tab currentTab = Tab::Warehouse;

    // Навигация (вкладки)
    std::optional<Button> tabWarehouse;
    std::optional<Button> tabSupply;
    std::optional<Button> tabSales;
    std::optional<Button> tabReports;

    // Вкладка 1: Склад
    std::optional<Button> btnWriteOff;

    // Вкладка 2: Поставка
    std::optional<TextBox> inputSupplier;
    std::optional<TextBox> inputFlowerName;
    std::optional<TextBox> inputBuyPrice;
    std::optional<TextBox> inputSellPrice;
    std::optional<TextBox> inputQty;
    std::optional<TextBox> inputHours;
    std::optional<Button> btnConfirmSupply;
    std::string supplyStatusMsg;

    // Вкладка 3: Продажа
    int selectedProductId = -1;
    std::optional<TextBox> inputSaleQty;
    std::optional<Button> btnAddToCart;
    std::string saleErrorMsg;
    std::optional<TextBox> inputCustomer;
    std::vector<std::pair<int, int>> currentCart;
    std::optional<Button> btnConfirmSale;

    void processEvents();
    void handleTextEntered(char32_t unicode);
    void handleMouseClick(sf::Vector2f mPos);
    void handleSupplyClick(sf::Vector2f mPos);
    void handleSalesClick(sf::Vector2f mPos);

    void render();
    void renderTopBar();
    void renderWarehouseTab();
    void renderSupplyTab();
    void renderSalesTab();
    void renderReportsTab();

public:
    Application();
    void run();
};
