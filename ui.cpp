#include "ui.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>

#ifdef _WIN32
  #include <conio.h>
  #define CLEAR_CMD "cls"
#else
  #include <termios.h>
  #include <unistd.h>
  #define CLEAR_CMD "clear"
#endif

namespace UI {

void printBanner() {
    clearScreen();
    std::cout << CYAN << BOLD;
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════════════╗\n";
    std::cout << "  ║                                                      ║\n";
    std::cout << "  ║       📱  CONTACT MANAGEMENT SYSTEM  📱              ║\n";
    std::cout << "  ║                                                      ║\n";
    std::cout << "  ║          C++ Mini Project  |  v1.0                   ║\n";
    std::cout << "  ║                                                      ║\n";
    std::cout << "  ╚══════════════════════════════════════════════════════╝\n";
    std::cout << RESET << "\n";
}

void printMainMenu() {
    std::cout << CYAN << "  ┌─────────────────────────────────────────────┐\n";
    std::cout << "  │              MAIN MENU                      │\n";
    std::cout << "  ├─────────────────────────────────────────────┤\n";
    std::cout << "  │  " << WHITE << " 1." << GREEN   << " Add Contact                            " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << " 2." << GREEN   << " View Contacts                          " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << " 3." << GREEN   << " Search Contact                         " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << " 4." << YELLOW  << " Update Contact                         " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << " 5." << RED     << " Delete Contact                         " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << " 6." << GREEN   << " Sort Contacts                          " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << " 7." << MAGENTA << " Favorite Contacts                      " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << " 8." << BLUE    << " Export / Backup                        " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << " 9." << RED     << " Delete ALL Contacts                    " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << " 0." << RED     << " Exit                                   " << CYAN << "│\n";
    std::cout << "  └─────────────────────────────────────────────┘\n";
    std::cout << RESET;
}

void printSearchMenu() {
    std::cout << CYAN << "  ┌──────────────────────────────────────┐\n";
    std::cout << "  │           SEARCH OPTIONS             │\n";
    std::cout << "  ├──────────────────────────────────────┤\n";
    std::cout << "  │  " << WHITE << "1." << GREEN << " Linear Search by Name (substring)  " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << "2." << GREEN << " Binary Search by Name (exact)      " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << "3." << GREEN << " Search by Phone Number             " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << "4." << GREEN << " Smart Suggestions (prefix)         " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << "0." << RED   << " Back                               " << CYAN << "│\n";
    std::cout << "  └──────────────────────────────────────┘\n";
    std::cout << RESET;
}

void printSortMenu() {
    std::cout << CYAN << "  ┌──────────────────────────────────┐\n";
    std::cout << "  │          SORT OPTIONS            │\n";
    std::cout << "  ├──────────────────────────────────┤\n";
    std::cout << "  │  " << WHITE << "1." << GREEN << " STL Sort by Name (fastest)     " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << "2." << GREEN << " Bubble Sort by Name            " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << "3." << GREEN << " Selection Sort by Name         " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << "0." << RED   << " Back                           " << CYAN << "│\n";
    std::cout << "  └──────────────────────────────────┘\n";
    std::cout << RESET;
}

void printDisplayMenu() {
    std::cout << CYAN << "  ┌──────────────────────────────────┐\n";
    std::cout << "  │         VIEW OPTIONS             │\n";
    std::cout << "  ├──────────────────────────────────┤\n";
    std::cout << "  │  " << WHITE << "1." << GREEN << " Detailed List View             " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << "2." << GREEN << " Compact Tabular View           " << CYAN << "│\n";
    std::cout << "  │  " << WHITE << "0." << RED   << " Back                           " << CYAN << "│\n";
    std::cout << "  └──────────────────────────────────┘\n";
    std::cout << RESET;
}

void printSuccess(const std::string& msg) {
    std::cout << GREEN  << BOLD << "  [OK]  " << msg << RESET << "\n";
}
void printError(const std::string& msg) {
    std::cout << RED    << BOLD << "  [ERR] " << msg << RESET << "\n";
}
void printWarning(const std::string& msg) {
    std::cout << YELLOW << BOLD << "  [!]   " << msg << RESET << "\n";
}
void printInfo(const std::string& msg) {
    std::cout << BLUE   << BOLD << "  [i]   " << msg << RESET << "\n";
}

std::string getLine(const std::string& prompt) {
    std::cout << CYAN << "  " << prompt << RESET;
    std::string input;
    std::getline(std::cin, input);
    size_t start = input.find_first_not_of(" \t");
    size_t end   = input.find_last_not_of(" \t");
    if (start == std::string::npos) return "";
    return input.substr(start, end - start + 1);
}

int getInt(const std::string& prompt, int lo, int hi) {
    int val;
    while (true) {
        std::cout << CYAN << "  " << prompt << RESET;
        std::string line;
        std::getline(std::cin, line);
        std::istringstream ss(line);
        if (ss >> val && val >= lo && val <= hi) return val;
        printError("Invalid input. Enter a number between "
                   + std::to_string(lo) + " and " + std::to_string(hi) + ".");
    }
}

char getChar(const std::string& prompt) {
    std::cout << CYAN << "  " << prompt << RESET;
    std::string line;
    std::getline(std::cin, line);
    return line.empty() ? '\0' : line[0];
}

bool confirm(const std::string& msg) {
    char c = getChar(msg + " (y/n): ");
    return c == 'y' || c == 'Y';
}

void printContactCard(const Contact& c, int index) {
    std::cout << CYAN << "  ┌──────────────────────────────────────────────┐\n" << RESET;
    if (index > 0)
        std::cout << BOLD << "  │  #" << index << (c.isFavorite ? "  * FAVORITE" : "") << "\n" << RESET;
    std::cout << "  │  " << BOLD << "Name    : " << WHITE << c.name    << RESET << "\n";
    std::cout << "  │  " << BOLD << "Phone   : " << WHITE << c.phone   << RESET << "\n";
    std::cout << "  │  " << BOLD << "Email   : " << WHITE << (c.email.empty()   ? "-" : c.email)   << RESET << "\n";
    std::cout << "  │  " << BOLD << "Address : " << WHITE << (c.address.empty() ? "-" : c.address) << RESET << "\n";
    std::cout << CYAN << "  └──────────────────────────────────────────────┘\n" << RESET;
}

void printContactList(const std::vector<Contact>& list, const std::string& title) {
    if (!title.empty()) {
        std::cout << BOLD << MAGENTA << "\n  " << title << "\n" << RESET;
        std::cout << std::string(title.size() + 4, '-') << "\n";
    }
    if (list.empty()) {
        printWarning("No contacts found.");
        return;
    }
    int i = 1;
    for (const auto& c : list)
        printContactCard(c, i++);
    printInfo("Found " + std::to_string(list.size()) + " contact(s).");
}

Contact inputContact(bool editMode, const Contact* existing) {
    Contact c;
    if (editMode && existing) c = *existing;

    std::cout << "\n" << BOLD << CYAN << "  -- Contact Details --\n" << RESET;

    while (true) {
        std::string hint = (editMode && existing) ? " [" + existing->name + "]" : "";
        std::string val  = getLine("Name" + hint + ": ");
        if (editMode && val.empty() && existing) { c.name = existing->name; break; }
        if (!val.empty()) { c.name = val; break; }
        printError("Name cannot be empty.");
    }

    while (true) {
        std::string hint = (editMode && existing) ? " [" + existing->phone + "]" : "";
        std::string val  = getLine("Phone" + hint + ": ");
        if (editMode && val.empty() && existing) { c.phone = existing->phone; break; }
        if (Contact::isValidPhone(val)) { c.phone = val; break; }
        printError("Invalid phone. Enter a 10-digit number (or +91XXXXXXXXXX).");
    }

    while (true) {
        std::string hint = (editMode && existing) ? " [" + existing->email + "]" : "";
        std::string val  = getLine("Email (optional)" + hint + ": ");
        if (editMode && val.empty() && existing) { c.email = existing->email; break; }
        if (Contact::isValidEmail(val)) { c.email = val; break; }
        printError("Invalid email format.");
    }

    {
        std::string hint = (editMode && existing) ? " [" + existing->address + "]" : "";
        std::string val  = getLine("Address (optional)" + hint + ": ");
        if (!val.empty()) c.address = val;
        else if (editMode && existing) c.address = existing->address;
    }

    if (!editMode)
        c.isFavorite = confirm("Mark as Favorite?");
    else
        c.isFavorite = existing ? existing->isFavorite : false;

    return c;
}

std::string getPassword(const std::string& prompt) {
    std::cout << CYAN << "  " << prompt << RESET;
    std::string pwd;

#ifdef _WIN32
    char ch;
    while ((ch = _getch()) != '\r') {
        if (ch == '\b') { if (!pwd.empty()) { pwd.pop_back(); std::cout << "\b \b"; } }
        else { pwd += ch; std::cout << '*'; }
    }
    std::cout << "\n";
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    std::getline(std::cin, pwd);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    std::cout << "\n";
#endif
    return pwd;
}

void clearScreen() {
    system(CLEAR_CMD);
}

void pause() {
    std::cout << YELLOW << "\n  Press ENTER to continue..." << RESET;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

} // namespace UI
