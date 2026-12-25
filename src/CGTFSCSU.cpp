#include "CGTFSCSU.h"
#include "CTAStopURLs.h"

int main(){
    printf("Welcome to the Chicagoland GTFS Centralization and Standardization Utility (CGTFSCSU)!\n");
    printf("CGTFSCSU starting...\n");
    fs::path ctaGTFSPath = "cta";
    fs::path metraGTFSPath = "metra";
    fs::path paceGTFSPath = "pace";
    printf("Cleaning Metra files...\n");
    if(!cleanMetraFiles(metraGTFSPath)){
        std::cerr << "Failed to clean Metra files." << std::endl;
        return 1;
    }
    if(fs::exists(ctaGTFSPath) && fs::is_directory(ctaGTFSPath) && fs::exists(metraGTFSPath) && fs::is_directory(metraGTFSPath) && fs::exists(paceGTFSPath) && fs::is_directory(paceGTFSPath)){
        printf("All GTFS directories exist.\n");
        try{
            SQLite::Database db("transit.db", SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE);
            printf("Initializing tables...\n");
            db.exec("CREATE TABLE IF NOT EXISTS agency (agency_id TEXT PRIMARY KEY, agency_name TEXT, agency_url TEXT, agency_timezone TEXT, agency_lang TEXT, agency_phone TEXT, agency_fare_url TEXT, agency_email TEXT)");
            db.exec("CREATE TABLE IF NOT EXISTS calendar_dates (service_id TEXT, date TEXT, exception_type INTEGER)");
            db.exec("CREATE TABLE IF NOT EXISTS calendar (service_id TEXT, monday INTEGER, tuesday INTEGER, wednesday INTEGER, thursday INTEGER, friday INTEGER, saturday INTEGER, sunday INTEGER, start_date TEXT, end_date TEXT)");
            db.exec("CREATE TABLE IF NOT EXISTS routes (route_id TEXT, agency_id TEXT, route_short_name TEXT, route_long_name TEXT, route_type INTEGER, route_url TEXT, route_color TEXT, route_text_color TEXT)");
            db.exec("CREATE TABLE IF NOT EXISTS shapes (shape_id TEXT, shape_pt_lat REAL, shape_pt_lon REAL, shape_pt_sequence INTEGER, shape_dist_traveled REAL)");
            db.exec("CREATE TABLE IF NOT EXISTS stop_times (trip_id TEXT, arrival_time TEXT, departure_time TEXT, stop_id TEXT, stop_sequence INTEGER, stop_headsign TEXT, pickup_type INTEGER, drop_off_type INTEGER, shape_dist_traveled REAL, center_boarding INTEGER, south_boarding INTEGER, bikes_allowed INTEGER)");
            db.exec("CREATE TABLE IF NOT EXISTS stops (stop_id TEXT PRIMARY KEY, stop_name TEXT, stop_desc TEXT, stop_lat REAL, stop_lon REAL, zone_id TEXT, stop_url TEXT, location_type INTEGER, parent_station TEXT, wheelchair_boarding INTEGER)");
            db.exec("CREATE TABLE IF NOT EXISTS trips (route_id TEXT, agency_id TEXT, service_id TEXT, trip_id TEXT PRIMARY KEY, direction STRING, block_id TEXT, shape_id TEXT)");
            db.exec("CREATE TABLE IF NOT EXISTS transfers (from_stop_id TEXT, to_stop_id TEXT, transfer_type INTEGER, crow_fly_distance_meters REAL)");
            db.exec("CREATE TABLE IF NOT EXISTS metra_fare_attributes (fare_id TEXT PRIMARY KEY, price REAL, currency_type TEXT, payment_method INTEGER, transfers INTEGER, transfer_duration INTEGER)");
            db.exec("CREATE TABLE IF NOT EXISTS metra_fare_rules (fare_id TEXT, origin_id TEXT, destination_id TEXT)");
            printf("Tables initialized, creating spatial index...\n");
            db.exec("CREATE VIRTUAL TABLE IF NOT EXISTS stop_spatial USING rtree(id, min_lat, max_lat, min_lon, max_lon)");
            printf("Spatial index created, importing GTFS data...\n");
            printf("Importing agencies...\n");
            importCSVToDbSetHeaders(db, "cta/agency.txt", "agency", {"agency_id", "agency_name", "agency_url", "agency_timezone", "agency_lang", "agency_phone", "agency_fare_url", "agency_email"});
            importCSVToDbSetHeaders(db, "metra/agency.txt", "agency", {"agency_id", "agency_name", "agency_url", "agency_timezone", "agency_lang", "agency_phone", "agency_fare_url", "agency_email"});
            importCSVToDbSetHeaders(db, "pace/agency.txt", "agency", {"agency_id", "agency_name", "agency_url", "agency_timezone", "agency_lang", "agency_phone", "agency_fare_url", "agency_email"});
            printf("Importing calendar_dates...\n");
            importCSVToDbSetHeaders(db, "cta/calendar_dates.txt", "calendar_dates", {"service_id", "date", "exception_type"});
            importCSVToDbSetHeaders(db, "metra/calendar_dates.txt", "calendar_dates", {"service_id", "date", "exception_type"});
            importCSVToDbSetHeaders(db, "pace/calendar_dates.txt", "calendar_dates", {"service_id", "date", "exception_type"});
            printf("Importing calendar...\n");
            importCSVToDbSetHeaders(db, "cta/calendar.txt", "calendar", {"service_id", "monday", "tuesday", "wednesday", "thursday", "friday", "saturday", "sunday", "start_date", "end_date"});
            importCSVToDbSetHeaders(db, "metra/calendar.txt", "calendar", {"service_id", "monday", "tuesday", "wednesday", "thursday", "friday", "saturday", "sunday", "start_date", "end_date"});
            importCSVToDbSetHeaders(db, "pace/calendar.txt", "calendar", {"service_id", "monday", "tuesday", "wednesday", "thursday", "friday", "saturday", "sunday", "start_date", "end_date"});
            printf("Importing routes...\n");
            importCSVToDbSetHeaders(db, "cta/routes.txt", "routes", {"route_id", "agency_id", "route_short_name", "route_long_name", "route_type", "route_url", "route_color", "route_text_color"});
            importCSVToDbSetHeaders(db, "metra/routes.txt", "routes", {"route_id", "agency_id", "route_short_name", "route_long_name", "route_type", "route_url", "route_color", "route_text_color"});
            importCSVToDbSetHeaders(db, "pace/routes.txt", "routes", {"route_id", "agency_id", "route_short_name", "route_long_name", "route_type", "route_url", "route_color", "route_text_color"});
            printf("Importing shapes...\n");
            importCSVToDbSetHeaders(db, "cta/shapes.txt", "shapes", {"shape_id", "shape_pt_lat", "shape_pt_lon", "shape_pt_sequence", "shape_dist_traveled"});
            importCSVToDbSetHeaders(db, "metra/shapes.txt", "shapes", {"shape_id", "shape_pt_lat", "shape_pt_lon", "shape_pt_sequence", "shape_dist_traveled"});
            importCSVToDbSetHeaders(db, "pace/shapes.txt", "shapes", {"shape_id", "shape_pt_lat", "shape_pt_lon", "shape_pt_sequence", "shape_dist_traveled"});
            printf("Importing stop_times...\n");
            importCSVToDbSetHeaders(db, "cta/stop_times.txt", "stop_times", {"trip_id", "arrival_time", "departure_time", "stop_id", "stop_sequence", "stop_headsign", "pickup_type", "drop_off_type", "shape_dist_traveled", "center_boarding", "south_boarding", "bikes_allowed"});
            importCSVToDbSetHeaders(db, "metra/stop_times.txt", "stop_times", {"trip_id", "arrival_time", "departure_time", "stop_id", "stop_sequence", "stop_headsign", "pickup_type", "drop_off_type", "shape_dist_traveled", "center_boarding", "south_boarding", "bikes_allowed"});
            importCSVToDbSetHeaders(db, "pace/stop_times.txt", "stop_times", {"trip_id", "arrival_time", "departure_time", "stop_id", "stop_sequence", "stop_headsign", "pickup_type", "drop_off_type", "shape_dist_traveled", "center_boarding", "south_boarding", "bikes_allowed"});
            printf("Importing stops...\n");
            importCSVToDbSetHeaders(db, "cta/stops.txt", "stops", {"stop_id", "stop_name", "stop_desc", "stop_lat", "stop_lon", "zone_id", "stop_url", "location_type", "parent_station", "wheelchair_boarding"});
            importCSVToDbSetHeaders(db, "metra/stops.txt", "stops", {"stop_id", "stop_name", "stop_desc", "stop_lat", "stop_lon", "zone_id", "stop_url", "location_type", "parent_station", "wheelchair_boarding"});
            importCSVToDbSetHeaders(db, "pace/stops.txt", "stops", {"stop_id", "stop_name", "stop_desc", "stop_lat", "stop_lon", "zone_id", "stop_url", "location_type", "parent_station", "wheelchair_boarding"});
            printf("Importing trips...\n");
            importCSVToDbSetHeaders(db, "cta/trips.txt", "trips", {"route_id", "agency_id", "service_id", "trip_id", "direction", "block_id", "shape_id"});
            importCSVToDbSetHeaders(db, "metra/trips.txt", "trips", {"route_id", "agency_id", "service_id", "trip_id", "direction", "block_id", "shape_id"});
            importCSVToDbSetHeaders(db, "pace/trips.txt", "trips", {"route_id", "agency_id", "service_id", "trip_id", "direction", "block_id", "shape_id"});
            printf("Creating indices...\n");
            db.exec("CREATE INDEX IF NOT EXISTS idx_calendar_service_id ON calendar(service_id)");
            db.exec("CREATE INDEX IF NOT EXISTS idx_calendar_dates_service_id ON calendar_dates(service_id)");
            db.exec("CREATE INDEX IF NOT EXISTS idx_routes_route_id ON routes(route_id)");
            db.exec("CREATE INDEX IF NOT EXISTS idx_shapes_shape_id ON shapes(shape_id)");
            db.exec("CREATE INDEX IF NOT EXISTS idx_stop_times_trip_id ON stop_times(trip_id)");
            db.exec("CREATE INDEX IF NOT EXISTS idx_stop_times_stop_id ON stop_times(stop_id)");
            db.exec("CREATE INDEX IF NOT EXISTS idx_stops_stop_id ON stops(stop_id)");
            db.exec("CREATE INDEX IF NOT EXISTS idx_trips_route_id ON trips(route_id)");
            db.exec("CREATE INDEX IF NOT EXISTS idx_transfers_from_stop_id ON transfers(from_stop_id)");
            db.exec("CREATE INDEX IF NOT EXISTS idx_transfers_to_stop_id ON transfers(to_stop_id)");
            printf("Finding transfers...\n");
            db.exec("INSERT INTO stop_spatial (id, min_lat, max_lat, min_lon, max_lon) SELECT _rowid_, stop_lat, stop_lat, stop_lon, stop_lon FROM stops");
            findTransfers(db, 200);
            printf("Importing Metra fare information...\n");
            importCSVToDbSetHeaders(db, "metra/fare_attributes.txt", "metra_fare_attributes", {"fare_id", "price", "currency_type", "payment_method", "transfers", "transfer_duration"});
            importCSVToDbSetHeaders(db, "metra/fare_rules.txt", "metra_fare_rules", {"fare_id", "origin_id", "destination_id"});
            printf("Moving Metra headsigns...\n");
            moveInformationToStopTimes(db, "metra/trips.txt", "stop_headsign", "trip_headsign");
            printf("Moving Pace bike information...\n");
            moveInformationToStopTimes(db, "pace/trips.txt", "bikes_allowed", "bikes_allowed");
            printf("Fixing CTA direction information...\n");
            fixCTADirection(db);
            printf("Fixing Metra wheelchair boarding information...\n");
            fixMetraWheelchairBoarding(db);
            printf("Fixing missing route short names...\n");
            fixMissingRouteShortNames(db);
            printf("Adding CTA stop URLs...\n");
            addCTAStopURLs(db);
            printf("Adding Metra phone number...\n");
            addMetraPhoneNumber(db);
            printf("Updating CTA bike information...\n");
            updateCTABikeInfo(db);
            printf("Done!\n");
        }
        catch(SQLite::Exception& e){
            std::cerr << "SQLite exception: " << e.what() << std::endl;
        }
        catch(std::exception& e){
            std::cerr << "Exception: " << e.what() << std::endl;
        }
        catch(...){
            std::cerr << "Unknown exception" << std::endl;
        }
    }
}

