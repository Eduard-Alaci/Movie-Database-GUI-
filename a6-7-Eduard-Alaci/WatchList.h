#pragma once
#include "Movie.h"
#include <vector>

class WatchList {
protected:
    std::vector<Movie> list;
    std::string fileName;

public:
    WatchList(const std::string& fileName) : fileName(fileName) {}
    virtual void add(const Movie& m);
    virtual void remove(const std::string& title);
    virtual void saveToFile() = 0;
    virtual void openFile() const = 0;

    const std::vector<Movie>& getList() const;
    int getSize() const;
    virtual ~WatchList() = default;
};
