#include "contactManager.h"
#include "ui.h"
#include "auth.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <sys/stat.h>

void handleAdd      (ContactManager& mgr);
void handleView     (ContactManager& mgr);
void handleSearch   (ContactManager& mgr);
void handleUpdate   (ContactManager& mgr);
void handleDelete   (ContactManager& mgr);
void handleSort     (ContactManager& mgr);
void handleFavorite (ContactManager& mgr);
void handleExport   (ContactManager& mgr);
void handleDeleteAll(ContactManager& mgr);

static std::string getDataDir() {
    const char* home = std::getenv("HOME");
    if (!home) home = "/tmp";
    std::string dir = std::string(home) + "/.cms";
    mkdir(dir.c_str(), 0700);
    return dir;
}

int main() {
    std::string dataDir  = getDataDir();
    std::string dataFile = dataDir + "/contacts.dat";
    std::string passFile = dataDir + "/password.hash";

    UI::printBanner();
    if (!Auth::authenticate(passFile)) return 1;
    UI::pause();

    ContactManager mgr(dataFile);
    UI::printSuccess("Contacts loaded. Total: " + std::to_string(mgr.count()));

    bool running = true;
    while (running) {
        UI::printBanner();
        std::cout << "  Total contacts: " << UI::BOLD << mgr.count() << UI::RESET << "\n\n";
        UI::printMainMenu();

        int choice = UI::getInt("  >  Choose an option [0-9]: ", 0, 9);

        switch (choice) {
            case 1: handleAdd      (mgr); break;
            case 2: handleView     (mgr); break;
            case 3: handleSearch   (mgr); break;
            case 4: handleUpdate   (mgr); break;
            case 5: handleDelete   (mgr); break;
            case 6: handleSort     (mgr); break;
            case 7: handleFavorite (mgr); break;
            case 8: handleExport   (mgr); break;
            case 9: handleDeleteAll(mgr); break;
            case 0:
                running = false;
                break;
        }

        if (running) UI::pause();
    }

    mgr.saveToFile();
    UI::clearScreen();
    std::cout << UI::CYAN << UI::BOLD
              << "\n  Goodbye! Contacts saved to " << dataFile << "\n\n"
              << UI::RESET;
    return 0;
}

void handleAdd(ContactManager& mgr) {
    UI::printInfo("-- Add New Contact --");
    Contact c = UI::inputContact();

    if (mgr.addContact(c)) {
        UI::printSuccess("Contact \"" + c.name + "\" added successfully.");
    } else {
        UI::printError("Duplicate phone number! A contact with " + c.phone + " already exists.");
    }
}

void handleView(ContactManager& mgr) {
    if (mgr.isEmpty()) { UI::printWarning("No contacts to display."); return; }

    UI::printDisplayMenu();
    int choice = UI::getInt("  >  Choose view [0-2]: ", 0, 2);

    switch (choice) {
        case 1: mgr.displayAll();     break;
        case 2: mgr.displayTabular(); break;
        case 0: return;
    }
}

void handleSearch(ContactManager& mgr) {
    if (mgr.isEmpty()) { UI::printWarning("No contacts to search."); return; }

    UI::printSearchMenu();
    int choice = UI::getInt("  >  Choose search type [0-4]: ", 0, 4);
    if (choice == 0) return;

    std::vector<Contact> results;

    switch (choice) {
        case 1: {
            std::string q = UI::getLine("Enter name to search: ");
            UI::printInfo("Running Linear Search...");
            results = mgr.linearSearchByName(q);
            UI::printContactList(results, "Linear Search Results");
            break;
        }
        case 2: {
            std::string q = UI::getLine("Enter exact name: ");
            UI::printInfo("Running Binary Search (list will be auto-sorted)...");
            results = mgr.binarySearchByName(q);
            UI::printContactList(results, "Binary Search Results");
            break;
        }
        case 3: {
            std::string q = UI::getLine("Enter phone (or part of it): ");
            results = mgr.searchByPhone(q);
            UI::printContactList(results, "Phone Search Results");
            break;
        }
        case 4: {
            std::string q = UI::getLine("Enter name prefix (e.g. \"Ra\" for Rahul): ");
            results = mgr.partialNameSearch(q);
            UI::printContactList(results, "Suggestions for \"" + q + "\"");
            break;
        }
    }
}