void importCSVToDbSetHeaders(SQLite::Database &db, const std::string &csvFilePath, const std::string &tableName, const std::vector<std::string> &headers){
    csv::CSVReader reader(csvFilePath);
    SQLite::Transaction transaction(db);
    std::string sql = "INSERT INTO " + tableName + " (";
    for(size_t i = 0; i < headers.size(); i++){
        sql += headers[i];
        if(i < headers.size() - 1){
            sql += ", ";
        }
    }
    sql += ") VALUES (";
    for(size_t i = 0; i < headers.size(); i++){
        sql += "?";
        if(i < headers.size() - 1){
            sql += ", ";
        }
    }
    sql += ")";
    SQLite::Statement query(db, sql);

    auto fileHeaders = reader.get_col_names();

    for(auto &row : reader){
        for(size_t i = 0; i < headers.size(); i++){
            if(headers[i] == "location_type"){
                if(csvFilePath.find("metra") != std::string::npos || csvFilePath.find("pace") != std::string::npos){
                    query.bind(i + 1, 0);
                    continue;
                }
            }
            else if(csvFilePath.find("cta") == std::string::npos && headers[i] == "direction"){
                std::string value;
                if(csvFilePath.find("metra") != std::string::npos){
                    value = row["direction_id"].get<std::string>() == "0" ? "Outbound" : "Inbound";
                }
                if(csvFilePath.find("pace") != std::string::npos){
                    value = row["direction_text"].get<std::string>();
                }
                query.bind(i + 1, value);
                continue;
            }
            else if(headers[i] == "agency_id"){
                std::string value;
                if(csvFilePath.find("cta") != std::string::npos){
                    value = "50066";
                }
                else if(csvFilePath.find("metra") != std::string::npos){
                    value = "Metra";
                }
                else if(csvFilePath.find("pace") != std::string::npos){
                    value = "50113";
                }
                query.bind(i + 1, value);
                continue;
            }
            if(std::find(fileHeaders.begin(), fileHeaders.end(), headers[i]) == fileHeaders.end()){
                query.bind(i + 1, defaultValues[headers[i]]);
                continue;
            }
            std::string value = row[headers[i]].get<std::string>();
            query.bind(i + 1, value);
        }
        query.exec();
        query.reset();
    }

    transaction.commit();
}

