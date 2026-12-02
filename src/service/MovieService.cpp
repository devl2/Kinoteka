#include <iostream>
#include <stdexcept>

#include "MovieService.h"

MovieService::MovieService(IMovieRepository& repository) : repository_(repository) {}

void MovieService::addMovie(std::string title, std::string genre, int year){
    std::string t = title;
    std::string g = genre;

    if(t.empty()) throw std::invalid_argument("Название не может быть пустым");
    if(g.empty()) throw std::invalid_argument("Жанр не может быть пустым");
    if(year < 1900 || year > 2026) throw std::invalid_argument("Некорректный год");

    repository_.add(Movie(0, t, g, year));
}

std::vector<Movie> MovieService::getAllMovies(){
    return repository_.getAll();
}

std::vector<Movie> MovieService::getMoviesByGenre(std::string genre){
    std::string g = genre;

    if(g.empty()) throw std::invalid_argument("Жанр не может быть пустым");
    return repository_.getByGenre(g);
}

void MovieService::deleteMovie(int id){
    if(!repository_.remove(id)) 
        throw std::runtime_error("Фильм с таким ID не найден");
}