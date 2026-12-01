#pragma once

#include "../service/MovieService.h"

class ConsoleUI {
    private:
        MovieService& service;

        void addMovie();
        void showAllMovies();
        void filterByGenre();
        void deleteMovie();

    public:
        ConsoleUI(MovieService& service);

        void run();
};