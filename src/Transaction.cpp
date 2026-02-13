#include "model/Transaction.h"
#include <stdexcept>

Transaction::Transaction(int id, const Date& date, TransactionType type, double amount, std::string description)
        : id_(id), date_(date), type_(type), amount_(amount), description_(std::move(description)) {
    validate(id_, amount_, description_);
}

void Transaction::validate(int id, double amount, const std::string& description) {
    if (id <= 0) throw std::invalid_argument("Transaction id must be > 0");
    if (amount <= 0.0) throw std::invalid_argument("Amount must be > 0");
    if (description.empty()) throw std::invalid_argument("Description cannot be empty");
}

double Transaction::signedAmount() const {
    return (type_ == TransactionType::IN) ? amount_ : -amount_;
}
