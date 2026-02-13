#pragma once
#include <vector>
#include <optional>
#include "model/Transaction.h"

class Ledger {
public:
    int add(const Date& date, TransactionType type, double amount, const std::string& description);
    bool removeById(int id);

    const std::vector<Transaction>& all() const { return txs_; }

    std::optional<Transaction> findById(int id) const;

    double balance() const;

    std::vector<Transaction> filterByType(TransactionType type) const;
    std::vector<Transaction> filterByDateRange(const Date& from, const Date& to) const;

    // usato dallo storage quando carica da file
    void clear();
    void addLoaded(const Transaction& t);
    int nextId() const { return nextId_; }

private:
    std::vector<Transaction> txs_;
    int nextId_{1};
};
