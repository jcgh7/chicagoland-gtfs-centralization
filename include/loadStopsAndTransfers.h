#ifndef LOAD_STOPS_AND_TRANSFERS_H
#define LOAD_STOPS_AND_TRANSFERS_H

#include "csv.hpp"
#include "SQLiteCpp/SQLiteCpp.h"

void loadStopsIntoDb(SQLite::Database &db, csv::CSVReader &reader);
void findTransfers(SQLite::Database &db, double transfer_distance_meters);

#endif