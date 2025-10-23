#pragma once
#include "WatchList.h"
#include <fstream>

class CSVWatchList : public WatchList {
public:
    CSVWatchList(const std::string& fileName) : WatchList(fileName) {}
    void saveToFile() override;
    void openFile() const override;
};
