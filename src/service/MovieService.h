#pragma once

#include "../repository/IMovieRepository.h"

using namespace std;

class MovieService
{
private:
    IMovieRepository& repository;
public:
    MovieService(IMovieRepository& repository);
    void addMovie(string title, string genre, int year);
    vector<Movie> getAllMovies();
    vector<Movie> getMoviesByGenre(string genre);
    void deleteMovie(int id);
};
