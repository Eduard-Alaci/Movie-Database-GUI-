#pragma once
#include "WatchList.h"
#include <fstream>

class HTMLWatchList : public WatchList {
public:
    HTMLWatchList(const std::string& fileName) : WatchList(fileName) {}
    void saveToFile() override;
    void openFile() const override;
};
