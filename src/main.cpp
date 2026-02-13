#include <iostream>
#include <string>
#include <limits>

#include "model/Ledger.h"
#include "io/CsvStorage.h"

static void printMenu() {
    std::cout << "\n=== Bank Transactions ===\n";
    std::cout << "1) Add IN (deposit)\n";
    std::cout << "2) Add OUT (withdraw)\n";
    std::cout << "3) List all\n";
    std::cout << "4) Show balance\n";
    std::cout << "5) Remove by id\n";
    std::cout << "6) Save to CSV\n";
    std::cout << "7) Load from CSV\n";
    std::cout << "0) Exit\n";
    std::cout << "Choice: ";
}

static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

static double readDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        double x;
        if (std::cin >> x) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return x;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid number. Try again.\n";
    }
}

static int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int x;
        if (std::cin >> x) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return x;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid integer. Try again.\n";
    }
}

static void listAll(const Ledger& ledger) {
    std::cout << "\n--- Transactions (" << ledger.all().size() << ") ---\n";
    for (const auto& t : ledger.all()) {
        std::cout << "ID " << t.id()
                  << " | " << t.date().toString()
                  << " | " << (t.type() == TransactionType::IN ? "IN " : "OUT")
                  << " | " << t.amount()
                  << " | " << t.description()
                  << "\n";
    }
}

int main() {
    Ledger ledger;
    CsvStorage storage;

    while (true) {
        printMenu();
        int choice = readInt("");

        try {
            if (choice == 0) {
                std::cout << "Bye!\n";
                break;
            } else if (choice == 1 || choice == 2) {
                std::string dateStr = readLine("Date (YYYY-MM-DD): ");
                Date date = Date::fromString(dateStr);
                double amount = readDouble("Amount (>0): ");
                std::string desc = readLine("Description: ");

                TransactionType type = (choice == 1) ? TransactionType::IN : TransactionType::OUT;
                int id = ledger.add(date, type, amount, desc);
                std::cout << "Added transaction with id: " << id << "\n";
            } else if (choice == 3) {
                listAll(ledger);
            } else if (choice == 4) {
                std::cout << "Balance: " << ledger.balance() << "\n";
            } else if (choice == 5) {
                int id = readInt("Id to remove: ");
                bool ok = ledger.removeById(id);
                std::cout << (ok ? "Removed.\n" : "Not found.\n");
            } else if (choice == 6) {
                std::string path = readLine("CSV path to save (e.g. ledger.csv): ");
                storage.save(ledger, path);
                std::cout << "Saved.\n";
            } else if (choice == 7) {
                std::string path = readLine("CSV path to load: ");
                ledger = storage.load(path);
                std::cout << "Loaded. Next id: " << ledger.nextId() << "\n";
            } else {
                std::cout << "Unknown choice.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    return 0;
}
