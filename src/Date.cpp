#include "Date.h"
#include <stdexcept>
#include <sstream>
#include <iomanip>

Date::Date(int y, int m, int d) : y_(y), m_(m), d_(d) {
    if (!isValid(y_, m_, d_)) {
        throw std::invalid_argument("Invalid date");
    }
}

bool Date::isValid(int y, int m, int d) {
    if (y < 0) return false;
    if (m < 1 || m > 12) return false;
    if (d < 1) return false;

    int maxDay = 31;
    switch (m) {
        case 4: case 6: case 9: case 11: maxDay = 30; break;
        case 2: {
            bool leap = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
            maxDay = leap ? 29 : 28;
            break;
        }
        default: maxDay = 31;
    }
    return d <= maxDay;
}

Date Date::fromString(const std::string& s) {
    // atteso: YYYY-MM-DD
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') {
        throw std::invalid_argument("Date must be YYYY-MM-DD");
    }
    int y = std::stoi(s.substr(0, 4));
    int m = std::stoi(s.substr(5, 2));
    int d = std::stoi(s.substr(8, 2));
    return Date(y, m, d);
}

std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setw(4) << std::setfill('0') << y_ << "-"
        << std::setw(2) << std::setfill('0') << m_ << "-"
        << std::setw(2) << std::setfill('0') << d_;
    return oss.str();
}

bool Date::operator==(const Date& other) const {
    return y_ == other.y_ && m_ == other.m_ && d_ == other.d_;
}

bool Date::operator<(const Date& other) const {
    if (y_ != other.y_) return y_ < other.y_;
    if (m_ != other.m_) return m_ < other.m_;
    return d_ < other.d_;
}