bool cleanFile(const fs::path& filePath, bool& changed)
{
    std::ifstream input(filePath, std::ios::binary);
    if (!input) {
        std::cerr << "Could not open " << filePath << " for reading.\n";
        return false;
    }

    std::string contents((std::istreambuf_iterator<char>(input)),
                         std::istreambuf_iterator<char>());
    if (input.bad()) {
        std::cerr << "Could not read " << filePath << ".\n";
        return false;
    }

    std::string cleanedContents;
    cleanedContents.reserve(contents.size());

    for (std::size_t i = 0; i < contents.size(); ++i) {
        if (contents[i] == ',') {
            while (!cleanedContents.empty() && cleanedContents.back() == ' ') {
                cleanedContents.pop_back();
                changed = true;
            }
            cleanedContents.push_back(',');
            while (i + 1 < contents.size() && contents[i + 1] == ' ') {
                ++i;
                changed = true;
            }
        } else {
            cleanedContents.push_back(contents[i]);
        }
    }

    if (!changed) {
        return true;
    }

    std::ofstream output(filePath, std::ios::binary | std::ios::trunc);
    if (!output) {
        std::cerr << "Could not open " << filePath << " for writing.\n";
        return false;
    }
    output.write(cleanedContents.data(),
                 static_cast<std::streamsize>(cleanedContents.size()));
    if (!output) {
        std::cerr << "Could not write " << filePath << ".\n";
        return false;
    }

    return true;
}

