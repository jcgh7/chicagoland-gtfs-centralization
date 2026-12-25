#ifndef CGTFSCSU_H
#define CGTFSCSU_H

#include "csv.hpp"
#include "SQLiteCpp/SQLiteCpp.h"

#include <map>
std::map<std::string, std::string> defaultValues = {
    {"shape_dist_traveled", ""},
    {"drop_off_type", "0"},
    {"stop_headsign", ""},
    {"center_boarding", ""},
    {"south_boarding", ""},
    {"bikes_allowed", "1"},
    {"stop_desc", ""},
    {"zone_id", ""},
    {"wheelchair_boarding", "0"},
    {"stop_url", ""},
    {"parent_station", ""},
    {"agency_email", ""}
};

#include <filesystem>
namespace fs = std::filesystem;

#include <algorithm>
#include <string>
#include <fstream>
#include <iterator>

void importCSVToDbSetHeaders(SQLite::Database &db, const std::string &csvFilePath, const std::string &tableName, const std::vector<std::string> &headers);
void findTransfers(SQLite::Database &db, double transfer_distance_meters);
bool cleanMetraFiles(const fs::path& directoryPath);
bool cleanFile(const fs::path& filePath, bool& changed);
void moveInformationToStopTimes(SQLite::Database &db, const std::string &csvFilePath, const std::string columnNameInDatabase, const std::string columnNameInCSV);
void fixCTADirection(SQLite::Database &db);
void fixMetraWheelchairBoarding(SQLite::Database &db);
void fixMissingRouteShortNames(SQLite::Database &db);
void addCTAStopURLs(SQLite::Database &db);
void addMetraPhoneNumber(SQLite::Database &db);
void updateCTABikeInfo(SQLite::Database &db);

#endif
