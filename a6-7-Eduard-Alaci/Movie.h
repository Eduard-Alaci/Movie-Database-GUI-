#pragma once
#include <string>
#include <iostream>

class Movie {
private:
    std::string title;
    std::string genre;
    int year;
    int likes;
    std::string trailer;
public:
    Movie(const std::string& title = "", const std::string& genre = "", int year = 0, int likes = 0, const std::string& trailer = "");

    std::string getTitle() const;
    std::string getGenre() const;
    int getYear() const;
    int getLikes() const;
    std::string getTrailer() const;

    void setTitle(const std::string& newTitle);
    void setGenre(const std::string& newGenre);
    void setYear(int newYear);
    void setLikes(int newLikes);
    void setTrailer(const std::string& newTrailer);

    std::string toString() const;

    friend std::istream& operator>>(std::istream& is, Movie& m);
    friend std::ostream& operator<<(std::ostream& os, const Movie& m);

    bool operator==(const Movie& other) const;
};
