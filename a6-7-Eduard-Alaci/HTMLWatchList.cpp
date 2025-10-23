#include "HTMLWatchList.h"
#include <cstdlib>

void HTMLWatchList::saveToFile() {
    std::ofstream fout(fileName);
    fout << "<!DOCTYPE html><html><head><title>Watch List</title></head><body>\n";
    fout << "<table border=\"1\">\n<tr><th>Title</th><th>Genre</th><th>Year</th><th>Likes</th><th>Trailer</th></tr>\n";
    for (const auto& m : list) {
        fout << "<tr><td>" << m.getTitle() << "</td><td>" << m.getGenre() << "</td><td>"
             << m.getYear() << "</td><td>" << m.getLikes() << "</td><td>"
             << "<a href=\"" << m.getTrailer() << "\">Link</a></td></tr>\n";
    }
    fout << "</table>\n</body></html>";
    fout.close();
}

void HTMLWatchList::openFile() const {
    system(("start " + fileName).c_str());
}
