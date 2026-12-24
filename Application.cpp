#include "Application.h"
#include <stdexcept>

Application::Application()
    : window(sf::VideoMode({ 1120, 740 }), toSfString("ИС «Флорист-Контроль»: Учёт базы срезанных цветов"))
{
    window.setFramerateLimit(60);

    if (!font.openFromFile("arial.ttf")) {
        throw std::runtime_error("Не удалось загрузить arial.ttf! Положите его в папку с проектом.");
    }


    tabWarehouse.emplace(font, "1. Склад", sf::Vector2f{ 20.f, 15.f }, sf::Vector2f{ 255.f, 45.f });
    tabSupply.emplace(font, "2. Поставка", sf::Vector2f{ 290.f, 15.f }, sf::Vector2f{ 255.f, 45.f });
    tabSales.emplace(font, "3. Продажа", sf::Vector2f{ 560.f, 15.f }, sf::Vector2f{ 255.f, 45.f });
    tabReports.emplace(font, "4. Отчёты", sf::Vector2f{ 830.f, 15.f }, sf::Vector2f{ 270.f, 45.f });

    btnWriteOff.emplace(font, "Списать просрочку", sf::Vector2f{ 850.f, 80.f }, sf::Vector2f{ 250.f, 40.f }, sf::Color(200, 60, 60));

    inputSupplier.emplace(font, "Поставщик (например: FloraOpt)", sf::Vector2f{ 40.f, 130.f }, sf::Vector2f{ 430.f, 40.f });
    inputFlowerName.emplace(font, "Вид / Название цветка", sf::Vector2f{ 40.f, 190.f }, sf::Vector2f{ 430.f, 40.f });
    inputBuyPrice.emplace(font, "Цена закупки (руб.)", sf::Vector2f{ 40.f, 250.f }, sf::Vector2f{ 205.f, 40.f }, true);
    inputSellPrice.emplace(font, "Цена продажи (руб.)", sf::Vector2f{ 265.f, 250.f }, sf::Vector2f{ 205.f, 40.f }, true);
    inputQty.emplace(font, "Количество (шт.)", sf::Vector2f{ 40.f, 310.f }, sf::Vector2f{ 205.f, 40.f }, true);
    inputHours.emplace(font, "Срок годности (ч.)", sf::Vector2f{ 265.f, 310.f }, sf::Vector2f{ 205.f, 40.f }, true);
    btnConfirmSupply.emplace(font, "Оформить поставку на склад", sf::Vector2f{ 40.f, 375.f }, sf::Vector2f{ 430.f, 50.f }, sf::Color(46, 125, 50));

    inputSaleQty.emplace(font, "Кол-во (шт.)", sf::Vector2f{ 640.f, 175.f }, sf::Vector2f{ 180.f, 40.f }, true);
    btnAddToCart.emplace(font, "Добавить в заказ", sf::Vector2f{ 835.f, 175.f }, sf::Vector2f{ 245.f, 40.f }, sf::Color(52, 110, 180));
    inputCustomer.emplace(font, "Покупатель / Магазин (необязательно)", sf::Vector2f{ 640.f, 230.f }, sf::Vector2f{ 440.f, 40.f });
    btnConfirmSale.emplace(font, "Оформить продажу", sf::Vector2f{ 640.f, 660.f }, sf::Vector2f{ 440.f, 50.f }, sf::Color(46, 125, 50));
}

void Application::run() {
    while (window.isOpen()) {
        processEvents();
        render();
    }
}

void Application::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        else if (const auto* textEv = event->getIf<sf::Event::TextEntered>()) {
            handleTextEntered(textEv->unicode);
        }
        else if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseBtn->button == sf::Mouse::Button::Left) {
                sf::Vector2f mPos(static_cast<float>(mouseBtn->position.x),
                    static_cast<float>(mouseBtn->position.y));
                handleMouseClick(mPos);
            }
        }
    }
}

void Application::handleTextEntered(char32_t unicode) {
    if (currentTab == Tab::Supply) {
        inputSupplier->handleTextEntered(unicode);
        inputFlowerName->handleTextEntered(unicode);
        inputBuyPrice->handleTextEntered(unicode);
        inputSellPrice->handleTextEntered(unicode);
        inputQty->handleTextEntered(unicode);
        inputHours->handleTextEntered(unicode);
    }
    else if (currentTab == Tab::Sales) {
        inputSaleQty->handleTextEntered(unicode);
        inputCustomer->handleTextEntered(unicode);
    }
}

