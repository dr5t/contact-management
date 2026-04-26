#pragma once
#include <string>
#include <vector>

class Contact {
public:
    std::string name;
    std::string phone;
    std::string email;
    std::string address;
    bool        isFavorite;

    Contact() : isFavorite(false) {}

    Contact(const std::string& name,
            const std::string& phone,
            const std::string& email,
            const std::string& address,
            bool isFavorite = false)
        : name(name), phone(phone), email(email),
          address(address), isFavorite(isFavorite) {}

    bool operator<(const Contact& other) const {
        std::string a = toLower(name);
        std::string b = toLower(other.name);
        return a < b;
    }

    bool operator==(const Contact& other) const {
        return phone == other.phone;
    }

    std::string serialise() const {
        return name + "|" + phone + "|" + email + "|" + address
             + "|" + (isFavorite ? "1" : "0");
    }

    static Contact deserialise(const std::string& line);
    static bool isValidPhone(const std::string& phone);
    static bool isValidEmail(const std::string& email);
    static std::string toLower(const std::string& s);
};
