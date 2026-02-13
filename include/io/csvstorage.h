#pragma once
#include <string>
#include "model/Ledger.h"

class CsvStorage {
public:
    // salva con header
    void save(const Ledger& ledger, const std::string& path) const;

    // carica (se il file non esiste -> eccezione)
    Ledger load(const std::string& path) const;

private:
    static std::string typeToString(TransactionType t);
    static TransactionType typeFromString(const std::string& s);


    static std::string escapeField(const std::string& s);
    static std::vector<std::string> splitCsvLine(const std::string& line);