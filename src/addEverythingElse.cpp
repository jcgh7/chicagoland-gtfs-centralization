#include "addEverythingElse.h"
#include <vector>

std::vector<std::string> importList = {
    "cta/routes.txt",
    "cta/stop_times.txt",
    "cta/trips.txt",
    "cta/calendar.txt",
    "cta/calendar_dates.txt",
    "metra/routes.txt",
    "metra/stop_times.txt",
    "metra/trips.txt",
    "metra/calendar.txt",
    "metra/calendar_dates.txt",
    "pace/routes.txt",
    "pace/stop_times.txt",
    "pace/trips.txt"
    "pace/calendar.txt",
    "pace/calendar_dates.txt"
};

int main(){
    try{
        SQLite::Database db("transit.db", SQLite::OPEN_READWRITE|SQLite::OPEN_CREATE);
        for(const auto& filePath : importList){
            std::cout << "Importing " << filePath << std::endl;
            csv::CSVReader reader(filePath);
            std::string tableName = filePath.substr(filePath.find('/') + 1);
            tableName = tableName.substr(0, tableName.find('.'));
            loadTableFromCsv(db, tableName, reader);
        }
        db.exec("CREATE INDEX IF NOT EXISTS idx_stop_id ON stop_times(stop_id)");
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

void loadTableFromCsv(SQLite::Database &db, const std::string &tableName, csv::CSVReader &reader){
    std::cout << "Creating table " << tableName << std::endl;
    db.exec("CREATE TABLE IF NOT EXISTS " + tableName + " (" + [&]{
        std::string columns;
        for(const auto& colName : reader.get_col_names()){
            columns += colName + " TEXT, ";
        }
        columns.pop_back(); // remove last space
        columns.pop_back(); // remove last comma
        return columns;
    }() + ")");
    SQLite::Transaction transaction(db);
    std::string sql = "INSERT INTO " + tableName + " VALUES (";
    for(size_t i = 0; i < reader.get_col_names().size(); ++i){
        sql += "?";
        if(i < reader.get_col_names().size() - 1){
            sql += ", ";
        }
    }
    sql += ")";
    
    SQLite::Statement query(db, sql);
    
    for(auto& row : reader){
        for(size_t i = 0; i < reader.get_col_names().size(); ++i){
            query.bind(i + 1, row[i].get<std::string>());
        }
        query.exec();
        query.reset();
    }
    transaction.commit();
}