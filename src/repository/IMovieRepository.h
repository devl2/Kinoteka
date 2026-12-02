#pragma once

#include "../domain/Movie.h"
#include <vector>
#include <string>

class IMovieRepository{
    public:
        void add(const Movie& movie);
        std::vector<Movie> getAll();
        std::vector<Movie> getByGenre(const std::string& genre);
        bool remove(int id);
};