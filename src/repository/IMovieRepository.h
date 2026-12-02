#pragma once

#include "../domain/Movie.h"
#include <vector>
#include <string>
#include <memory>

class IMovieRepository{
    public:
        virtual void add(const Movie& movie) = 0;
        virtual bool update(const Movie& movie) = 0;
        virtual std::vector<Movie> getAll() = 0;
        virtual std::vector<Movie> getByGenre(const std::string& genre) = 0;
        virtual bool remove(int id) = 0;
};