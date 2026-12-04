#pragma once

#include <Utilify/BasicVector.h>
#include "Managers/GameManager.h"
#include "Managers/ButtonManager.h"
#include "Interfaces/IDisplay.h"
#include "Interfaces/IButton.h"
#include "Interfaces/IAudioOutput.h"
#include "Entities/CompositeUI.h"
#include "Entities/SongClock.h"
#include "Entities/SongPlayer.h"
#include "Entities/MenuNavigator.h"
#include "Entities/HitEvaluator.h"
#include "Entities/SongScore.h"
#include "Entities/Song.h"
#include "Entities/AudioSynth.h"


class ISongParser;

class Program {
    public:
        Program();
        ~Program();
        void setup();
        void tick();
        
    private:
        IDisplay* _display;
        CompositeUI* _uis;
        ISongParser* _songParser;
        SongClock* _songClock;
        IAudioOutput* _audioOutput;
        AudioSynth* _audioSynth;
        SongPlayer* _songPlayer;
        SongScore* _songScore;
        MenuNavigator* _menuNavigator;
        HitEvaluator* _hitEvaluator;
        GameManager* _gameManager;
        ButtonManager* _buttonManager;
        IButton* _button1;
        IButton* _button2;
        IButton* _button3;
        IButton* _button4;
        vector<Song> _songs;

        void _registerObservers();
        void _loadSongs();
        void _assignButtons();
};