bool cleanMetraFiles(const fs::path& directoryPath){
    for (const auto& entry : fs::directory_iterator(directoryPath)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {
            bool changed = false;
            if (cleanFile(entry.path(), changed)) {
                if (changed) {
                    std::cout << "Cleaned file: " << entry.path() << std::endl;
                } else {
                    std::cout << "No changes needed for file: " << entry.path() << std::endl;
                }
            } else {
                std::cerr << "Failed to clean file: " << entry.path() << std::endl;
                return false;
            }
        }
    }
    return true;
}

void findTransfers(SQLite::Database &db, double transfer_distance_meters){
    SQLite::Statement query(db, R"(
        SELECT id FROM stop_spatial 
        WHERE min_lat >= ? 
        AND max_lat <= ? 
        AND min_lon >= ? 
        AND max_lon <= ? 
        AND id > ?
    )");

    SQLite::Statement getStops(db, "SELECT rowid, * FROM stops");

    while(getStops.executeStep()){
        std::string stop_id = getStops.getColumn("stop_id").getString();
        double stop_lat = getStops.getColumn("stop_lat").getDouble();
        double stop_lon = getStops.getColumn("stop_lon").getDouble();

        double latDelta = transfer_distance_meters * 9.0033e-6;
        double lonDelta = transfer_distance_meters * 1.2047e-5;

        double lat_min = stop_lat - latDelta;
        double lat_max = stop_lat + latDelta;
        double lon_min = stop_lon - lonDelta;
        double lon_max = stop_lon + lonDelta;

        query.bind(1, lat_min);
        query.bind(2, lat_max);
        query.bind(3, lon_min);
        query.bind(4, lon_max);
        query.bind(5, getStops.getColumn("rowid").getInt());

        while(query.executeStep()){
            int rowid = query.getColumn("id").getInt();
            SQLite::Statement getTransferStop(db, "SELECT * FROM stops WHERE rowid = ?");
            getTransferStop.bind(1, rowid);
            if(getTransferStop.executeStep()){
                std::string transfer_stop_id = getTransferStop.getColumn("stop_id").getString();
                double stop_lat2 = getTransferStop.getColumn("stop_lat").getDouble();
                double stop_lon2 = getTransferStop.getColumn("stop_lon").getDouble();
                double distance = abs(stop_lat - stop_lat2) / 9.0033e-6 + abs(stop_lon - stop_lon2) / 1.2047e-5;
                SQLite::Statement insertTransfer(db, "INSERT INTO transfers (from_stop_id, to_stop_id, transfer_type, crow_fly_distance_meters) VALUES (?, ?, ?, ?)");
                insertTransfer.bind(1, stop_id);
                insertTransfer.bind(2, transfer_stop_id);
                insertTransfer.bind(3, 0); 
                insertTransfer.bind(4, distance); 
                insertTransfer.exec();
            }
        }
        query.reset();
    }
}

