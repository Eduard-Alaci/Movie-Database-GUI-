#pragma once
#include "Repository.h"
#include "WatchList.h"
#include "Validator.h"
#include <memory>

class Service {
private:
    Repository& repo;
    std::unique_ptr<WatchList> watchList;
    std::vector<Movie> filteredMovies;
    int currentIndex = 0;

public:
    Service(Repository& r, std::unique_ptr<WatchList> wl);

    // Admin functions
    void addMovieAdmin(const Movie& m);
    void removeMovieAdmin(const std::string& title);
    void updateMovieAdmin(const std::string& title, const Movie& newData);

    // User functions
    void filterMoviesByGenre(const std::string& genre);
    Movie getCurrentMovie();
    void nextMovie();
    void addToWatchList(const Movie& movie);
    bool removeFromWatchList(const std::string& title, bool like);
    void saveWatchList();
    void openWatchList();

    const std::vector<Movie>& getAllMovies() const;
    const std::vector<Movie>& getWatchList() const;
    int getRepoSize() const;
};
