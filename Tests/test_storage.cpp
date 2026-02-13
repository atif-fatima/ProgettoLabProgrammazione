#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "io/CsvStorage.h"
#include <cstdio>

TEST_CASE("CsvStorage save and load round-trip", "[storage]") {
    Ledger ledger;
    ledger.add(Date::fromString("2026-02-01"), TransactionType::IN, 1000.0, "salary");
    ledger.add(Date::fromString("2026-02-03"), TransactionType::OUT, 25.5, "groceries;milk");
    ledger.add(Date::fromString("2026-02-04"), TransactionType::OUT, 5.0, "coffee \"bar\"");

    CsvStorage storage;
    const std::string path = "test_ledger.csv";

    storage.save(ledger, path);
    Ledger loaded = storage.load(path);

    REQUIRE(loaded.all().size() == ledger.all().size());
    REQUIRE(loaded.balance() == Catch::Approx(ledger.balance()));

    REQUIRE(loaded.all()[1].description() == "groceries;milk");
    REQUIRE(loaded.all()[2].description() == "coffee \"bar\"");

    std::remove(path.c_str());
}