void moveInformationToStopTimes(SQLite::Database &db, const std::string &csvFilePath, const std::string columnNameInDatabase, const std::string columnNameInCSV){
    csv::CSVReader reader(csvFilePath);
    SQLite::Transaction transaction(db);
    SQLite::Statement updateQuery(db, "UPDATE stop_times SET " + columnNameInDatabase + " = ? WHERE trip_id = ?");
    for(auto &row : reader){
        std::string trip_id = row["trip_id"].get<std::string>();
        std::string columnValue = row[columnNameInCSV].get<std::string>();
        updateQuery.bind(1, columnValue);
        updateQuery.bind(2, trip_id);
        updateQuery.exec();
        updateQuery.reset();
    }
    transaction.commit();
}

void fixCTADirection(SQLite::Database &db){
    SQLite::Statement tripIdQuery(db, "SELECT trip_id FROM trips WHERE direction = 0");
    SQLite::Statement headsignQuery(db, "SELECT stop_headsign FROM stop_times WHERE trip_id = ? AND stop_sequence = 1 LIMIT 1");
    SQLite::Statement updateDirectionQuery(db, "UPDATE trips SET direction = ? WHERE trip_id = ?");
    SQLite::Transaction transaction(db);
    while(tripIdQuery.executeStep()){
        std::string trip_id = tripIdQuery.getColumn("trip_id").getString();
        headsignQuery.bind(1, trip_id);
        if(headsignQuery.executeStep()){
            std::string stop_headsign = headsignQuery.getColumn("stop_headsign").getString();
            std::string direction;
            if(stop_headsign.find("Skokie") != std::string::npos){
                direction = "North";
            }
            else if(stop_headsign.find("Howard") != std::string::npos){
                direction = "South";
            }
            else{
                direction = "LoopLine";
            }
            updateDirectionQuery.bind(1, direction);
            updateDirectionQuery.bind(2, trip_id);
            updateDirectionQuery.exec();
            updateDirectionQuery.reset();
        }
        headsignQuery.reset();
    }
    transaction.commit();
}

