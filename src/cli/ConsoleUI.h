#pragma once

#include "../service/MovieService.h"

class ConsoleUI {
    private:
        MovieService& service;

    public:
        ConsoleUI(MovieService& service);

        void run();
}