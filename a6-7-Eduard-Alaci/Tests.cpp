#include "Movie.h"
#include "Repository.h"
#include "Validator.h"
#include <cassert>
#include <iostream>

void testMovie() {
    Movie m("Test", "Genre", 2000, 100, "link");
    assert(m.getTitle() == "Test");
}

void testValidator() {
    try {
        Movie m("", "", 1500, -5, "");
        MovieValidator::validate(m);
        assert(false);
    } catch (ValidatorException&) {}
}

void testRepository() {
    Repository repo("test.txt");
    repo.addMovie(Movie("A", "G", 2000, 5, "link"));
    assert(repo.getSize() >= 1);
    repo.removeMovie("A");
    assert(repo.findMovieByTitle("A") == -1);
}

int main() {
    testMovie();
    testValidator();
    testRepository();
    std::cout << "All tests passed!\n";
    return 0;
}
