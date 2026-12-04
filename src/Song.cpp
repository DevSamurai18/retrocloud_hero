#include "Entities/Song.h"

Song::Song(String mainPath, String mainName, String backingPath) :
    _mainPath(mainPath),
    _mainName(mainName),
    _backingPath(backingPath){
}

String Song::getMainPath() const {
    return _mainPath;
}

String Song::getMainName() const {
    return _mainName;
}

String Song::getBackingPath() const {
    return _backingPath;
}

