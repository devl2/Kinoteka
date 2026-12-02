#pragma once

#include <string>

class Movie {
    private:
        int id_;
        std::string title_;
        std::string genre_;
        int year_;

    public:
        Movie(int id, std::string title, std::string genre, int year): id_(id), title_(std::move(title)), genre_(std::move(genre)), year_(year) {}
        int getId() const {return id_;};
        std::string getTitle() const {return title_;};
        std::string getGenre() const {return genre_;};
        int getYear() const {return year_;};
};