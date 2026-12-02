#include <iostream>
#include <string>
#include <vector>

#include "ConsoleUI.h"

bool readInt(const std::string& prompt, int& value) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    try {
        size_t pos = 0;
        value = std::stoi(line, &pos);
        return pos == line.size();
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
        return false;
    }
}

void printMovies(const std::vector<Movie>& movies) {
    for (const Movie& m : movies) {
        std::cout << "ID: " << m.getId() << "\n"
                  << "Название: " << m.getTitle() << "\n"
                  << "Жанр: " << m.getGenre() << "\n"
                  << "Год: " << m.getYear() << "\n\n";
    }
}

ConsoleUI::ConsoleUI(MovieService& service) : service(service) {}

void ConsoleUI::run() {
    while (true) {
        std::cout << "\nКинотека\n"
                  << "1. Добавить фильм\n"
                  << "2. Показать все фильмы\n"
                  << "3. Найти фильмы по жанру\n"
                  << "4. Удалить фильм\n"
                  << "0. Выход\n";

        int v;
        if (!std::cin.good()) return;
        if (!readInt("Выберите действие: ", v)) {
            if (std::cin.eof()) return;
            std::cout << "Ошибка: введите число от 0 до 4\n";
            continue;
        }

        switch (v) {
        case 1: addMovie(); break;
        case 2: showAllMovies(); break;
        case 3: filterByGenre(); break;
        case 4: deleteMovie(); break;
        case 0: return;
        default:
            std::cout << "Ошибка: нет такого пункта меню\n";
        }
    }
}

void ConsoleUI::addMovie() {
    std::string title, genre;
    int year;

    std::cout << "Название фильма: ";
    std::getline(std::cin, title);

    std::cout << "Жанр: ";
    std::getline(std::cin, genre);

    if (!readInt("Год выпуска: ", year)) {
        std::cout << "Ошибка: год должен быть числом\n";
        return;
    }

    try {
        service.addMovie(title, genre, year);
        std::cout << "Фильм успешно добавлен\n";
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}

void ConsoleUI::showAllMovies() {
    try {
        std::vector<Movie> movies = service.getAllMovies();
        if (movies.empty()) {
            std::cout << "Список фильмов пуст\n";
            return;
        }
        printMovies(movies);
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}

void ConsoleUI::filterByGenre() {
    std::string genre;

    std::cout << "Введите жанр: ";
    std::getline(std::cin, genre);

    try {
        std::vector<Movie> movies = service.getMoviesByGenre(genre);
        if (movies.empty()) {
            std::cout << "Фильмов данного жанра не найдено\n";
            return;
        }
        printMovies(movies);
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}

void ConsoleUI::deleteMovie() {
    int id;

    if (!readInt("Введите ID для удаления: ", id)) {
        std::cout << "Ошибка: ID должен быть числом\n";
        return;
    }

    try {
        service.deleteMovie(id);
        std::cout << "Фильм удалён\n";
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}