#include <iostream>

#include "ConsoleUI.h"

using namespace std;

ConsoleUI::ConsoleUI(MovieService& service) : service(service) {}

void ConsoleUI::run(){
    int ch = 0;
    
    while(true){
        cout<<"Кинотека "<< endl;
        cout<<"1.Добавить фильм " << endl;
        cout<<"2.Показать все фильмы " << endl;
        cout<<"3.Найти фильмы по жанру " << endl;
        cout<<"4.Удалить фильм "<< endl;
        cout<<"0.Выход" << endl;
        cout<<"Выберите действие: ";

        cin >> ch;

        switch (ch)
        {
        case 1:
            addMovie();
            break;
        case 2:
            showAllMovies();
            break;
        case 3:
            filterByGenre();
            break;
        case 4:
            deleteMovie();
            break;
        default:
            break;
        }
    }
}

void ConsoleUI::addMovie() {
    string title, genre;
    int year;

    cout << "Название фильма:";
    getline(cin, title);

    cout << "Жанр:";
    getline(cin, genre);

    cout << "Год выпуска:";
    cin >> year;

    if(year < 1900 || year > 2026){
        cout<<"Некорректный год" << endl;
        return;
    }

    try{
        service.addMovie(title, genre, year);
        cout<<"Фильм успешно добавлен";
    } catch (const exception& e){
        cout<<"Ошибка: " << e.what() << endl;
    }
}

void ConsoleUI::showAllMovies(){
    vector<Movie> movies = service.getAllMovies();

    if(movies.empty()){
        cout<<"Список фильмов пуст\n";
        return;
    }

    for(Movie& movie: movies){
        cout<<"ID: " << movie.getId() << endl;
        cout<<"Название: " << movie.getTitle() << endl;
        cout<<"Жанр: " << movie.getGenre() << endl;
        cout<<"Год: " << movie.getYear() << endl;
    }
}

void ConsoleUI::filterByGenre(){
    string genre;

    cout<<"Введите жанр: ";
    getline(cin, genre);

    vector<Movie> movies = service.getMoviesByGenre(genre);

    if(movies.empty()){
        cout<<"Фильмов данного жанра не найдены"<< endl;
        return;
    }

    for(Movie& movie: movies){
        cout<<"ID: " << movie.getId() << endl;
        cout<<"Название: " << movie.getTitle() << endl;
        cout<<"Жанр: " << movie.getGenre() << endl;
        cout<<"Год: " << movie.getYear() << endl;
    }
}

void ConsoleUI::deleteMovie(){
    int id;

    cout<<"Введите ID для удаления: ";
    cin>>id;

    try{
        service.deleteMovie(id);
        cout<<"Фильм удален" << endl;
    } catch (const exception& e){
        cout<<"Ошибка: " << e.what() << endl;
    }
}
