#pragma once
#include "Service.h"

class UI {
private:
    Service& service;

public:
    UI(Service& s) : service(s) {}
    void run();

private:
    void adminMenu();
    void userMenu();

    // Admin commands
    void addMovieUI();
    void removeMovieUI();
    void updateMovieUI();
    void listMoviesUI();

    // User commands
    void seeMoviesByGenreUI();
    void nextMovieUI();
    void addToWatchListUI(const Movie& current);
    void removeFromWatchListUI();
    void showWatchListUI();
    void openWatchListUI();
};
