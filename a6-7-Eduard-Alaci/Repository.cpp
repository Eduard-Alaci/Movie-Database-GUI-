#include "Repository.h"

Repository::Repository(const std::string& fileName) : fileName(fileName) {
    loadFromFile();
}

void Repository::loadFromFile() {
    std::ifstream fin(fileName);
    if (!fin.is_open()) return;
    Movie m;
    while (fin >> m) {
        movies.push_back(m);
    }
    fin.close();
}

void Repository::writeToFile() {
    std::ofstream fout(fileName);
    for (const auto& m : movies) {
        fout << m;
    }
    fout.close();
}

bool Repository::addMovie(const Movie& m) {
    if (findMovieByTitle(m.getTitle()) != -1)
        throw RepositoryException("Movie already exists.");
    movies.push_back(m);
    writeToFile();
    return true;
}

bool Repository::removeMovie(const std::string& title) {
    int pos = findMovieByTitle(title);
    if (pos == -1)
        throw RepositoryException("Movie not found.");
    movies.erase(movies.begin() + pos);
    writeToFile();
    return true;
}

bool Repository::updateMovie(const std::string& title, const Movie& newData) {
    int pos = findMovieByTitle(title);
    if (pos == -1)
        throw RepositoryException("Movie not found.");
    movies[pos] = newData;
    writeToFile();
    return true;
}

int Repository::findMovieByTitle(const std::string& title) const {
    for (int i = 0; i < movies.size(); ++i) {
        if (movies[i].getTitle() == title) return i;
    }
    return -1;
}

const std::vector<Movie>& Repository::getAll() const { return movies; }
int Repository::getSize() const { return movies.size(); }
