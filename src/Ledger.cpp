#include "model/Ledger.h"
#include <algorithm>

int Ledger::add(const Date& date, TransactionType type, double amount, const std::string& description) {
    int id = nextId_;
    Transaction t(id, date, type, amount, description);
    txs_.push_back(t);
    nextId_++;
    return id;
}

bool Ledger::removeById(int id) {
    auto oldSize = txs_.size();
    txs_.erase(std::remove_if(txs_.begin(), txs_.end(),
                             [id](const Transaction& t) { return t.id() == id; }),
              txs_.end());
    return txs_.size() != oldSize;
}

std::optional<Transaction> Ledger::findById(int id) const {
    for (const auto& t : txs_) {
        if (t.id() == id) return t;
    }
    return std::nullopt;
}

double Ledger::balance() const {
    double sum = 0.0;
    for (const auto& t : txs_) sum += t.signedAmount();
    return sum;
}

std::vector<Transaction> Ledger::filterByType(TransactionType type) const {
    std::vector<Transaction> out;
    for (const auto& t : txs_) {
        if (t.type() == type) out.push_back(t);
    }
    return out;
}

std::vector<Transaction> Ledger::filterByDateRange(const Date& from, const Date& to) const {
    std::vector<Transaction> out;
    for (const auto& t : txs_) {
        if (!(t.date() < from) && !(to < t.date())) {
            out.push_back(t);
        }
    }
    return out;
}

void Ledger::clear() {
    txs_.clear();
    nextId_ = 1;
}

void Ledger::addLoaded(const Transaction& t) {
    txs_.push_back(t);
    if (t.id() >= nextId_) nextId_ = t.id() + 1;
}
