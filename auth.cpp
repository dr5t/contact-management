#include "auth.h"
#include "ui.h"
#include <fstream>
#include <iostream>
#include <sstream>

namespace Auth {

std::string hashString(const std::string& s) {
    unsigned long hash = 5381;
    for (unsigned char c : s)
        hash = ((hash << 5) + hash) + c;
    std::ostringstream oss;
    oss << hash;
    return oss.str();
}

bool loadPassword(const std::string& passFile, std::string& storedHash) {
    std::ifstream file(passFile);
    if (!file.is_open()) return false;
    std::getline(file, storedHash);
    file.close();
    return !storedHash.empty();
}

void savePassword(const std::string& passFile, const std::string& pass) {
    std::ofstream file(passFile);
    file << hashString(pass) << "\n";
    file.close();
}

bool verifyPassword(const std::string& entered, const std::string& stored) {
    return hashString(entered) == stored;
}

bool authenticate(const std::string& passFile) {
    std::string stored;
    if (!loadPassword(passFile, stored)) {
        savePassword(passFile, DEFAULT_PASS);
        stored = hashString(DEFAULT_PASS);
        UI::printInfo("Default password set: admin123  (change it after first login)");
    }

    const int MAX_ATTEMPTS = 3;
    for (int attempt = 1; attempt <= MAX_ATTEMPTS; ++attempt) {
        std::string entered = UI::getPassword(
            "Enter password [Attempt " + std::to_string(attempt) + "/" +
            std::to_string(MAX_ATTEMPTS) + "]: ");

        if (verifyPassword(entered, stored)) {
            UI::printSuccess("Access granted. Welcome!");
            return true;
        }
        if (attempt < MAX_ATTEMPTS)
            UI::printError("Wrong password. Try again.");
    }
    UI::printError("Too many failed attempts. Exiting.");
    return false;
}

void changePassword(const std::string& passFile) {
    std::string stored;
    loadPassword(passFile, stored);

    std::string current = UI::getPassword("Enter current password: ");
    if (!verifyPassword(current, stored)) {
        UI::printError("Current password is incorrect.");
        return;
    }

    std::string newPass = UI::getPassword("Enter new password: ");
    std::string confirm = UI::getPassword("Confirm new password: ");

    if (newPass.empty()) {
        UI::printError("Password cannot be empty.");
        return;
    }
    if (newPass != confirm) {
        UI::printError("Passwords do not match.");
        return;
    }

    savePassword(passFile, newPass);
    UI::printSuccess("Password changed successfully.");
}

} // namespace Auth
