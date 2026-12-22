#include "loadStopsAndTransfers.h"

int stopCount = 0;

int main(int argc, char* argv[]){
    if(argc != 2){
        std::cerr << "Usage: " << argv[0] << " <transfer_distance_meters>" << std::endl;
        return 1;
    }
    
    csv::CSVReader ctaReader("cta/stops.txt");
    csv::CSVReader metraReader("metra/stops.txt");
    csv::CSVReader paceReader("pace/stops.txt");
    try{
        SQLite::Database db("transit.db", SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE);
        db.exec("CREATE TABLE IF NOT EXISTS stops (stop_id TEXT PRIMARY KEY, stop_name TEXT, stop_lat REAL, stop_lon REAL)");
        db.exec("CREATE TABLE IF NOT EXISTS transfers (from_stop_id TEXT, to_stop_id TEXT)");
        db.exec("CREATE INDEX IF NOT EXISTS idx_stop_id ON stops(stop_id)");
        db.exec("CREATE INDEX IF NOT EXISTS idx_from_stop_id ON transfers(from_stop_id)");
        db.exec("CREATE INDEX IF NOT EXISTS idx_to_stop_id ON transfers(to_stop_id)");
        db.exec("CREATE VIRTUAL TABLE stop_spatial USING rtree(id, min_lat, max_lat, min_lon, max_lon)");
        loadStopsIntoDb(db, ctaReader);
        loadStopsIntoDb(db, metraReader);
        loadStopsIntoDb(db, paceReader);
        db.exec("INSERT INTO stop_spatial (id, min_lat, max_lat, min_lon, max_lon) SELECT _rowid_, stop_lat, stop_lat, stop_lon, stop_lon FROM stops");
        findTransfers(db, std::stod(argv[1]));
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
    return 0;
}

void loadStopsIntoDb(SQLite::Database &db, csv::CSVReader &reader){
    SQLite::Transaction transaction(db);
    std::string sql = "INSERT INTO stops (stop_id, stop_name, stop_lat, stop_lon) VALUES (?, ?, ?, ?)";
    SQLite::Statement query(db, sql);
    for(auto& row : reader){
        query.bind(1, row["stop_id"].get<std::string>());
        query.bind(2, row["stop_name"].get<std::string>());
        query.bind(3, row["stop_lat"].get<double>());
        query.bind(4, row["stop_lon"].get<double>());
        query.exec();
        query.reset();
        stopCount++;
    }
    transaction.commit();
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

    int i = 0;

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
            SQLite::Statement getTransferStop(db, "SELECT stop_id FROM stops WHERE rowid = ?");
            getTransferStop.bind(1, rowid);
            if(getTransferStop.executeStep()){
                std::string transfer_stop_id = getTransferStop.getColumn("stop_id").getString();
                SQLite::Statement insertTransfer(db, "INSERT INTO transfers (from_stop_id, to_stop_id) VALUES (?, ?)");
                insertTransfer.bind(1, stop_id);
                insertTransfer.bind(2, transfer_stop_id);
                insertTransfer.exec();
            }
        }
        query.reset();
        i++;
        if(i % 100 == 0){
            std::cout << "Processed " << i << " stops out of " << stopCount << std::endl;
        }
    }
}

