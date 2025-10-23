#include "CSVWatchList.h"
#include <cstdlib>

void CSVWatchList::saveToFile() {
    std::ofstream fout(fileName);
    for (const auto& m : list) {
        fout << m.getTitle() << "," << m.getGenre() << "," << m.getYear() << ","
             << m.getLikes() << "," << m.getTrailer() << "\n";
    }
    fout.close();
}

void CSVWatchList::openFile() const {
    system(("notepad " + fileName).c_str());
}
