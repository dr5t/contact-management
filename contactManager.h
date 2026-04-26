#pragma once
#include "contact.h"
#include <vector>
#include <string>

class ContactManager {
private:
    std::vector<Contact> contacts;
    std::string          dataFile;
    bool                 isSorted;

    void   bubbleSort();
    void   selectionSort();
    int    binarySearch(const std::string& name) const;
    bool   phoneExists(const std::string& phone) const;

public:
    explicit ContactManager(const std::string& filename);
    ~ContactManager();

    void loadFromFile();
    void saveToFile()  const;
    void exportBackup(const std::string& backupFile) const;

    bool addContact   (const Contact& c);
    bool updateContact(const std::string& phone, const Contact& updated);
    bool deleteContact(const std::string& phone);
    void deleteAll();

    void displayAll     () const;
    void displayTabular () const;
    void displayFavorites() const;

    std::vector<Contact> linearSearchByName (const std::string& query) const;
    std::vector<Contact> binarySearchByName (const std::string& name);
    std::vector<Contact> searchByPhone      (const std::string& phone) const;
    std::vector<Contact> partialNameSearch  (const std::string& prefix) const;

    void sortByName          ();
    void sortByNameBubble    ();
    void sortByNameSelection ();

    bool toggleFavorite(const std::string& phone);

    int  count()   const { return static_cast<int>(contacts.size()); }
    bool isEmpty() const { return contacts.empty(); }

    const std::vector<Contact>& getContacts() const { return contacts; }
};
