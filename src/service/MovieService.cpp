#include <stdexcept>
#include <string>
#include <vector>

#include "MovieService.h"

std::string trim(std::string s) {
    s.erase(0, s.find_first_not_of(" \t\r\n"));
    s.erase(s.find_last_not_of(" \t\r\n") + 1);
    return s;
}

MovieService::MovieService(IMovieRepository& repository) : repository_(repository) {}

void MovieService::addMovie(std::string title, std::string genre, int year) {
    std::string t = trim(title);
    std::string g = trim(genre);

    if (t.empty()) throw std::invalid_argument("Название не может быть пустым");
    if (g.empty()) throw std::invalid_argument("Жанр не может быть пустым");
    if (g.find_first_of("0123456789") != std::string::npos)
        throw std::invalid_argument("Жанр не может содержать цифры");
    if (year < 1900 || year > 2026)
        throw std::invalid_argument("Некорректный год");

    repository_.add(Movie(0, t, g, year));
}

std::vector<Movie> MovieService::getAllMovies() {
    return repository_.getAll();
}

std::vector<Movie> MovieService::getMoviesByGenre(std::string genre) {
    std::string g = trim(genre);

    if (g.empty()) throw std::invalid_argument("Жанр не может быть пустым");
    return repository_.getByGenre(g);
}

void MovieService::deleteMovie(int id) {
    if (!repository_.remove(id))
        throw std::runtime_error("Фильм с таким ID не найден");
}