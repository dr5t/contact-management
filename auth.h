#pragma once
#include <string>

namespace Auth {
    inline const std::string DEFAULT_PASS = "admin123";

    bool        loadPassword  (const std::string& passFile, std::string& storedHash);
    void        savePassword  (const std::string& passFile, const std::string& pass);
    bool        verifyPassword(const std::string& entered, const std::string& stored);
    bool        authenticate  (const std::string& passFile);
    void        changePassword(const std::string& passFile);
    std::string hashString    (const std::string& s);
}
