#include "Movie.h"

Movie::Movie(const std::string& title, const std::string& genre, int year, int likes, const std::string& trailer)
    : title(title), genre(genre), year(year), likes(likes), trailer(trailer) {}

std::string Movie::getTitle() const { return title; }
std::string Movie::getGenre() const { return genre; }
int Movie::getYear() const { return year; }
int Movie::getLikes() const { return likes; }
std::string Movie::getTrailer() const { return trailer; }

void Movie::setTitle(const std::string& newTitle) { title = newTitle; }
void Movie::setGenre(const std::string& newGenre) { genre = newGenre; }
void Movie::setYear(int newYear) { year = newYear; }
void Movie::setLikes(int newLikes) { likes = newLikes; }
void Movie::setTrailer(const std::string& newTrailer) { trailer = newTrailer; }

std::string Movie::toString() const {
    return "Title: " + title + " | Genre: " + genre + " | Year: " + std::to_string(year) +
           " | Likes: " + std::to_string(likes) + " | Trailer: " + trailer;
}

std::istream& operator>>(std::istream& is, Movie& m) {
    std::getline(is, m.title);
    std::getline(is, m.genre);
    is >> m.year;
    is >> m.likes;
    is.ignore();
    std::getline(is, m.trailer);
    return is;
}

std::ostream& operator<<(std::ostream& os, const Movie& m) {
    os << m.title << "\n" << m.genre << "\n" << m.year << "\n" << m.likes << "\n" << m.trailer << "\n";
    return os;
}

bool Movie::operator==(const Movie& other) const {
    return title == other.title;
}
