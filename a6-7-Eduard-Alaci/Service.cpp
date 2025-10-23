#include "Service.h"
#include <algorithm>


Service::Service(Repository& r, std::unique_ptr<WatchList> wl)
    : repo(r), watchList(std::move(wl)) {}

void Service::addMovieAdmin(const Movie& m) {
    MovieValidator::validate(m);
    repo.addMovie(m);
}

void Service::removeMovieAdmin(const std::string& title) {
    repo.removeMovie(title);
}

void Service::updateMovieAdmin(const std::string& title, const Movie& newData) {
    MovieValidator::validate(newData);
    repo.updateMovie(title, newData);
}

void Service::filterMoviesByGenre(const std::string& genre) {
    filteredMovies.clear();
    for (const auto& m : repo.getAll()) {
        if (genre.empty() || m.getGenre() == genre)
            filteredMovies.push_back(m);
    }
    currentIndex = filteredMovies.size() - 1;
}

Movie Service::getCurrentMovie() {
    if (filteredMovies.empty()) return Movie();
    return filteredMovies[currentIndex];
}

void Service::nextMovie() {
    if (filteredMovies.empty()) return;
    if (currentIndex == 0)
        currentIndex = filteredMovies.size() - 1;
    else
        currentIndex--;
}

void Service::addToWatchList(const Movie& movie) {
    watchList->add(movie);
}

bool Service::removeFromWatchList(const std::string& title, bool like) {
    auto& list = watchList->getList();
    auto it = std::find_if(list.begin(), list.end(),
        [&](const Movie& m) { return m.getTitle() == title; });

    if (it == list.end())
        return false;

    watchList->remove(title);

    if (like) {
        int idx = repo.findMovieByTitle(title);
        if (idx != -1) {
            auto movies = repo.getAll();
            Movie m = movies[idx];
            m.setLikes(m.getLikes() + 1);
            repo.updateMovie(title, m);
        }
    }
    return true;
}

void Service::saveWatchList() {
    watchList->saveToFile();
}

void Service::openWatchList() {
    watchList->openFile();
}

const std::vector<Movie>& Service::getAllMovies() const { return repo.getAll(); }
const std::vector<Movie>& Service::getWatchList() const { return watchList->getList(); }
int Service::getRepoSize() const { return repo.getSize(); }
