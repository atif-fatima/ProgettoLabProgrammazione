#pragma once
#include <string>
#include "model/Date.h"

enum class TransactionType { IN, OUT };

class Transaction {
public:
    Transaction() = default;
    Transaction(int id, const Date& date, TransactionType type, double amount, std::string description);

    int id() const { return id_; }
    const Date& date() const { return date_; }
    TransactionType type() const { return type_; }
    double amount() const { return amount_; }
    const std::string& description() const { return description_; }

    double signedAmount() const; // IN => +amount, OUT => -amount

private:
    int id_{0};
    Date date_{};
    TransactionType type_{TransactionType::IN};
    double amount_{0.0};
    std::string description_;

    static void validate(int id, double amount, const std::string& description);
};
