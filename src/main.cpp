#include <cstdlib>
#include <iostream>
#include <string>

#include "repository/MovieRepository.h"
#include "service/MovieService.h"
#include "cli/ConsoleUI.h"

std::string getConnectionString() {
    const char* pass = std::getenv("KINOTEKA_DB_PASSWORD");
    return std::string("host=localhost port=5432 dbname=kinoteka user=postgres password=123");
}

int main() {
    try {
        MovieRepository repository(getConnectionString());
        MovieService service(repository);
        ConsoleUI ui(service);
        ui.run();
    } catch (const std::exception& e) {
        std::cerr << "Критическая ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}