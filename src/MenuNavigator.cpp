#include "Entities/MenuNavigator.h"

MenuNavigator::MenuNavigator() :
    _songList(new vector<Song>()),
    _selectedIndex(0),
    _isSongPlaying(false){
    //
}

void MenuNavigator::loadSongList(const vector<Song>& songList){
    _songList = &songList;
}

// From SongPlayer
void MenuNavigator::onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt){
    _isSongPlaying = evt.isSongPlaying();
}

// From IButton
void MenuNavigator::onButtonInteracted(const EventButtonInteracted& evt){
    if (!_songList || _songList->empty()){
        return;
    }

    if (_isSongPlaying){
        return;
    }

    if (evt.getAction() == ButtonAction::Released){
        return;
    }

    const uint8_t maxIndex = _songList->size() -1;
    bool hasIndexChanged = false;

    switch(evt.getButton()){
        case Button::Button1: {
            // up
            if (_selectedIndex > 0){
                --_selectedIndex;
                hasIndexChanged = true;
            }
            break;
        }

        case Button::Button2: {
            // down
            if(_selectedIndex < maxIndex){
                ++_selectedIndex;
                hasIndexChanged = true;
            }
            break;
        }

        case Button::Button4: {
            // confirm
            EventSongChosen evt(_songList->at(_selectedIndex));
            notifyObservers(evt);
            break;
        }
        default: {
            // nothing happens
            break;
        }
    }

    if (hasIndexChanged){
        EventMenuIndexChanged evt(_selectedIndex);
        notifyObservers(evt);
    }
}