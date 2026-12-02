#pragma once

#include "../repository/IMovieRepository.h"

class MovieService
{
private:
    IMovieRepository& repository_;
public:
    MovieService(IMovieRepository& repository);
    void addMovie(std::string title, std::string genre, int year);
    std::vector<Movie> getAllMovies();
    std::vector<Movie> getMoviesByGenre(std::string genre);
    void deleteMovie(int id);
};
