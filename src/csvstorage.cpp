#include "io/CsvStorage.h"
#include <fstream>
#include <stdexcept>
#include <sstream>

std::string CsvStorage::typeToString(TransactionType t) {
    return (t == TransactionType::IN) ? "IN" : "OUT";
}

TransactionType CsvStorage::typeFromString(const std::string& s) {
    if (s == "IN") return TransactionType::IN;
    if (s == "OUT") return TransactionType::OUT;
    throw std::invalid_argument("Invalid transaction type: " + s);
}

std::string CsvStorage::escapeField(const std::string& s) {
    // Se contiene ';' o '"' o newline -> mettiamo tra virgolette e raddoppiamo le virgolette interne
    bool needQuotes = false;
    for (char c : s) {
        if (c == ';' || c == '"' || c == '\n' || c == '\r') { needQuotes = true; break; }
    }
    if (!needQuotes) return s;

    std::string out = "\"";
    for (char c : s) {
        if (c == '"') out += "\"\"";
        else out += c;
    }
    out += "\"";
    return out;
}

std::vector<std::string> CsvStorage::splitCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string cur;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (inQuotes) {
            if (c == '"') {
                // "" -> una virgoletta
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    cur += '"';
                    i++;
                } else {
                    inQuotes = false;
                }
            } else {
                cur += c;
            }
        } else {
            if (c == ';') {
                fields.push_back(cur);
                cur.clear();
            } else if (c == '"') {
                inQuotes = true;
            } else {
                cur += c;
            }
        }
    }
    fields.push_back(cur);
    return fields;
}

void CsvStorage::save(const Ledger& ledger, const std::string& path) const {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("Cannot open file for writing: " + path);

    out << "id;date;type;amount;description\n";
    for (const auto& t : ledger.all()) {
        out << t.id() << ";"
            << t.date().toString() << ";"
            << typeToString(t.type()) << ";"
            << t.amount() << ";"
            << escapeField(t.description())
            << "\n";
    }
}

Ledger CsvStorage::load(const std::string& path) const {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot open file for reading: " + path);

    Ledger ledger;
    std::string line;

    // header (prima riga)
    if (!std::getline(in, line)) return ledger;

    int lineNo = 1;
    while (std::getline(in, line)) {
        lineNo++;
        if (line.empty()) continue;

        auto fields = splitCsvLine(line);
        if (fields.size() != 5) {
            throw std::runtime_error("Malformed CSV at line " + std::to_string(lineNo));
        }

        int id = std::stoi(fields[0]);
        Date date = Date::fromString(fields[1]);
        TransactionType type = typeFromString(fields[2]);
        double amount = std::stod(fields[3]);
        std::string desc = fields[4];

        Transaction t(id, date, type, amount, desc);
        ledger.addLoaded(t);
    }

    return ledger;
}
