#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>

namespace Utils
{
    void clearScreen();
    void displaySeparator();
    void displayHeader(std::string const &title);
    void displayBigHeader(std::string const &title);
    void displayASCIIArt();
    void displayCombatHeader();
    void displayShopHeader();
    void displayVictoryScreen();
    void displayGameOverScreen();
    void pressEnterToContinue();
    int getRandomNumber(int min, int max);
    bool confirmAction(std::string const &message);
    std::string toLowerCase(std::string const &str);
    void displayColorText(std::string const &text, std::string const &color);
}

#endif

