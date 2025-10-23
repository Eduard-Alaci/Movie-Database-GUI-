#pragma once
#include <vector>
#include "Movie.h"
#include "RepositoryException.h"
#include <fstream>

class Repository {
private:
    std::vector<Movie> movies;
    std::string fileName;

    void loadFromFile();
    void writeToFile();

public:
    Repository(const std::string& fileName);

    bool addMovie(const Movie& m);
    bool removeMovie(const std::string& title);
    bool updateMovie(const std::string& title, const Movie& newData);

    int findMovieByTitle(const std::string& title) const;

    const std::vector<Movie>& getAll() const;
    int getSize() const;
};
