
#pragma once

#include <iostream>
#include <string>
#include <cstdlib>
#include <windows.h>

namespace ConsoleStyle
{
    enum Colour
    {
        DEFAULT = 7,
        DARK_BLUE = 1,
        GREEN = 10,
        CYAN = 11,
        RED = 12,
        YELLOW = 14,
        WHITE = 15,
        GREY = 8,
        LIGHT_BLUE = 9,
        LIGHT_GREEN = 10,
        LIGHT_RED = 12
    };

    inline void setColour(Colour colour)
    {
        SetConsoleTextAttribute(
            GetStdHandle(STD_OUTPUT_HANDLE),
            static_cast<WORD>(colour)
        );
    }

    inline void resetColour()
    {
        setColour(DEFAULT);
    }

    inline void clearScreen()
    {
        system("cls");
        resetColour();
    }

    inline void setTitle(const std::string& title)
    {
        SetConsoleTitleA(title.c_str());
    }

    inline void showLine()
    {
        setColour(CYAN);
        std::cout << "============================================================\n";
        resetColour();
    }

    inline void showHeader(
        const std::string& title,
        const std::string& subtitle = ""
    )
    {
        clearScreen();
        showLine();

        setColour(CYAN);
        std::cout << "  " << title << "\n";

        if (!subtitle.empty())
        {
            setColour(GREY);
            std::cout << "  " << subtitle << "\n";
        }

        showLine();
        resetColour();
    }

    inline void showSuccess(const std::string& message)
    {
        setColour(GREEN);
        std::cout << "\n[SUCCESS] " << message << "\n";
        resetColour();
    }

    inline void showError(const std::string& message)
    {
        setColour(RED);
        std::cout << "\n[ERROR] " << message << "\n";
        resetColour();
    }

    inline void showWarning(const std::string& message)
    {
        setColour(YELLOW);
        std::cout << "\n[WARNING] " << message << "\n";
        resetColour();
    }

    inline void showInfo(const std::string& message)
    {
        setColour(LIGHT_BLUE);
        std::cout << "\n[INFO] " << message << "\n";
        resetColour();
    }

    inline void showMenuItem(int number, const std::string& label)
    {
        setColour(CYAN);
        std::cout << "  [" << number << "] ";
        setColour(WHITE);
        std::cout << label << "\n";
        resetColour();
    }

    inline void showStatus(
        const std::string& label,
        const std::string& value,
        Colour colour
    )
    {
        std::cout << label << ": ";
        setColour(colour);
        std::cout << value << "\n";
        resetColour();
    }

    inline void showFooter()
    {
        showLine();
        setColour(GREY);
        std::cout << "  PARCELFLOW | Smart Campus Parcel Management\n";
        resetColour();
    }
}
