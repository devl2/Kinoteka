#pragma once

#include <string>
#include <vector>
#include <pqxx/pqxx>

#include "IMovieRepository.h"

class MovieRepository : public IMovieRepository {
public:
    explicit MovieRepository(const std::string& connectionString);

    void add(const Movie& movie) override;
    std::vector<Movie> getAll() override;
    std::vector<Movie> getByGenre(const std::string& genre) override;
    bool remove(int id) override;
    bool update(const Movie& movie) override;

private:
    pqxx::connection conn_;
};