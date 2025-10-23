#include "UI.h"
#include <iostream>

void UI::run() {
    while (true) {
        std::cout << "\n1 - Administrator mode\n2 - User mode\n0 - Exit\nChoice: ";
        int choice;
        std::cin >> choice;
        if (!std::cin) { std::cin.clear(); std::cin.ignore(); continue; }

        if (choice == 0) break;
        if (choice == 1) adminMenu();
        if (choice == 2) userMenu();
    }
}

void UI::adminMenu() {
    while (true) {
        std::cout << "\n1 - Add Movie\n2 - Remove Movie\n3 - Update Movie\n4 - List Movies\n0 - Back\nChoice: ";
        int cmd;
        std::cin >> cmd;
        if (!std::cin) { std::cin.clear(); std::cin.ignore(); continue; }

        switch (cmd) {
            case 0: return;
            case 1: addMovieUI(); break;
            case 2: removeMovieUI(); break;
            case 3: updateMovieUI(); break;
            case 4: listMoviesUI(); break;
        }
    }
}

void UI::addMovieUI() {
    std::string title, genre, trailer;
    int year, likes;
    std::cin.ignore();
    std::cout << "Title: "; std::getline(std::cin, title);
    std::cout << "Genre: "; std::getline(std::cin, genre);
    std::cout << "Year: "; std::cin >> year;
    std::cout << "Likes: "; std::cin >> likes;
    std::cin.ignore();
    std::cout << "Trailer: "; std::getline(std::cin, trailer);

    try {
        service.addMovieAdmin(Movie(title, genre, year, likes, trailer));
        std::cout << "Movie added.\n";
    } catch (std::exception& e) {
        std::cout << e.what() << "\n";
    }
}

void UI::removeMovieUI() {
    std::cin.ignore();
    std::string title;
    std::cout << "Title to remove: "; std::getline(std::cin, title);

    try {
        service.removeMovieAdmin(title);
        std::cout << "Movie removed.\n";
    } catch (std::exception& e) {
        std::cout << e.what() << "\n";
    }
}

void UI::updateMovieUI() {
    std::cin.ignore();
    std::string title, newTitle, genre, trailer;
    int year, likes;

    std::cout << "Title to update: "; std::getline(std::cin, title);
    std::cout << "New Title: "; std::getline(std::cin, newTitle);
    std::cout << "Genre: "; std::getline(std::cin, genre);
    std::cout << "Year: "; std::cin >> year;
    std::cout << "Likes: "; std::cin >> likes;
    std::cin.ignore();
    std::cout << "Trailer: "; std::getline(std::cin, trailer);

    try {
        service.updateMovieAdmin(title, Movie(newTitle, genre, year, likes, trailer));
        std::cout << "Movie updated.\n";
    } catch (std::exception& e) {
        std::cout << e.what() << "\n";
    }
}

void UI::listMoviesUI() {
    int i = 1;
    for (const auto& m : service.getAllMovies()) {
        std::cout << i++ << ". " << m.toString() << "\n";
    }
}

void UI::userMenu() {
    while (true) {
        std::cout << "\n1 - See Movies by Genre\n2 - Next Movie\n3 - Remove from Watch List\n4 - Show Watch List\n5 - Open Watch List\n0 - Back\nChoice: ";
        int cmd;
        std::cin >> cmd;
        if (!std::cin) { std::cin.clear(); std::cin.ignore(); continue; }

        switch (cmd) {
            case 0: return;
            case 1: seeMoviesByGenreUI(); break;
            case 2: nextMovieUI(); break;
            case 3: removeFromWatchListUI(); break;
            case 4: showWatchListUI(); break;
            case 5: openWatchListUI(); break;
        }
    }
}

void UI::seeMoviesByGenreUI() {
    std::cin.ignore();
    std::string genre;
    std::cout << "Enter genre (leave empty for all): ";
    std::getline(std::cin, genre);

    service.filterMoviesByGenre(genre);
    Movie m = service.getCurrentMovie();
    if (m.getTitle().empty()) {
        std::cout << "No movies found.\n";
        return;
    }

    std::cout << m.toString() << "\n";
    std::cout << "Add to watch list? (y/n): ";
    char c;
    std::cin >> c;
    if (c == 'y' || c == 'Y') service.addToWatchList(m);
}

void UI::nextMovieUI() {
    service.nextMovie();
    Movie m = service.getCurrentMovie();
    if (!m.getTitle().empty()) {
        std::cout << m.toString() << "\n";
        std::cout << "Add to watch list? (y/n): ";
        char c;
        std::cin >> c;
        if (c == 'y' || c == 'Y') {
            service.addToWatchList(m);
            std::cout << "Movie added to watch list.\n";
        }
    }
}


void UI::addToWatchListUI(const Movie& current) {
    service.addToWatchList(current);
}

void UI::removeFromWatchListUI() {
    std::cin.ignore();
    std::string title;
    std::cout << "Title to remove from Watch List: ";
    std::getline(std::cin, title);
    std::cout << "Did you like the movie? (y/n): ";
    char c;
    std::cin >> c;
    bool like = (c == 'y' || c == 'Y');

    bool res = service.removeFromWatchList(title, like);
    std::cout << (res ? "Removed.\n" : "Not found.\n");
}

void UI::showWatchListUI() {
    int i = 1;
    for (const auto& m : service.getWatchList())
        std::cout << i++ << ". " << m.toString() << "\n";
}

void UI::openWatchListUI() {
    service.saveWatchList();
    service.openWatchList();
}
