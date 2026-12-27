#include "translator.h"
#include <iostream>
#include <iomanip>

int main(int argc, char** argv) {
    std::string formula;
    if (argc == 1) {
        std::cout << "Введите формулу: ";
        if (!std::getline(std::cin, formula)) return 1;
    } else {
        for (int i = 1; i < argc; ++i) {
            if (i > 1) formula += ' ';
            formula += argv[i];
        }
    }
    try {
        auto postfix = Translator::toPostfix(Translator::tokenize(formula));
        std::cout << "ОПЗ: " << Translator::formatPostfix(postfix) << std::endl;
        double result = Translator::evaluatePostfix(std::move(postfix));
        std::cout << "Результат: " << std::setprecision(15) << result << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }
}
