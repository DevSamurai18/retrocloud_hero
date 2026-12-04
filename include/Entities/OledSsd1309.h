#pragma once

#include <Arduino.h>
#include <U8g2lib.h>
#include <Utilify/BasicVector.h>
#include "Interfaces/IDisplay.h"
#include "Entities/NoteInfo.h"

class OledSsd1309 : public IDisplay{
    public:
        OledSsd1309(uint8_t sda, uint8_t scl);
        void setup() override;
        void tick() override;
        void showHud() override;
        void showMenu() override;
        void updateSongNameList(const vector<String>& songList) override;
        void onButtonInteracted(const EventButtonInteracted& evt) override;
        void onHitEvaluated(const EventHitEvaluated& evt) override;
        void onIncomingNotesFound(const EventIncomingNotesFound& evt) override;
        void onSongTimeChanged(const EventSongTimeChanged& evt) override;
        void onMenuIndexChanged(const EventMenuIndexChanged& evt) override;
        void onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt) override;
        void onScoreChanged(const EventScoreChanged& evt) override;
        void onMultiplierChanged(const EventMultiplierChanged& evt) override;

    private:
        uint8_t _sda;
        uint8_t _scl;
        U8G2_SSD1309_128X64_NONAME0_F_HW_I2C* _display;
        uint32_t _displayedScore;
        uint8_t _displayedMultiplier;
        HitRating _displayedRating;
        uint8_t _selectedSongIndex;
        uint32_t _lastDrawMs;
        vector<bool>* _isButtonPressed;
        vector<NoteInfo>* _incomingNotes; 
        uint32_t _songTimeMs;
        vector<String>* _songList;
        bool _isSongPlaying;

        void _drawFallingNotes(uint8_t startX);
        void _eraseNote(const NoteInfo& note);
};