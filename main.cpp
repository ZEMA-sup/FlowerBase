#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Models.h"
#include "UI.h"
#include "Storage.h"

enum class Tab { Warehouse, Supply, Sales, Reports };

int main() {
    sf::RenderWindow window(sf::VideoMode({ 1100, 720 }), toSfString("ИС «Флорист-Контроль»: Автоматизация базы цветов"));
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("arial.ttf")) return -1;

    Warehouse warehouse;
    Tab currentTab = Tab::Warehouse;

    // Кнопки навигации (Вкладки)
    Button tabWarehouse(font, "1. Склад", { 20.f, 15.f }, { 250.f, 45.f });
    Button tabSupply(font, "2. Поставка", { 285.f, 15.f }, { 250.f, 45.f });
    Button tabSales(font, "3. Продажа", { 550.f, 15.f }, { 250.f, 45.f });
    Button tabReports(font, "4. Отчёты", { 815.f, 15.f }, { 265.f, 45.f });

    // --- Элементы вкладки 1: СКЛАД ---
    Button btnWriteOff(font, "Списать просрочку", { 830.f, 80.f }, { 250.f, 40.f }, sf::Color(200, 60, 60));

    // --- Элементы вкладки 2: ПОСТАВКА ---
    TextBox inputSupplier(font, "Поставщик (например: FloraOpt)", { 40.f, 130.f }, { 420.f, 40.f });
    TextBox inputFlowerName(font, "Вид / Название цветка", { 40.f, 190.f }, { 420.f, 40.f });
    TextBox inputQty(font, "Количество (шт.)", { 40.f, 250.f }, { 200.f, 40.f }, true);
    TextBox inputPrice(font, "Цена продажи (руб.)", { 260.f, 250.f }, { 200.f, 40.f }, true);
    TextBox inputHoursOrPot(font, "Срок годности (ч.) / Горшок (см)", { 40.f, 310.f }, { 420.f, 40.f }, true);

    bool isCutFlowerType = true;
    Button btnTypeCut(font, "Тип: Срезанные цветы", { 40.f, 370.f }, { 205.f, 40.f }, sf::Color(70, 140, 90));
    Button btnTypePot(font, "Тип: Горшечные", { 255.f, 370.f }, { 205.f, 40.f }, sf::Color(120, 120, 120));
    Button btnConfirmSupply(font, "Оформить поставку на склад", { 40.f, 430.f }, { 420.f, 50.f }, sf::Color(46, 125, 50));
    std::string supplyStatusMsg = "";

    // --- Элементы вкладки 3: ПРОДАЖА ---
    TextBox inputCustomer(font, "Покупатель / Магазин (необязательно)", { 650.f, 120.f }, { 410.f, 40.f });
    std::vector<std::pair<Product*, int>> currentCart;
    Button btnConfirmSale(font, "Оформить продажу", { 650.f, 620.f }, { 410.f, 50.f }, sf::Color(46, 125, 50));
    Button btnClearCart(font, "Очистить заказ", { 650.f, 565.f }, { 410.f, 40.f }, sf::Color(160, 70, 70));

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Ввод текста с клавиатуры
            if (const auto* textEv = event->getIf<sf::Event::TextEntered>()) {
                if (currentTab == Tab::Supply) {
                    inputSupplier.handleTextEntered(textEv->unicode);
                    inputFlowerName.handleTextEntered(textEv->unicode);
                    inputQty.handleTextEntered(textEv->unicode);
                    inputPrice.handleTextEntered(textEv->unicode);
                    inputHoursOrPot.handleTextEntered(textEv->unicode);
                }
                else if (currentTab == Tab::Sales) {
                    inputCustomer.handleTextEntered(textEv->unicode);
                }
            }

            // Клики мышью
            if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseBtn->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mPos(static_cast<float>(mouseBtn->position.x),
                        static_cast<float>(mouseBtn->position.y));

                    // Переключение вкладок
                    if (tabWarehouse.isClicked(mPos)) currentTab = Tab::Warehouse;
                    else if (tabSupply.isClicked(mPos)) currentTab = Tab::Supply;
                    else if (tabSales.isClicked(mPos)) currentTab = Tab::Sales;
                    else if (tabReports.isClicked(mPos)) currentTab = Tab::Reports;

                    // Логика вкладки 1: СКЛАД
                    if (currentTab == Tab::Warehouse) {
                        if (btnWriteOff.isClicked(mPos)) {
                            warehouse.writeOffExpired();
                        }
                    }

                    // Логика вкладки 2: ПОСТАВКА
                    if (currentTab == Tab::Supply) {
                        inputSupplier.handleClick(mPos);
                        inputFlowerName.handleClick(mPos);
                        inputQty.handleClick(mPos);
                        inputPrice.handleClick(mPos);
                        inputHoursOrPot.handleClick(mPos);

                        if (btnTypeCut.isClicked(mPos)) {
                            isCutFlowerType = true;
                            btnTypeCut.normalColor = sf::Color(70, 140, 90);
                            btnTypePot.normalColor = sf::Color(120, 120, 120);
                        }
                        if (btnTypePot.isClicked(mPos)) {
                            isCutFlowerType = false;
                            btnTypePot.normalColor = sf::Color(70, 140, 90);
                            btnTypeCut.normalColor = sf::Color(120, 120, 120);
                        }

                        if (btnConfirmSupply.isClicked(mPos)) {
                            if (!inputFlowerName.value.empty() && !inputQty.value.empty() && !inputPrice.value.empty()) {
                                int qty = std::stoi(inputQty.value);
                                double price = std::stod(inputPrice.value);
                                int param = inputHoursOrPot.value.empty() ? (isCutFlowerType ? 72 : 12) : std::stoi(inputHoursOrPot.value);

                                warehouse.registerSupply(inputSupplier.value, inputFlowerName.value, qty, price, param, isCutFlowerType);
                                supplyStatusMsg = "Поставка успешно принята на склад!";
                                inputFlowerName.clear();
                                inputQty.clear();
                                inputPrice.clear();
                                inputHoursOrPot.clear();
                            }
                            else {
                                supplyStatusMsg = "Ошибка: заполните название, количество и цену!";
                            }
                        }
                    }

                    // Логика вкладки 3: ПРОДАЖА
                    if (currentTab == Tab::Sales) {
                        inputCustomer.handleClick(mPos);

                        // Клик по товарам слева для добавления в заказ (+1 шт.)
                        const auto& products = warehouse.getProducts();
                        for (size_t i = 0; i < products.size(); ++i) {
                            sf::FloatRect itemBounds({ 40.f, 130.f + i * 75.f }, { 580.f, 65.f });
                            if (itemBounds.contains(mPos)) {
                                Product* p = products[i].get();
                                if (p->getQuantity() > 0 && p->getUrgencyLevel() < 2) {
                                    p->changeQuantity(-1);
                                    bool found = false;
                                    for (auto& c : currentCart) {
                                        if (c.first == p) { c.second++; found = true; break; }
                                    }
                                    if (!found) currentCart.push_back({ p, 1 });
                                }
                            }
                        }

                        // Отмена заказа (возврат цветов на склад)
                        if (btnClearCart.isClicked(mPos)) {
                            for (auto& c : currentCart) c.first->changeQuantity(c.second);
                            currentCart.clear();
                        }

                        // Подтверждение продажи
                        if (btnConfirmSale.isClicked(mPos) && !currentCart.empty()) {
                            warehouse.registerSale(inputCustomer.value, currentCart);
                            currentCart.clear();
                            inputCustomer.clear();
                        }
                    }
                }
            }
        }

        // Подсветка активной вкладки
        tabWarehouse.setSelected(currentTab == Tab::Warehouse);
        tabSupply.setSelected(currentTab == Tab::Supply);
        tabSales.setSelected(currentTab == Tab::Sales);
        tabReports.setSelected(currentTab == Tab::Reports);

        window.clear(sf::Color(240, 242, 245));

        // Верхняя панель вкладок
        sf::RectangleShape topBar({ 1100.f, 70.f });
        topBar.setFillColor(sf::Color(225, 229, 235));
        window.draw(topBar);

        tabWarehouse.draw(window);
        tabSupply.draw(window);
        tabSales.draw(window);
        tabReports.draw(window);

        // =========================================================
        // ОТРИСОВКА ВКЛАДКИ 1: СКЛАД
        // =========================================================
        if (currentTab == Tab::Warehouse) {
            sf::Text header(font, toSfString("Текущие остатки на складе"), 22);
            header.setFillColor(sf::Color(30, 30, 30));
            header.setPosition({ 30.f, 85.f });
            window.draw(header);

            btnWriteOff.draw(window);

            const auto& products = warehouse.getProducts();
            for (size_t i = 0; i < products.size(); ++i) {
                Product* p = products[i].get();
                sf::RectangleShape row({ 1040.f, 65.f });
                row.setPosition({ 30.f, 140.f + i * 75.f });
                row.setFillColor(sf::Color::White);
                row.setOutlineThickness(2.f);

                if (p->getUrgencyLevel() == 0) row.setOutlineColor(sf::Color(76, 175, 80));
                else if (p->getUrgencyLevel() == 1) row.setOutlineColor(sf::Color(255, 193, 7));
                else row.setOutlineColor(sf::Color(244, 67, 54));

                window.draw(row);

                std::string info = "[" + p->getCategoryName() + "] " + p->getName() +
                    "   |   Остаток: " + std::to_string(p->getQuantity()) + " шт." +
                    "   |   Цена: " + std::to_string(static_cast<int>(p->getActualPrice())) + " руб." +
                    "   |   Статус: " + p->getStatusText();

                sf::Text rowText(font, toSfString(info), 16);
                rowText.setFillColor(sf::Color::Black);
                rowText.setPosition({ 45.f, 160.f + i * 75.f });
                window.draw(rowText);
            }
        }

        // =========================================================
        // ОТРИСОВКА ВКЛАДКИ 2: ПОСТАВКА
        // =========================================================
        else if (currentTab == Tab::Supply) {
            sf::Text header(font, toSfString("Оформление новой поставки цветов"), 22);
            header.setFillColor(sf::Color(30, 30, 30));
            header.setPosition({ 40.f, 85.f });
            window.draw(header);

            inputSupplier.draw(window);
            inputFlowerName.draw(window);
            inputQty.draw(window);
            inputPrice.draw(window);
            inputHoursOrPot.draw(window);

            btnTypeCut.setSelected(false);
            btnTypePot.setSelected(false);
            btnTypeCut.draw(window);
            btnTypePot.draw(window);
            btnConfirmSupply.draw(window);

            if (!supplyStatusMsg.empty()) {
                sf::Text status(font, toSfString(supplyStatusMsg), 16);
                status.setFillColor(sf::Color(46, 125, 50));
                status.setPosition({ 40.f, 495.f });
                window.draw(status);
            }

            // Правая колонка: История поставок
            sf::RectangleShape historyBox({ 560.f, 570.f });
            historyBox.setPosition({ 500.f, 110.f });
            historyBox.setFillColor(sf::Color::White);
            window.draw(historyBox);

            sf::Text histTitle(font, toSfString("Журнал принятых поставок:"), 18);
            histTitle.setFillColor(sf::Color::Black);
            histTitle.setPosition({ 520.f, 125.f });
            window.draw(histTitle);

            const auto& supplies = warehouse.getSupplyHistory();
            for (size_t i = 0; i < supplies.size(); ++i) {
                std::string line = std::to_string(i + 1) + ". Поставщик: " + supplies[i].supplier +
                    " | " + supplies[i].productName + " (" + std::to_string(supplies[i].quantity) + " шт.)";
                sf::Text lineText(font, toSfString(line), 15);
                lineText.setFillColor(sf::Color(50, 50, 50));
                lineText.setPosition({ 520.f, 165.f + i * 30.f });
                window.draw(lineText);
            }
        }

        // =========================================================
        // ОТРИСОВКА ВКЛАДКИ 3: ПРОДАЖА
        // =========================================================
        else if (currentTab == Tab::Sales) {
            sf::Text leftHeader(font, toSfString("Выберите цветы со склада (клик = +1 шт.):"), 19);
            leftHeader.setFillColor(sf::Color(30, 30, 30));
            leftHeader.setPosition({ 40.f, 85.f });
            window.draw(leftHeader);

            const auto& products = warehouse.getProducts();
            for (size_t i = 0; i < products.size(); ++i) {
                Product* p = products[i].get();
                sf::RectangleShape card({ 580.f, 65.f });
                card.setPosition({ 40.f, 130.f + i * 75.f });
                card.setFillColor(p->getUrgencyLevel() == 2 ? sf::Color(235, 235, 235) : sf::Color::White);
                card.setOutlineThickness(2.f);
                card.setOutlineColor(p->getUrgencyLevel() == 1 ? sf::Color(255, 193, 7) : sf::Color(180, 180, 180));
                window.draw(card);

                std::string text = p->getName() + " | Доступно: " + std::to_string(p->getQuantity()) +
                    " шт. | Цена: " + std::to_string(static_cast<int>(p->getActualPrice())) + " руб.";
                sf::Text cardTxt(font, toSfString(text), 15);
                cardTxt.setFillColor(p->getUrgencyLevel() == 2 ? sf::Color(130, 130, 130) : sf::Color::Black);
                cardTxt.setPosition({ 55.f, 150.f + i * 75.f });
                window.draw(cardTxt);
            }

            // Правая панель: Формирование заказа
            sf::Text rightHeader(font, toSfString("Состав продажи / букета:"), 19);
            rightHeader.setFillColor(sf::Color(30, 30, 30));
            rightHeader.setPosition({ 650.f, 85.f });
            window.draw(rightHeader);

            inputCustomer.draw(window);

            sf::RectangleShape cartPanel({ 410.f, 380.f });
            cartPanel.setPosition({ 650.f, 170.f });
            cartPanel.setFillColor(sf::Color::White);
            window.draw(cartPanel);

            double orderTotal = 0.0;
            for (size_t i = 0; i < currentCart.size(); ++i) {
                Product* p = currentCart[i].first;
                int qty = currentCart[i].second;
                double batchSum = p->getActualPrice() * qty;
                orderTotal += batchSum;

                std::string line = p->getName() + " x" + std::to_string(qty) + " = " + std::to_string(static_cast<int>(batchSum)) + " руб.";
                sf::Text itemTxt(font, toSfString(line), 16);
                itemTxt.setFillColor(sf::Color::Black);
                itemTxt.setPosition({ 665.f, 185.f + i * 32.f });
                window.draw(itemTxt);
            }

            btnConfirmSale.label.setString(toSfString("Продать (" + std::to_string(static_cast<int>(orderTotal)) + " руб.)"));
            btnConfirmSale.centerText();

            btnClearCart.draw(window);
            btnConfirmSale.draw(window);
        }

        // =========================================================
        // ОТРИСОВКА ВКЛАДКИ 4: ОТЧЁТЫ
        // =========================================================
        else if (currentTab == Tab::Reports) {
            sf::Text header(font, toSfString("Финансовый отчёт по продажам"), 22);
            header.setFillColor(sf::Color(30, 30, 30));
            header.setPosition({ 30.f, 85.f });
            window.draw(header);

            // Карточка общей выручки
            sf::RectangleShape revBox({ 1040.f, 55.f });
            revBox.setPosition({ 30.f, 130.f });
            revBox.setFillColor(sf::Color(46, 125, 50));
            window.draw(revBox);

            std::string revStr = "ОБЩАЯ ВЫРУЧКА БАЗЫ: " + std::to_string(static_cast<int>(warehouse.getTotalRevenue())) + " руб.";
            sf::Text revText(font, toSfString(revStr), 20);
            revText.setFillColor(sf::Color::White);
            revText.setPosition({ 50.f, 143.f });
            window.draw(revText);

            // Левая колонка: Детализация по каждой проданной партии
            sf::RectangleShape leftBox({ 580.f, 480.f });
            leftBox.setPosition({ 30.f, 205.f });
            leftBox.setFillColor(sf::Color::White);
            window.draw(leftBox);

            sf::Text leftTitle(font, toSfString("Детализация по каждой проданной партии:"), 17);
            leftTitle.setFillColor(sf::Color::Black);
            leftTitle.setPosition({ 45.f, 215.f });
            window.draw(leftTitle);

            const auto& sales = warehouse.getSalesHistory();
            for (size_t i = 0; i < sales.size(); ++i) {
                std::string row = "#" + std::to_string(sales[i].saleId) + " [" + sales[i].customer + "] " +
                    sales[i].productName + " — " + std::to_string(sales[i].quantity) + " шт. = " +
                    std::to_string(static_cast<int>(sales[i].totalBatchPrice)) + " руб.";
                sf::Text rowTxt(font, toSfString(row), 14);
                rowTxt.setFillColor(sf::Color(40, 40, 40));
                rowTxt.setPosition({ 45.f, 250.f + i * 26.f });
                window.draw(rowTxt);
            }

            // Правая колонка: Сводка по каждому виду цветов
            sf::RectangleShape rightBox({ 440.f, 480.f });
            rightBox.setPosition({ 630.f, 205.f });
            rightBox.setFillColor(sf::Color::White);
            window.draw(rightBox);

            sf::Text rightTitle(font, toSfString("Итого по видам цветов:"), 17);
            rightTitle.setFillColor(sf::Color::Black);
            rightTitle.setPosition({ 645.f, 215.f });
            window.draw(rightTitle);

            auto summary = warehouse.getSalesByFlowerType();
            int idx = 0;
            for (const auto& [flowerName, stats] : summary) {
                std::string sumLine = flowerName + ": " + std::to_string(stats.first) + " шт. | Выручка: " +
                    std::to_string(static_cast<int>(stats.second)) + " руб.";
                sf::Text sumTxt(font, toSfString(sumLine), 15);
                sumTxt.setFillColor(sf::Color::Black);
                sumTxt.setPosition({ 645.f, 250.f + idx * 30.f });
                window.draw(sumTxt);
                idx++;
            }
        }

        window.display();
    }

    return 0;
}
