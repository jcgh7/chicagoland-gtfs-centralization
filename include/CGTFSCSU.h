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
    {"wheelchair_boarding", "1"},
    {"stop_url", ""},
    {"parent_station", ""}
};

#include <filesystem>
namespace fs = std::filesystem;

#include <algorithm>
#include <string>

void importCSVToDbSetHeaders(SQLite::Database &db, const std::string &csvFilePath, const std::string &tableName, const std::vector<std::string> &headers);

#endif
