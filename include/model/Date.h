#pragma once
#include <string>

class Date {
public:

    Date() = default;
    Date(int y, int m, int d);

    static Date fromString(const std::string& s); // può lanciare std::invalid_argument
    std::string toString() const;

    int year() const { return y_; }
    int month() const { return m_; }
    int day() const { return d_; }

    bool operator==(const Date& other) const;
    bool operator<(const Date& other) const;

private:
    int y_{1970};
    int m_{1};
    int d_{1};

    static bool isValid(int y, int m, int d);
};
