#include "MovieRepository.h"
#include <pqxx/pqxx>
#include <stdexcept>

std::vector<Movie> toMovies(const pqxx::result& rows) {
    std::vector<Movie> result;
    for (const auto& r : rows) {
        result.emplace_back(r["id"].as<int>(),
                            r["title"].as<std::string>(),
                            r["genre"].as<std::string>(),
                            r["movie_year"].as<int>());
    }
    return result;
}

MovieRepository::MovieRepository(const std::string& cs) : conn_(cs) {}

void MovieRepository::add(const Movie& m) {
    try {
        pqxx::work tx(conn_);
        tx.exec("INSERT INTO movie (title, genre, movie_year) VALUES ($1, $2, $3)",
                pqxx::params{m.getTitle(), m.getGenre(), m.getYear()});
        tx.commit();
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("Ошибка сохранения: ") + e.what());
    }
}

std::vector<Movie> MovieRepository::getAll() {
    try {
        pqxx::work tx(conn_);
        auto rows = tx.exec("SELECT id, title, genre, movie_year FROM movie ORDER BY id");
        return toMovies(rows);
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("Ошибка чтения: ") + e.what());
    }
}

std::vector<Movie> MovieRepository::getByGenre(const std::string& genre) {
    try {
        pqxx::work tx(conn_);
        auto rows = tx.exec(
            "SELECT id, title, genre, movie_year FROM movie "
            "WHERE LOWER(genre) = LOWER($1) ORDER BY id",
            pqxx::params{genre});
        return toMovies(rows);
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("Ошибка чтения: ") + e.what());
    }
}

bool MovieRepository::update(const Movie& m) {
    try {
        pqxx::work tx(conn_);
        auto res = tx.exec(
            "UPDATE movie SET title = $1, genre = $2, movie_year = $3 WHERE id = $4",
            pqxx::params{m.getTitle(), m.getGenre(), m.getYear(), m.getId()});
        tx.commit();
        return res.affected_rows() > 0;
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("Ошибка обновления: ") + e.what());
    }
}

bool MovieRepository::remove(int id) {
    try {
        pqxx::work tx(conn_);
        auto res = tx.exec("DELETE FROM movie WHERE id = $1", pqxx::params{id});
        tx.commit();
        return res.affected_rows() > 0;
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("Ошибка удаления: ") + e.what());
    }
}