void Application::handleMouseClick(sf::Vector2f mPos) {
    if (tabWarehouse->isClicked(mPos)) currentTab = Tab::Warehouse;
    else if (tabSupply->isClicked(mPos)) currentTab = Tab::Supply;
    else if (tabSales->isClicked(mPos)) currentTab = Tab::Sales;
    else if (tabReports->isClicked(mPos)) currentTab = Tab::Reports;

    if (currentTab == Tab::Warehouse && btnWriteOff->isClicked(mPos)) {
        selectedProductId = -1;
        warehouse.writeOffExpired();
    }
    else if (currentTab == Tab::Supply) {
        handleSupplyClick(mPos);
    }
    else if (currentTab == Tab::Sales) {
        handleSalesClick(mPos);
    }
}

void Application::handleSupplyClick(sf::Vector2f mPos) {
    inputSupplier->handleClick(mPos);
    inputFlowerName->handleClick(mPos);
    inputBuyPrice->handleClick(mPos);
    inputSellPrice->handleClick(mPos);
    inputQty->handleClick(mPos);
    inputHours->handleClick(mPos);

    if (btnConfirmSupply->isClicked(mPos)) {
        if (!inputFlowerName->value.empty() && !inputQty->value.empty() &&
            !inputBuyPrice->value.empty() && !inputSellPrice->value.empty()) {
            try {
                int qty = std::stoi(inputQty->value);
                double buyP = std::stod(inputBuyPrice->value);
                double sellP = std::stod(inputSellPrice->value);
                int hours = inputHours->value.empty() ? 72 : std::stoi(inputHours->value);

                warehouse.registerSupply(inputSupplier->value, inputFlowerName->value, qty, buyP, sellP, hours);
                supplyStatusMsg = "Поставка принята! Затраты учтены в отчёте.";
                inputFlowerName->clear();
                inputBuyPrice->clear();
                inputSellPrice->clear();
                inputQty->clear();
                inputHours->clear();
            }
            catch (...) {
                supplyStatusMsg = "Ошибка: введите корректные числа!";
            }
        }
        else {
            supplyStatusMsg = "Ошибка: заполните вид, цены и количество!";
        }
    }
}

void Application::handleSalesClick(sf::Vector2f mPos) {
    inputSaleQty->handleClick(mPos);
    inputCustomer->handleClick(mPos);

    const auto& products = warehouse.getProducts();
    for (size_t i = 0; i < products.size(); ++i) {
        sf::FloatRect itemBounds({ 30.f, 130.f + i * 72.f }, { 580.f, 62.f });
        if (itemBounds.contains(mPos)) {
            if (products[i].getUrgencyLevel() < 2) {
                selectedProductId = products[i].getId();
                saleErrorMsg.clear();
            }
            else {
                saleErrorMsg = "Этот цветок просрочен, продажа запрещена!";
            }
        }
    }

    if (btnAddToCart->isClicked(mPos)) {
        Flower* sel = warehouse.findProductById(selectedProductId);
        if (!sel) {
            saleErrorMsg = "Сначала выберите вид цветка слева!";
        }
        else if (inputSaleQty->value.empty()) {
            saleErrorMsg = "Укажите количество цветов!";
        }
        else {
            try {
                int reqQty = std::stoi(inputSaleQty->value);

                int alreadyInCart = 0;

                for (const auto& item : currentCart) {
                    if (item.first == selectedProductId) {
                        alreadyInCart += item.second;
                    }
                }

                int availableQty = sel->getQuantity() - alreadyInCart;

                if (reqQty <= 0) {
                    saleErrorMsg = "Количество должно быть больше 0!";
                }
                else if (reqQty > availableQty) {
                    saleErrorMsg = "Недостаточно на складе! Доступно для заказа: " +
                        std::to_string(std::max(0, availableQty)) + " шт.";
                }
                else {
                    bool found = false;

                    for (auto& c : currentCart) {
                        if (c.first == selectedProductId) {
                            c.second += reqQty;
                            found = true;
                            break;
                        }
                    }

                    if (!found) {
                        currentCart.push_back({ selectedProductId, reqQty });
                    }

                    inputSaleQty->clear();
                    saleErrorMsg.clear();
                
                }
            }
            catch (...) {
                saleErrorMsg = "Ошибка: введите целое число!";
            }
        }
    }

    for (size_t i = 0; i < currentCart.size(); ++i) {
        sf::FloatRect delBtnBounds({ 1035.f, 292.f + i * 36.f }, { 32.f, 28.f });

        if (delBtnBounds.contains(mPos)) {
            currentCart.erase(currentCart.begin() + i);
            break;
        }
    }

    if (btnConfirmSale->isClicked(mPos)) {
        if (currentCart.empty()) {
            saleErrorMsg = "Корзина пуста! Добавьте товары перед оформлением.";
        }
        else if (warehouse.registerSale(inputCustomer->value, currentCart)) {
            currentCart.clear();
            inputCustomer->clear();
            saleErrorMsg.clear();
        }
        else {
            saleErrorMsg = "Не удалось оформить продажу! Проверьте остатки и сроки годности.";
        }
    }
}

