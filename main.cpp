#include "Application.h"
#include <iostream>

int main() {
    try {
        Application app;
        app.run();
    }
    catch (const std::exception& ex) {
        std::cerr << "Критическая ошибка: " << ex.what() << std::endl;
        return -1;
    }
    return 0;
}