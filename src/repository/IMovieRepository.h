#pragma once

#include "../domain/Movie.h"
#include <vector>
#include <string>

using namespace std;

class IMovieRepository{
    public:
        void add(const Movie& movie);
        vector<Movie> getAll();
        vector<Movie> getByGenre(const string& genre);
        void remove(int id);
};