#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "model/Ledger.h"
#include "model/Date.h"

using Catch::Approx;

TEST_CASE("Ledger: add() assigns increasing ids and balance() works") {
    Ledger ledger;

    int id1 = ledger.add(Date::fromString("2025-01-10"), TransactionType::IN, 100.0, "deposit");
    int id2 = ledger.add(Date::fromString("2025-01-11"), TransactionType::OUT, 40.0, "withdraw");

    REQUIRE(id1 == 1);
    REQUIRE(id2 == 2);
    REQUIRE(ledger.all().size() == 2);
    REQUIRE(ledger.balance() == Approx(60.0));
}

TEST_CASE("Ledger: removeById() removes transaction and updates balance") {
    Ledger ledger;

    int id1 = ledger.add(Date::fromString("2025-01-10"), TransactionType::IN, 100.0, "deposit");
    int id2 = ledger.add(Date::fromString("2025-01-11"), TransactionType::OUT, 30.0, "withdraw");

    REQUIRE(ledger.balance() == Approx(70.0));

    REQUIRE(ledger.removeById(id2));
    REQUIRE(ledger.all().size() == 1);
    REQUIRE(ledger.balance() == Approx(100.0));

    REQUIRE_FALSE(ledger.removeById(999));
}

TEST_CASE("Ledger: findById() returns optional correctly") {
    Ledger ledger;

    int id = ledger.add(Date::fromString("2025-01-10"), TransactionType::IN, 50.0, "deposit");

    auto found = ledger.findById(id);
    REQUIRE(found.has_value());
    REQUIRE(found->id() == id);

    auto notFound = ledger.findById(999);
    REQUIRE_FALSE(notFound.has_value());
}

TEST_CASE("Ledger: filterByType() returns only matching transactions") {
    Ledger ledger;

    ledger.add(Date::fromString("2025-01-10"), TransactionType::IN, 10.0, "a");
    ledger.add(Date::fromString("2025-01-11"), TransactionType::OUT, 5.0, "b");
    ledger.add(Date::fromString("2025-01-12"), TransactionType::IN, 20.0, "c");

    auto ins = ledger.filterByType(TransactionType::IN);
    REQUIRE(ins.size() == 2);

    auto outs = ledger.filterByType(TransactionType::OUT);
    REQUIRE(outs.size() == 1);
}
