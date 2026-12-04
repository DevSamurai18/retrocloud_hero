#include "Managers/GameManager.h"
#include "Entities/NoteInfo.h"
#include "Enums/ButtonAction.h"

GameManager::GameManager(
    ISongParser* songParser, 
    SongClock* clock, 
    SongPlayer* player) :
    _songParser(songParser),
    _songClock(clock),
    _mainTrack(new std::queue<NoteInfo>()),
    _backingTrack(new std::queue<NoteInfo>()),
    _songPlayer(player),
    _isSongPlaying(false){
    //
}

bool GameManager::loadSong(
    const String& mainPath, 
    const String& backingPath){
    if (_songParser->toNotes(mainPath, *_mainTrack)
        && _songParser->toNotes(backingPath, *_backingTrack)){
        _songPlayer->loadSong(*_mainTrack, *_backingTrack);
        return true;
    }

    return false;
}

void GameManager::startSong(){
    _isSongPlaying = true;
    _songPlayer->setPlayback(true);
    _songClock->startClock();
}

// From SongPlayer
void GameManager::onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt){
    _isSongPlaying = evt.isSongPlaying();
}

// From MenuNavigator
void GameManager::onSongChosen(const EventSongChosen& evt){
    Song song = evt.getSong();
    if(loadSong(song.getMainPath(), song.getBackingPath())){
        startSong();
    }
}

void GameManager::tick(){
    if(_isSongPlaying){
        _songClock->tick();
    }
}