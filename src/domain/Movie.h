#pragma once

#include <string>

using namespace std;

class Movie {
    private:
        int id;
        string title;
        string genre;
        int year;

    public:
        int getId() const;
        string getTitle() const;
        string getGenre() const;
        int getYear() const;
};