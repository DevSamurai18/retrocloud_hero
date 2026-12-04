#include "Entities/SongPlayer.h"
#include "Configs/GameConfig.h"
#include "Utilities/DelayUtils.h"

SongPlayer::SongPlayer(AudioSynth* synth) :
    _songTimeMs(0),
    _mainTrack(new std::queue<NoteInfo>()),
    _backingTrack(new std::queue<NoteInfo>()),
    _currentFinishTimeMs(0),
    _isFinishTimerStarted(false),
    _synth(synth){
    //
}

void SongPlayer::setPlayback(bool isPlaying){
    if (isPlaying){
        _currentFinishTimeMs = 0;
        _isFinishTimerStarted = false;
    }

    EventSongPlaybackStateChanged evt{isPlaying};
    notifyObservers(evt);
}

void SongPlayer::loadSong(
    const std::queue<NoteInfo>& main, 
    const std::queue<NoteInfo>& backing){
    _songTimeMs = 0;
    *_mainTrack = main;
    *_backingTrack = backing;
}

// From SongClock
void SongPlayer::onSongTimeChanged(const EventSongTimeChanged& evt){
    _songTimeMs = evt.getSongTime();

        if (_mainTrack->empty() && _backingTrack->empty()){
        if (!_isFinishTimerStarted){
            _currentFinishTimeMs = millis();
            _isFinishTimerStarted = true;
        }

        if (DelayUtils::delay(SONG_FINISH_DELAY, _currentFinishTimeMs)){
            _isFinishTimerStarted = false;
            setPlayback(false);
        }
    }

    _searchIncomingNotes();
    _playBackingTrack();
}

void SongPlayer::_searchIncomingNotes() {
    vector<NoteInfo> foundNotes;
    const uint32_t lookaheadEndMs = _songTimeMs + LOOKAHEAD_MS;

    while(!_mainTrack->empty() && _mainTrack->front().timeMs < lookaheadEndMs){
        foundNotes.push_back(_mainTrack->front());
        _mainTrack->pop();
    }

    if (!foundNotes.empty()) {
        EventIncomingNotesFound evt{foundNotes};
        notifyObservers(evt);
    }
}

void SongPlayer::_playBackingTrack(){
    if (_backingTrack->empty()){
        return;
    }

    while(!_backingTrack->empty() 
        && _backingTrack->front().timeMs <= _songTimeMs){
        _synth->playNote(_backingTrack->front(), AudioChannel::Backing);
        _backingTrack->pop();
    }
}