void handleUpdate(ContactManager& mgr) {
    if (mgr.isEmpty()) { UI::printWarning("No contacts to update."); return; }

    std::string phone = UI::getLine("Enter phone number of contact to update: ");
    auto results = mgr.searchByPhone(phone);
    if (results.empty()) {
        UI::printError("No contact found with phone: " + phone);
        return;
    }

    UI::printContactCard(results[0]);
    UI::printInfo("Leave a field blank to keep existing value.");
    Contact updated = UI::inputContact(true, &results[0]);

    if (mgr.updateContact(results[0].phone, updated)) {
        UI::printSuccess("Contact updated successfully.");
    } else {
        UI::printError("Update failed — duplicate phone number.");
    }
}

void handleDelete(ContactManager& mgr) {
    if (mgr.isEmpty()) { UI::printWarning("No contacts to delete."); return; }

    std::string phone = UI::getLine("Enter phone number of contact to delete: ");
    auto results = mgr.searchByPhone(phone);
    if (results.empty()) {
        UI::printError("No contact found with phone: " + phone);
        return;
    }

    UI::printContactCard(results[0]);
    if (UI::confirm("Are you sure you want to delete \"" + results[0].name + "\"?")) {
        mgr.deleteContact(results[0].phone);
        UI::printSuccess("Contact deleted.");
    } else {
        UI::printInfo("Deletion cancelled.");
    }
}

void handleSort(ContactManager& mgr) {
    if (mgr.isEmpty()) { UI::printWarning("No contacts to sort."); return; }

    UI::printSortMenu();
    int choice = UI::getInt("  >  Choose sort algorithm [0-3]: ", 0, 3);

    switch (choice) {
        case 1:
            mgr.sortByName();
            UI::printSuccess("Contacts sorted alphabetically using STL sort.");
            break;
        case 2:
            mgr.sortByNameBubble();
            UI::printSuccess("Contacts sorted alphabetically using Bubble Sort.");
            break;
        case 3:
            mgr.sortByNameSelection();
            UI::printSuccess("Contacts sorted alphabetically using Selection Sort.");
            break;
        case 0: return;
    }

    if (UI::confirm("View sorted contacts now?"))
        mgr.displayTabular();
}

void handleFavorite(ContactManager& mgr) {
    if (mgr.isEmpty()) { UI::printWarning("No contacts."); return; }

    std::cout << "\n";
    std::cout << "  1. View Favorite Contacts\n";
    std::cout << "  2. Toggle Favorite (mark/unmark)\n";
    std::cout << "  0. Back\n\n";
    int choice = UI::getInt("  >  [0-2]: ", 0, 2);

    switch (choice) {
        case 1:
            mgr.displayFavorites();
            break;
        case 2: {
            std::string phone = UI::getLine("Enter phone number: ");
            if (mgr.toggleFavorite(phone))
                UI::printSuccess("Favorite status toggled.");
            else
                UI::printError("Contact not found.");
            break;
        }
        case 0: return;
    }
}

void handleExport(ContactManager& mgr) {
    if (mgr.isEmpty()) { UI::printWarning("No contacts to export."); return; }

    std::string filename = UI::getLine("Enter backup filename [contacts_backup.dat]: ");
    if (filename.empty()) filename = "contacts_backup.dat";

    mgr.exportBackup(filename);
    UI::printSuccess("Backup saved to: " + filename);
    UI::printInfo("Total contacts exported: " + std::to_string(mgr.count()));
}

void handleDeleteAll(ContactManager& mgr) {
    if (mgr.isEmpty()) { UI::printWarning("No contacts to delete."); return; }

    UI::printWarning("This will permanently delete ALL " + std::to_string(mgr.count()) + " contact(s)!");
    if (UI::confirm("Are you absolutely sure?")) {
        mgr.deleteAll();
        UI::printSuccess("All contacts deleted.");
    } else {
        UI::printInfo("Operation cancelled.");
    }
}
