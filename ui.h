#pragma once
#include "contact.h"
#include <string>
#include <vector>

namespace UI {

    inline const char* RESET   = "\033[0m";
    inline const char* BOLD    = "\033[1m";
    inline const char* GREEN   = "\033[32m";
    inline const char* CYAN    = "\033[36m";
    inline const char* YELLOW  = "\033[33m";
    inline const char* RED     = "\033[31m";
    inline const char* BLUE    = "\033[34m";
    inline const char* MAGENTA = "\033[35m";
    inline const char* WHITE   = "\033[97m";

    void printBanner();
    void printMainMenu();
    void printSortMenu();
    void printSearchMenu();
    void printDisplayMenu();

    void printSuccess(const std::string& msg);
    void printError  (const std::string& msg);
    void printWarning(const std::string& msg);
    void printInfo   (const std::string& msg);

    std::string getLine (const std::string& prompt);
    int         getInt  (const std::string& prompt, int lo = 0, int hi = 9999);
    char        getChar (const std::string& prompt);
    bool        confirm (const std::string& msg);

    void printContactCard(const Contact& c, int index = 0);
    void printContactList(const std::vector<Contact>& list, const std::string& title = "");

    Contact inputContact(bool editMode = false, const Contact* existing = nullptr);

    std::string getPassword(const std::string& prompt);

    void clearScreen();
    void pause();
}
