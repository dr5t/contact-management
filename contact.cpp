#include "contact.h"
#include <algorithm>
#include <sstream>
#include <cctype>

std::string Contact::toLower(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return result;
}

bool Contact::isValidPhone(const std::string& phone) {
    std::string digits;
    for (char c : phone) {
        if (std::isdigit(c)) digits += c;
        else if (c == '+' && digits.empty()) continue;
    }
    return digits.size() == 10 || digits.size() == 12;
}

bool Contact::isValidEmail(const std::string& email) {
    if (email.empty()) return true;
    size_t atPos = email.find('@');
    if (atPos == std::string::npos || atPos == 0) return false;
    size_t dotPos = email.find('.', atPos);
    if (dotPos == std::string::npos || dotPos == email.size() - 1) return false;
    return true;
}

Contact Contact::deserialise(const std::string& line) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, '|'))
        tokens.push_back(token);

    if (tokens.size() < 5) return Contact();

    Contact c;
    c.name       = tokens[0];
    c.phone      = tokens[1];
    c.email      = tokens[2];
    c.address    = tokens[3];
    c.isFavorite = (tokens[4] == "1");
    return c;
}
