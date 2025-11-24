// main.cc
#include <drogon/drogon.h>
#include <pqxx/pqxx>

int main() {
    // Test koneksi PostgreSQL saat startup
    try {
        pqxx::connection conn("dbname=mydatabase user=postgres password=postgres host=db port=5432");
        LOG_INFO << "Connected to PostgreSQL successfully!";
    } catch (const std::exception &e) {
        LOG_ERROR << "Database connection failed: " << e.what();
        return 1;
    }

    drogon::app().loadConfigFile("config.json");
    drogon::app().run();
    return 0;
}