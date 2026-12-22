#ifndef ADDEVERYTHINGELSE_H
#define ADDEVERYTHINGELSE_H

#include "csv.hpp"
#include "SQLiteCpp/SQLiteCpp.h"

void loadTableFromCsv(SQLite::Database &db, const std::string &tableName, csv::CSVReader &reader);

#endif // ADDEVERYTHINGELSE_H
