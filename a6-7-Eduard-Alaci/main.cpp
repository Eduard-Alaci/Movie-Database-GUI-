#include "Repository.h"
#include "CSVWatchList.h"
#include "HTMLWatchList.h"
#include "Service.h"
#include "UI.h"
#include <memory>
#include <iostream>

int main() {
    Repository repo("movies.txt");


    try {
        repo.addMovie(Movie("Inception", "Sci-Fi", 2010, 1500, "https://youtu.be/YoHD9XEInc0"));
        repo.addMovie(Movie("The Matrix", "Sci-Fi", 1999, 2000, "https://youtu.be/vKQi3bBA1y8"));
        repo.addMovie(Movie("Interstellar", "Sci-Fi", 2014, 1800, "https://youtu.be/zSWdZVtXT7E"));
        repo.addMovie(Movie("The Godfather", "Crime", 1972, 2500, "https://youtu.be/sY1S34973zA"));
        repo.addMovie(Movie("The Dark Knight", "Action", 2008, 2300, "https://youtu.be/EXeTwQWrcwY"));
    } catch (std::exception&) {

    }

    std::cout << "Choose Watch List format: 1 - CSV, 2 - HTML: ";
    int option;
    std::cin >> option;

    std::unique_ptr<WatchList> watchList;
    if (option == 1)
        watchList = std::make_unique<CSVWatchList>("watchlist.csv");
    else
        watchList = std::make_unique<HTMLWatchList>("watchlist.html");

    Service service(repo, std::move(watchList));
    UI ui(service);
    ui.run();

    return 0;
}
