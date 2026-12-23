#include "CGTFSCSU.h"

int main(){
    printf("CGTFSCSU starting...\n");
    fs::path ctaGTFSPath = "cta";
    fs::path metraGTFSPath = "metra";
    fs::path paceGTFSPath = "pace";
    if(fs::exists(ctaGTFSPath) && fs::is_directory(ctaGTFSPath) && fs::exists(metraGTFSPath) && fs::is_directory(metraGTFSPath) && fs::exists(paceGTFSPath) && fs::is_directory(paceGTFSPath)){
        printf("All GTFS directories exist.\n");
        try{
            SQLite::Database db("transit.db", SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE);
            printf("Initializing tables...\n");
            db.exec("CREATE TABLE IF NOT EXISTS calendar_dates (service_id TEXT, date TEXT, exception_type INTEGER)");
            db.exec("CREATE TABLE IF NOT EXISTS calendar (service_id TEXT, monday INTEGER, tuesday INTEGER, wednesday INTEGER, thursday INTEGER, friday INTEGER, saturday INTEGER, sunday INTEGER, start_date TEXT, end_date TEXT)");
            db.exec("CREATE TABLE IF NOT EXISTS routes (route_id TEXT, agency_id TEXT, route_short_name TEXT, route_long_name TEXT, route_type INTEGER, route_url TEXT, route_color TEXT, route_text_color TEXT)");
            db.exec("CREATE TABLE IF NOT EXISTS shapes (shape_id TEXT, shape_pt_lat REAL, shape_pt_lon REAL, shape_pt_sequence INTEGER, shape_dist_traveled REAL)");
            db.exec("CREATE TABLE IF NOT EXISTS stop_times (trip_id TEXT, arrival_time TEXT, departure_time TEXT, stop_id TEXT, stop_sequence INTEGER, stop_headsign TEXT, pickup_type INTEGER, drop_off_type INTEGER, shape_dist_traveled REAL, center_boarding INTEGER, south_boarding INTEGER, bikes_allowed INTEGER)");
            db.exec("CREATE TABLE IF NOT EXISTS stops (stop_id TEXT PRIMARY KEY, stop_name TEXT, stop_desc TEXT, stop_lat REAL, stop_lon REAL, zone_id TEXT, stop_url TEXT, location_type INTEGER, parent_station TEXT, wheelchair_boarding INTEGER)");
            db.exec("CREATE TABLE IF NOT EXISTS trips (route_id TEXT, service_id TEXT, trip_id TEXT PRIMARY KEY, direction STRING, block_id TEXT, shape_id TEXT)");
            db.exec("CREATE TABLE IF NOT EXISTS transfers (from_stop_id TEXT, to_stop_id TEXT, transfer_type INTEGER, crow_fly_distance_meters REAL)");
            printf("Tables initialized, creating indices...\n");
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
            db.exec("CREATE VIRTUAL TABLE IF NOT EXISTS stop_spatial USING rtree(id, min_lat, max_lat, min_lon, max_lon)");
            printf("Indices and spatial indexes created, importing GTFS data...\n");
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
                if(csvFilePath.find("metra") != std::string::npos){
                    query.bind(i + 1, 1);
                    continue;
                }
                if(csvFilePath.find("pace") != std::string::npos){
                    query.bind(i + 1, 0);
                    continue;
                }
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