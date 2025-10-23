#include "WatchList.h"
#include <algorithm>


void WatchList::add(const Movie& m) {
    list.push_back(m);
}

void WatchList::remove(const std::string& title) {
    list.erase(
        std::remove_if(list.begin(), list.end(),
                       [&](const Movie& m) { return m.getTitle() == title; }),
        list.end());
}

const std::vector<Movie>& WatchList::getList() const { return list; }
int WatchList::getSize() const { return list.size(); }
