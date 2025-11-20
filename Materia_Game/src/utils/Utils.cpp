#include "Utils.hpp"
#include <iostream>
#include <cstdlib>
#include <limits>
#include <string>

namespace Utils
{
    void clearScreen()
    {
        // Cross-platform clear screen
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    void displaySeparator()
    {
        std::cout << "════════════════════════════════════" << std::endl;
    }

    void displayHeader(std::string const &title)
    {
        std::cout << "\n╔════════════════════════════════════╗" << std::endl;
        std::cout << "║ " << title;
        
        // Padding
        int padding = 35 - title.length();
        for (int i = 0; i < padding; ++i)
            std::cout << " ";
        
        std::cout << "║" << std::endl;
        std::cout << "╚════════════════════════════════════╝\n" << std::endl;
    }

    void pressEnterToContinue()
    {
        std::cout << "\nPress ENTER to continue...";
        std::cout.flush();
        
        // Dacă buffer-ul are deja un \n (newline), consumă-l
        if (std::cin.peek() == '\n')
        {
            std::cin.get();  // Consumă \n-ul vechi
        }
        
        // Acum citește o linie NOUĂ (ENTER-ul pe care îl vrem)
        std::string line;
        std::getline(std::cin, line);
    }

    int getRandomNumber(int min, int max)
    {
        return min + (rand() % (max - min + 1));
    }

    bool confirmAction(std::string const &message)
    {
        std::cout << message << " (y/n): ";
        char response;
        std::cin >> response;
        return (response == 'y' || response == 'Y');
    }

    std::string toLowerCase(std::string const &str)
    {
        std::string result = str;
        for (size_t i = 0; i < result.length(); ++i)
        {
            if (result[i] >= 'A' && result[i] <= 'Z')
                result[i] = result[i] + ('a' - 'A');
        }
        return result;
    }

    void displayASCIIArt()
    {
        std::cout << "\n";
        std::cout << "    ███╗   ███╗ █████╗ ████████╗███████╗██████╗ ██╗ █████╗ \n";
        std::cout << "    ████╗ ████║██╔══██╗╚══██╔══╝██╔════╝██╔══██╗██║██╔══██╗\n";
        std::cout << "    ██╔████╔██║███████║   ██║   █████╗  ██████╔╝██║███████║\n";
        std::cout << "    ██║╚██╔╝██║██╔══██║   ██║   ██╔══╝  ██╔══██╗██║██╔══██║\n";
        std::cout << "    ██║ ╚═╝ ██║██║  ██║   ██║   ███████╗██║  ██║██║██║  ██║\n";
        std::cout << "    ╚═╝     ╚═╝╚═╝  ╚═╝   ╚═╝   ╚══════╝╚═╝  ╚═╝╚═╝╚═╝  ╚═╝\n";
        std::cout << "\n";
        std::cout << "         ⚔️  COMBAT SYSTEM - An Epic RPG Adventure ⚔️       \n";
        std::cout << "\n";
    }

    void displayBigHeader(std::string const &title)
    {
        std::cout << "\n";
        std::cout << "╔══════════════════════════════════════════════════════════╗\n";
        std::cout << "║                                                          ║\n";
        std::cout << "║           " << title;
        
        // Padding pentru centru
        int padding = 48 - title.length();
        for (int i = 0; i < padding; ++i)
            std::cout << " ";
        
        std::cout << "║\n";
        std::cout << "║                                                          ║\n";
        std::cout << "╚══════════════════════════════════════════════════════════╝\n";
        std::cout << "\n";
    }

    void displayCombatHeader()
    {
        std::cout << "\n";
        std::cout << "    ⚔️═══════════════════════════════════════════⚔️\n";
        std::cout << "              ⚡ BATTLE COMMENCING ⚡           \n";
        std::cout << "    ⚔️═══════════════════════════════════════════⚔️\n";
        std::cout << "\n";
    }

    void displayShopHeader()
    {
        std::cout << "\n";
        std::cout << "    💰══════════════════════════════════════════💰\n";
        std::cout << "              🏪 MATERIA SHOP 🏪               \n";
        std::cout << "           \"The finest magic in town!\"         \n";
        std::cout << "    💰══════════════════════════════════════════💰\n";
        std::cout << "\n";
    }

    void displayVictoryScreen()
    {
        std::cout << "\n";
        std::cout << "    ✧･ﾟ: *✧･ﾟ:* VICTORY! *:･ﾟ✧*:･ﾟ✧\n";
        std::cout << "\n";
        std::cout << "         ⭐⭐⭐⭐⭐⭐⭐⭐⭐⭐⭐⭐⭐⭐\n";
        std::cout << "         🏆  YOU ARE VICTORIOUS! 🏆\n";
        std::cout << "         ⭐⭐⭐⭐⭐⭐⭐⭐⭐⭐⭐⭐⭐⭐\n";
        std::cout << "\n";
        std::cout << "       Your skill and courage prevailed!\n";
        std::cout << "         The enemy has been defeated!\n";
        std::cout << "\n";
    }

    void displayGameOverScreen()
    {
        std::cout << "\n";
        std::cout << "    ═══════════════════════════════════════\n";
        std::cout << "                GAME OVER                 \n";
        std::cout << "    ═══════════════════════════════════════\n";
        std::cout << "\n";
        std::cout << "         💀 You have been defeated... 💀  \n";
        std::cout << "\n";
        std::cout << "         But heroes never give up!\n";
        std::cout << "          Rise again, warrior!\n";
        std::cout << "\n";
    }

    void displayColorText(std::string const &text, std::string const &color)
    {
        // ANSI color codes (opțional - doar pentru sisteme care le suportă)
        std::string colorCode = "";
        
        if (color == "red")
            colorCode = "\033[1;31m";
        else if (color == "green")
            colorCode = "\033[1;32m";
        else if (color == "yellow")
            colorCode = "\033[1;33m";
        else if (color == "blue")
            colorCode = "\033[1;34m";
        else if (color == "magenta")
            colorCode = "\033[1;35m";
        else if (color == "cyan")
            colorCode = "\033[1;36m";
        
        std::string reset = "\033[0m";
        
        // Afișează cu culoare sau fără (pentru compatibilitate)
        #ifndef _WIN32
            std::cout << colorCode << text << reset;
        #else
            std::cout << text;
        #endif
    }
}

