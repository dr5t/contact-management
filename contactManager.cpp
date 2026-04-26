#include "contactManager.h"
#include "ui.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <iomanip>

ContactManager::ContactManager(const std::string& filename)
    : dataFile(filename), isSorted(false)
{
    loadFromFile();
}

ContactManager::~ContactManager() {
    saveToFile();
}

void ContactManager::loadFromFile() {
    std::ifstream file(dataFile);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        contacts.push_back(Contact::deserialise(line));
    }
    file.close();
    isSorted = false;
}

void ContactManager::saveToFile() const {
    std::ofstream file(dataFile);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not open " << dataFile << " for writing.\n";
        return;
    }
    for (const auto& c : contacts)
        file << c.serialise() << "\n";
    file.close();
}

void ContactManager::exportBackup(const std::string& backupFile) const {
    std::ofstream file(backupFile);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not create backup file " << backupFile << "\n";
        return;
    }
    file << "# Contact Management System Backup\n";
    file << "# Name | Phone | Email | Address | Favorite\n";
    for (const auto& c : contacts)
        file << c.serialise() << "\n";
    file.close();
}

bool ContactManager::addContact(const Contact& c) {
    if (phoneExists(c.phone)) return false;
    contacts.push_back(c);
    isSorted = false;
    return true;
}

bool ContactManager::updateContact(const std::string& phone, const Contact& updated) {
    for (auto& c : contacts) {
        if (c.phone == phone) {
            if (updated.phone != phone && phoneExists(updated.phone))
                return false;
            c = updated;
            isSorted = false;
            return true;
        }
    }
    return false;
}

bool ContactManager::deleteContact(const std::string& phone) {
    auto it = std::remove_if(contacts.begin(), contacts.end(),
                             [&](const Contact& c){ return c.phone == phone; });
    if (it == contacts.end()) return false;
    contacts.erase(it, contacts.end());
    return true;
}

void ContactManager::deleteAll() {
    contacts.clear();
    isSorted = false;
}

static void printSeparator(char ch = '-', int width = 80) {
    std::cout << std::string(width, ch) << "\n";
}

void ContactManager::displayAll() const {
    if (contacts.empty()) {
        UI::printWarning("No contacts found.");
        return;
    }
    int idx = 1;
    for (const auto& c : contacts) {
        printSeparator();
        std::cout << "  #" << idx++ << (c.isFavorite ? "  * FAVORITE" : "") << "\n";
        std::cout << "  Name    : " << c.name    << "\n";
        std::cout << "  Phone   : " << c.phone   << "\n";
        std::cout << "  Email   : " << (c.email.empty()   ? "-" : c.email)   << "\n";
        std::cout << "  Address : " << (c.address.empty() ? "-" : c.address) << "\n";
    }
    printSeparator();
    std::cout << "  Total contacts: " << contacts.size() << "\n";
    printSeparator();
}

void ContactManager::displayTabular() const {
    if (contacts.empty()) {
        UI::printWarning("No contacts found.");
        return;
    }
    const int W_IDX   = 4;
    const int W_NAME  = 22;
    const int W_PHONE = 14;
    const int W_EMAIL = 26;
    const int W_FAV   = 5;

    printSeparator('=', 75);
    std::cout << std::left
              << std::setw(W_IDX)   << "#"
              << std::setw(W_NAME)  << "Name"
              << std::setw(W_PHONE) << "Phone"
              << std::setw(W_EMAIL) << "Email"
              << std::setw(W_FAV)   << "Fav"
              << "\n";
    printSeparator('-', 75);

    int idx = 1;
    for (const auto& c : contacts) {
        std::string name  = c.name.size()  > 20 ? c.name.substr(0, 19)  + "~" : c.name;
        std::string email = c.email.size() > 24 ? c.email.substr(0, 23) + "~" : c.email;
        std::cout << std::left
                  << std::setw(W_IDX)   << idx++
                  << std::setw(W_NAME)  << name
                  << std::setw(W_PHONE) << c.phone
                  << std::setw(W_EMAIL) << (email.empty() ? "-" : email)
                  << std::setw(W_FAV)   << (c.isFavorite ? "*" : "")
                  << "\n";
    }
    printSeparator('=', 75);
    std::cout << "  Total: " << contacts.size() << " contact(s)\n";
}