void Application::render() {
    window.clear(sf::Color(240, 242, 245));
    renderTopBar();

    switch (currentTab) {
    case Tab::Warehouse: renderWarehouseTab(); break;
    case Tab::Supply:    renderSupplyTab();    break;
    case Tab::Sales:     renderSalesTab();     break;
    case Tab::Reports:   renderReportsTab();   break;
    }

    window.display();
}

void Application::renderTopBar() {
    tabWarehouse->setSelected(currentTab == Tab::Warehouse);
    tabSupply->setSelected(currentTab == Tab::Supply);
    tabSales->setSelected(currentTab == Tab::Sales);
    tabReports->setSelected(currentTab == Tab::Reports);

    sf::RectangleShape topBar({ 1120.f, 70.f });
    topBar.setFillColor(sf::Color(225, 229, 235));
    window.draw(topBar);

    tabWarehouse->draw(window);
    tabSupply->draw(window);
    tabSales->draw(window);
    tabReports->draw(window);
}

void Application::renderWarehouseTab() {
    sf::Text header(font, toSfString("Склад срезанных цветов"), 22);
    header.setFillColor(sf::Color(30, 30, 30));
    header.setPosition({ 30.f, 85.f });
    window.draw(header);

    btnWriteOff->draw(window);

    const auto& products = warehouse.getProducts();
    for (size_t i = 0; i < products.size(); ++i) {
        const Flower& p = products[i];
        sf::RectangleShape row({ 1070.f, 65.f });
        row.setPosition({ 30.f, 140.f + i * 75.f });
        row.setFillColor(sf::Color::White);
        row.setOutlineThickness(2.f);

        if (p.getUrgencyLevel() == 0) row.setOutlineColor(sf::Color(76, 175, 80));
        else if (p.getUrgencyLevel() == 1) row.setOutlineColor(sf::Color(255, 193, 7));
        else row.setOutlineColor(sf::Color(244, 67, 54));
        window.draw(row);
        std::string info = p.getName() +
            "  |  Остаток: " + std::to_string(p.getQuantity()) + " шт." +
            "  |  Закупка: " + std::to_string(static_cast<int>(p.getPurchasePrice())) + " р." +
            "  |  Продажа: " + std::to_string(static_cast<int>(p.getActualPrice())) + " р." +
            "  |  " + p.getStatusText();
        sf::Text rowText(font, toSfString(info), 15);
        rowText.setFillColor(sf::Color::Black);
        rowText.setPosition({ 45.f, 162.f + i * 75.f });
        window.draw(rowText);
    }
}
void Application::renderSupplyTab() {
    sf::Text header(font, toSfString("Оформление закупки (поставки) цветов"), 22);
    header.setFillColor(sf::Color(30, 30, 30));
    header.setPosition({ 40.f, 85.f });
    window.draw(header);
    inputSupplier->draw(window);
    inputFlowerName->draw(window);
    inputBuyPrice->draw(window);
    inputSellPrice->draw(window);
    inputQty->draw(window);
    inputHours->draw(window);
    btnConfirmSupply->draw(window);
    if (!supplyStatusMsg.empty()) {
        sf::Text status(font, toSfString(supplyStatusMsg), 16);
        status.setFillColor(sf::Color(46, 125, 50));
        status.setPosition({ 40.f, 440.f });
        window.draw(status);
    }
    sf::RectangleShape historyBox({ 580.f, 600.f });
    historyBox.setPosition({ 500.f, 110.f });
    historyBox.setFillColor(sf::Color::White);
    window.draw(historyBox);
    sf::Text histTitle(font, toSfString("Журнал закупок (Затраты):"), 18);
    histTitle.setFillColor(sf::Color::Black);
    histTitle.setPosition({ 520.f, 125.f });
    window.draw(histTitle);
    const auto& supplies = warehouse.getSupplyHistory();
    for (size_t i = 0; i < supplies.size(); ++i) {
        std::string line = std::to_string(i + 1) + ". [" + supplies[i].supplier + "] " +
            supplies[i].productName + " x" + std::to_string(supplies[i].quantity) +
            " по " + std::to_string(static_cast<int>(supplies[i].purchasePrice)) +
            " р. = -" + std::to_string(static_cast<int>(supplies[i].totalSupplyCost)) + " руб.";
        sf::Text lineText(font, toSfString(line), 14);
        lineText.setFillColor(sf::Color(50, 50, 50));
        lineText.setPosition({ 520.f, 165.f + i * 28.f });
        window.draw(lineText);
    }
}
void Application::renderSalesTab() {
    sf::Text leftHeader(font, toSfString("1. Выберите вид цветов со склада:"), 19);
    leftHeader.setFillColor(sf::Color(30, 30, 30));
    leftHeader.setPosition({ 30.f, 85.f });
    window.draw(leftHeader);
    const auto& products = warehouse.getProducts();
    for (size_t i = 0; i < products.size(); ++i) {
        const Flower& p = products[i];
        bool isSelected = (p.getId() == selectedProductId);
        sf::RectangleShape card({ 580.f, 62.f });
        card.setPosition({ 30.f, 130.f + i * 72.f });
        card.setFillColor(p.getUrgencyLevel() == 2 ? sf::Color(235, 235, 235) :
            (isSelected ? sf::Color(232, 242, 255) : sf::Color::White));
        card.setOutlineThickness(isSelected ? 3.f : 2.f);
        card.setOutlineColor(isSelected ? sf::Color(52, 110, 180) :
            (p.getUrgencyLevel() == 1 ? sf::Color(255, 193, 7) : sf::Color(180, 180, 180)));
        window.draw(card);
        std::string text = p.getName() + " | Остаток: " + std::to_string(p.getQuantity()) +
            " шт. | Цена: " + std::to_string(static_cast<int>(p.getActualPrice())) + " руб.";
        sf::Text cardTxt(font, toSfString(text), 15);
        cardTxt.setFillColor(p.getUrgencyLevel() == 2 ? sf::Color(130, 130, 130) : sf::Color::Black);
        cardTxt.setPosition({ 45.f, 150.f + i * 72.f });
        window.draw(cardTxt);
    }
    sf::Text rightHeader(font, toSfString("2. Укажите количество и добавьте в заказ:"), 19);
    rightHeader.setFillColor(sf::Color(30, 30, 30));
    rightHeader.setPosition({ 640.f, 85.f });
    window.draw(rightHeader);
    const Flower* sel = warehouse.findProductById(selectedProductId);
    std::string selName = sel
        ? ("Выбрано: " + sel->getName() + " (" + std::to_string(static_cast<int>(sel->getActualPrice())) + " р./шт.)")
        : "Выбрано: (кликните на цветок слева)";
    sf::Text selLabel(font, toSfString(selName), 16);
    selLabel.setFillColor(sel ? sf::Color(35, 80, 140) : sf::Color(120, 120, 120));
    selLabel.setPosition({ 640.f, 132.f });
    window.draw(selLabel);
    inputSaleQty->draw(window);
    btnAddToCart->draw(window);
    inputCustomer->draw(window);
    if (!saleErrorMsg.empty()) {
        sf::Text errTxt(font, toSfString(saleErrorMsg), 14);
        errTxt.setFillColor(sf::Color(200, 50, 50));
        errTxt.setPosition({ 640.f, 632.f });
        window.draw(errTxt);
    }
    sf::RectangleShape cartPanel({ 440.f, 340.f });
    cartPanel.setPosition({ 640.f, 282.f });
    cartPanel.setFillColor(sf::Color::White);
    window.draw(cartPanel);
    double orderTotal = 0.0;
    for (size_t i = 0; i < currentCart.size(); ++i) {
        const Flower* p = warehouse.findProductById(currentCart[i].first);
        if (!p) continue;
        int qty = currentCart[i].second;
        double batchSum = p->getActualPrice() * qty;
        orderTotal += batchSum;
        std::string line = p->getName() + " x" + std::to_string(qty) + " = " + std::to_string(static_cast<int>(batchSum)) + " р.";
        sf::Text itemTxt(font, toSfString(line), 15);
        itemTxt.setFillColor(sf::Color::Black);
        itemTxt.setPosition({ 655.f, 295.f + i * 36.f });
        window.draw(itemTxt);
        sf::RectangleShape delBtn({ 32.f, 28.f });
        delBtn.setPosition({ 1035.f, 292.f + i * 36.f });
        delBtn.setFillColor(sf::Color(210, 70, 70));
        window.draw(delBtn);
        sf::Text delTxt(font, toSfString("X"), 14);
        delTxt.setFillColor(sf::Color::White);
        delTxt.setPosition({ 1046.f, 297.f + i * 36.f });
        window.draw(delTxt);
    }
    btnConfirmSale->label.setString(toSfString("Оформить продажу (" + std::to_string(static_cast<int>(orderTotal)) + " руб.)"));
    btnConfirmSale->centerText();
    btnConfirmSale->draw(window);
}
void Application::renderReportsTab() {
    sf::Text header(font, toSfString("Финансовый отчёт цветочной базы"), 22);
    header.setFillColor(sf::Color(30, 30, 30));
    header.setPosition({ 30.f, 85.f });
    window.draw(header);
    double revenue = warehouse.getTotalRevenue();
    double expenses = warehouse.getTotalExpenses();
    double profit = warehouse.getNetProfit();
    sf::RectangleShape cardRev({ 340.f, 65.f });
    cardRev.setPosition({ 30.f, 130.f });
    cardRev.setFillColor(sf::Color(46, 125, 50));
    window.draw(cardRev);
    sf::Text txtRev(font, toSfString("ВЫРУЧКА:\n+" + std::to_string(static_cast<int>(revenue)) + " руб."), 17);
    txtRev.setFillColor(sf::Color::White);
    txtRev.setPosition({ 45.f, 138.f });
    window.draw(txtRev);
    sf::RectangleShape cardExp({ 340.f, 65.f });
    cardExp.setPosition({ 390.f, 130.f });
    cardExp.setFillColor(sf::Color(198, 60, 60));
    window.draw(cardExp);
    sf::Text txtExp(font, toSfString("ЗАТРАТЫ (ЗАКУПКИ):\n-" + std::to_string(static_cast<int>(expenses)) + " руб."), 17);
    txtExp.setFillColor(sf::Color::White);
    txtExp.setPosition({ 405.f, 138.f });
    window.draw(txtExp);
    sf::RectangleShape cardProf({ 350.f, 65.f });
    cardProf.setPosition({ 750.f, 130.f });
    cardProf.setFillColor(profit >= 0 ? sf::Color(35, 95, 165) : sf::Color(120, 50, 50));
    window.draw(cardProf);
    sf::Text txtProf(font, toSfString("ЧИСТАЯ ПРИБЫЛЬ:\n" + std::to_string(static_cast<int>(profit)) + " руб."), 17);
    txtProf.setFillColor(sf::Color::White);
    txtProf.setPosition({ 765.f, 138.f });
    window.draw(txtProf);
    sf::RectangleShape leftBox({ 600.f, 495.f });
    leftBox.setPosition({ 30.f, 215.f });
    leftBox.setFillColor(sf::Color::White);
    window.draw(leftBox);
    sf::Text leftTitle(font, toSfString("Детализация по каждой проданной партии:"), 17);
    leftTitle.setFillColor(sf::Color::Black);
    leftTitle.setPosition({ 45.f, 225.f });
    window.draw(leftTitle);
    const auto& sales = warehouse.getSalesHistory();
    for (size_t i = 0; i < sales.size(); ++i) {
        std::string row = "#" + std::to_string(sales[i].saleId) +
            " [" + sales[i].operationType + "] " +
            "[" + sales[i].customer + "] " +
            sales[i].productName + " — " +
            std::to_string(sales[i].quantity) + " шт. = " +
            std::to_string(static_cast<int>(sales[i].totalBatchRevenue)) + " руб.";

        sf::Text rowTxt(font, toSfString(row), 14);
        rowTxt.setFillColor(sf::Color(40, 40, 40));
        rowTxt.setPosition({ 45.f, 260.f + i * 26.f });
        window.draw(rowTxt);
    }
    sf::RectangleShape rightBox({ 450.f, 495.f });
    rightBox.setPosition({ 650.f, 215.f });
    rightBox.setFillColor(sf::Color::White);
    window.draw(rightBox);
    sf::Text rightTitle(font, toSfString("Продано по видам цветов:"), 17);
    rightTitle.setFillColor(sf::Color::Black);
    rightTitle.setPosition({ 665.f, 225.f });
    window.draw(rightTitle);
    auto summary = warehouse.getSalesByFlowerType();
    int idx = 0;
    for (const auto& [flowerName, stats] : summary) {
        std::string sumLine = flowerName + ": " + std::to_string(stats.first) + " шт. | " +
            std::to_string(static_cast<int>(stats.second)) + " руб.";
        sf::Text sumTxt(font, toSfString(sumLine), 15);
        sumTxt.setFillColor(sf::Color::Black);
        sumTxt.setPosition({ 665.f, 260.f + idx * 30.f });
        window.draw(sumTxt);
        idx++;
    }
}
