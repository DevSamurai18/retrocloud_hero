#pragma once

#include <Arduino.h>

class Song{
    public:
        Song(String mainPath, String mainName, String backingPath);
        String getMainPath() const;
        String getMainName() const;
        String getBackingPath() const;

    private:
        String _mainPath;
        String _mainName;
        String _backingPath;
};