void fixMetraWheelchairBoarding(SQLite::Database &db){
    SQLite::Statement query(db, "UPDATE stops SET wheelchair_boarding = 2 WHERE stop_url LIKE '%metra%' AND wheelchair_boarding = 0");
    query.exec();
}

void fixMissingRouteShortNames(SQLite::Database &db){
    SQLite::Statement query(db, "UPDATE routes SET route_short_name = route_id WHERE route_short_name IS NULL OR route_short_name = ''");
    query.exec();
}

void addCTAStopURLs(SQLite::Database &db){ // TODO this will get broken by location_type being correct
    SQLite::Statement query(db, "UPDATE stops SET stop_url = ? WHERE stop_id = ?");
    SQLite::Transaction transaction(db);
    SQLite::Statement getStops(db, "SELECT * FROM stops WHERE NOT location_type = 0");
    SQLite::Statement getParentStationName(db, "SELECT stop_name FROM stops WHERE stop_id = ?");
    while(getStops.executeStep()){
        std::string stop_id = getStops.getColumn("stop_id").getString();
        std::string parent_station = getStops.getColumn("parent_station").getString();
        if(parent_station.empty()){
            parent_station = stop_id;
        }
        getParentStationName.bind(1, parent_station);
        if(getParentStationName.executeStep()){
            std::string parent_station_name = getParentStationName.getColumn("stop_name").getString();
            if(CTAStopURLs.find(parent_station_name) == CTAStopURLs.end()){
                break; // this works because CTA stops are first in the database
            }
            std::string stop_url = CTAStopURLs.at(parent_station_name);
            query.bind(1, stop_url);
            query.bind(2, stop_id);
            query.exec();
            query.reset();
        }
        getParentStationName.reset();
    }
    transaction.commit();
}

void addMetraPhoneNumber(SQLite::Database &db){
    SQLite::Statement query(db, "UPDATE agency SET agency_phone = ? WHERE agency_id = ?");
    query.bind(1, "312-MY-METRA");
    query.bind(2, "Metra");
    query.exec();
}

void updateCTABikeInfo(SQLite::Database &db){
    SQLite::Statement query(db, "UPDATE stop_times SET bikes_allowed = 2 WHERE trip_id IN (SELECT trip_id FROM trips WHERE service_id IN (SELECT service_id FROM calendar WHERE saturday = 0 AND sunday = 0) AND route_id IN ('Red', 'Org', 'Y', 'G', 'Blue', 'P', 'Pink', 'Brn')) AND (arrival_time BETWEEN '07:00:00' AND '09:00:00' OR arrival_time BETWEEN '16:00:00' AND '18:00:00');");
    query.exec();
}