void ContactManager::displayFavorites() const {
    bool found = false;
    int  idx   = 1;
    for (const auto& c : contacts) {
        if (!c.isFavorite) continue;
        if (!found) {
            printSeparator('=');
            std::cout << "              * FAVORITE CONTACTS *\n";
            printSeparator('=');
            found = true;
        }
        std::cout << "  #" << idx++ << "\n";
        std::cout << "  Name    : " << c.name    << "\n";
        std::cout << "  Phone   : " << c.phone   << "\n";
        std::cout << "  Email   : " << (c.email.empty()   ? "-" : c.email)   << "\n";
        std::cout << "  Address : " << (c.address.empty() ? "-" : c.address) << "\n";
        printSeparator();
    }
    if (!found) UI::printWarning("No favorite contacts.");
}

std::vector<Contact> ContactManager::linearSearchByName(const std::string& query) const {
    std::string lq = Contact::toLower(query);
    std::vector<Contact> result;
    for (const auto& c : contacts) {
        if (Contact::toLower(c.name).find(lq) != std::string::npos)
            result.push_back(c);
    }
    return result;
}

int ContactManager::binarySearch(const std::string& name) const {
    int lo = 0, hi = static_cast<int>(contacts.size()) - 1;
    std::string lName = Contact::toLower(name);
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        std::string midName = Contact::toLower(contacts[mid].name);
        if (midName == lName)      return mid;
        else if (midName < lName) lo = mid + 1;
        else                       hi = mid - 1;
    }
    return -1;
}

std::vector<Contact> ContactManager::binarySearchByName(const std::string& name) {
    if (!isSorted) sortByName();

    std::vector<Contact> result;
    int idx = binarySearch(name);
    if (idx == -1) return result;

    result.push_back(contacts[idx]);

    int lo = idx - 1;
    while (lo >= 0 && Contact::toLower(contacts[lo].name) == Contact::toLower(name)) {
        result.push_back(contacts[lo--]);
    }
    int hi = idx + 1;
    while (hi < (int)contacts.size() && Contact::toLower(contacts[hi].name) == Contact::toLower(name)) {
        result.push_back(contacts[hi++]);
    }
    return result;
}

std::vector<Contact> ContactManager::searchByPhone(const std::string& phone) const {
    std::vector<Contact> result;
    for (const auto& c : contacts) {
        if (c.phone.find(phone) != std::string::npos)
            result.push_back(c);
    }
    return result;
}

std::vector<Contact> ContactManager::partialNameSearch(const std::string& prefix) const {
    std::string lp = Contact::toLower(prefix);
    std::vector<Contact> result;
    for (const auto& c : contacts) {
        std::string ln = Contact::toLower(c.name);
        if (ln.rfind(lp, 0) == 0)
            result.push_back(c);
    }
    return result;
}

void ContactManager::sortByName() {
    std::sort(contacts.begin(), contacts.end());
    isSorted = true;
}

void ContactManager::bubbleSort() {
    int n = static_cast<int>(contacts.size());
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (contacts[j + 1] < contacts[j]) {
                std::swap(contacts[j], contacts[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    isSorted = true;
}

void ContactManager::selectionSort() {
    int n = static_cast<int>(contacts.size());
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j) {
            if (contacts[j] < contacts[minIdx])
                minIdx = j;
        }
        if (minIdx != i)
            std::swap(contacts[i], contacts[minIdx]);
    }
    isSorted = true;
}

void ContactManager::sortByNameBubble() {
    bubbleSort();
}

void ContactManager::sortByNameSelection() {
    selectionSort();
}

bool ContactManager::toggleFavorite(const std::string& phone) {
    for (auto& c : contacts) {
        if (c.phone == phone) {
            c.isFavorite = !c.isFavorite;
            return true;
        }
    }
    return false;
}

bool ContactManager::phoneExists(const std::string& phone) const {
    for (const auto& c : contacts)
        if (c.phone == phone) return true;
    return false;
}
