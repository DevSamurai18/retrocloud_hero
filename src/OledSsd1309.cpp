#include "Entities/OledSsd1309.h"

#include <Wire.h>
#include "Configs/DisplayConfig.h"
#include "Configs/GameConfig.h"
#include "Utilities/UIUtils.h"

OledSsd1309::OledSsd1309(uint8_t sda, uint8_t scl) :
    _sda(sda),
    _scl(scl),
    _display(new U8G2_SSD1309_128X64_NONAME0_F_HW_I2C(U8G2_R1, U8X8_PIN_NONE)),
    _displayedScore(99999),
    _displayedMultiplier(10),
    _displayedRating(HitRating::Empty),
    _selectedSongIndex(0),
    _lastDrawMs(millis()),
    _isButtonPressed(new vector<bool>(4, false)),
    _incomingNotes(new vector<NoteInfo>()),
    _songTimeMs(0),
    _songList(new vector<String>()),
    _isSongPlaying(false){
    //
}

void OledSsd1309::showHud() {
    if (!_display) {
        return;
    }

    const uint8_t displayW = _display->getDisplayWidth();

    _display->clearBuffer();

    _display->setFont(SCORE_FONT);
    _display->setCursor(SCORE_X, SCORE_Y);
    _display->printf("%lu", _displayedScore);

    char multiplierBuf[5];
    snprintf(
        multiplierBuf, 
        sizeof(multiplierBuf), 
        "%ux", 
        _displayedMultiplier
    );
    
    uint16_t multiplierW = _display->getStrWidth(multiplierBuf);
    _display->setCursor(displayW - multiplierW - MULTIPLIER_W_BUFFER, SCORE_Y);
    _display->print(multiplierBuf);

    _display->drawHLine(SCORE_DIVIDER_X, SCORE_DIVIDER_Y, displayW);

    const uint8_t totalGridW = 
        (TARGET_BOX_NB * TARGET_BOX_W) + ((TARGET_BOX_NB -1) * TARGET_BOX_GAP); 
    const uint8_t startX = (displayW - totalGridW) / 2;

    for (uint8_t i = 0; i < TARGET_BOX_NB; i++) {
        uint8_t currentX = startX + i * (TARGET_BOX_W + TARGET_BOX_GAP);

        if (_isButtonPressed->at(i)) {
            _display->drawBox(
                currentX, 
                TARGET_BOX_Y, 
                TARGET_BOX_W, 
                TARGET_BOX_H
            );
            _display->setDrawColor(COLOR_WHITE);
        } else {
            _display->drawFrame(
                currentX, 
                TARGET_BOX_Y, 
                TARGET_BOX_W, 
                TARGET_BOX_H
            );
            _display->setDrawColor(COLOR_BLACK);
        }

        _display->setDrawColor(COLOR_BLACK);
    }

    _drawFallingNotes(startX);
    _display->drawHLine(NOTE_BOTTOM_LINE_X, NOTE_BOTTOM_LINE_Y, displayW);

    const char* ratingStr = UIUtils::ratingToStr(_displayedRating);
    if (ratingStr[0] != '\0') {
        _display->setFont(RATING_FONT);
        uint16_t ratingW = _display->getStrWidth(ratingStr);
        uint8_t ratingX  = (ratingW < displayW) 
            ? (displayW - ratingW) / 2 
            : 0;
        _display->drawStr(ratingX, RATING_Y, ratingStr);
    }

    _display->sendBuffer();
}

void OledSsd1309::showMenu() {
    if (!_display || !_songList) {
        return;
    }

    const uint8_t displayW = _display->getDisplayWidth();
    const uint8_t displayH = _display->getDisplayHeight();

    _display->clearBuffer();
    _display->setFont(MENU_FONT);

    const int16_t lineH = _display->getMaxCharHeight() + MENU_PADDING_Y;
    const uint8_t visibleRows = (displayH > MENU_TOP_MARGIN)
        ? static_cast<uint8_t>((displayH - MENU_TOP_MARGIN) / lineH)
        : 1;

    _display->drawStr(MENU_TITLE_X, MENU_TITLE_Y, MENU_TITLE);
    _display->drawHLine(MENU_LINE_X, MENU_LINE_Y, displayW);

    if (_songList->empty()) {
        _display->drawStr(MENU_LEFT_MARGIN, MENU_TOP_MARGIN + lineH, MENU_NO_SONG_ERROR);
        _display->sendBuffer();
        return;
    }

    size_t selected = _selectedSongIndex;
    if (selected >= _songList->size()) {
        selected = _songList->size() - 1;
    }

    size_t scrollOffset = 0;
    if (selected >= visibleRows) {
        scrollOffset = selected - visibleRows + 1;
    }

    for (uint8_t row = 0; row < visibleRows; ++row) {
        const size_t idX = scrollOffset + row;
        if (idX >= _songList->size()) {
            break;
        }

        const int16_t rowTopY = MENU_TOP_MARGIN + static_cast<int16_t>(row) * lineH;
        const int16_t baselineY = rowTopY + _display->getAscent() + 1;
        const bool isSelected = (idX == selected);

        if (isSelected) {
            _display->setDrawColor(COLOR_BLACK);
            _display->drawBox(0, rowTopY, displayW, lineH);
            _display->setDrawColor(COLOR_WHITE);
        } else {
            _display->setDrawColor(COLOR_BLACK);
        }

        _display->drawStr(MENU_LEFT_MARGIN, baselineY, _songList->at(idX).c_str());
    }

    _display->setDrawColor(COLOR_BLACK);
    _display->sendBuffer();
}

void OledSsd1309::updateSongNameList(const vector<String>& songList){
    if (_songList) {
        *_songList = songList;
    }
    _selectedSongIndex = 0;
}

// From IButton
void OledSsd1309::onButtonInteracted(const EventButtonInteracted& evt){
    if (evt.getAction() == ButtonAction::Pressed){
        _isButtonPressed->at(evt.getButton()) = true;
    }
    else if (evt.getAction() == ButtonAction::Released){
        _isButtonPressed->at(evt.getButton()) = false;
    }
}

// From HitEvaluator
void OledSsd1309::onHitEvaluated(const EventHitEvaluated& evt){
    _displayedRating = evt.getHitRating();
    if (evt.hasNote()){
        _eraseNote(evt.getNote());
    }
}

// From SongPlayer
void OledSsd1309::onIncomingNotesFound(const EventIncomingNotesFound& evt){
    if (!_incomingNotes){
        return;
    }
    

    vector<NoteInfo> incomingNotes = evt.getIncomingNotes();
    for (const NoteInfo& note : incomingNotes) {
        _incomingNotes->push_back(note);
    }
}

// From SongClock
void OledSsd1309::onSongTimeChanged(const EventSongTimeChanged& evt){
    _songTimeMs = evt.getSongTime();
}

// From MenuNavigator
void OledSsd1309::onMenuIndexChanged(const EventMenuIndexChanged& evt){
    _selectedSongIndex = evt.getIndex();
}

// From GameManager & SongPlayer
void OledSsd1309::onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt){
    _isSongPlaying = evt.isSongPlaying();
    _displayedRating = HitRating::Empty;
}

// From SongScore
void OledSsd1309::onScoreChanged(const EventScoreChanged& evt){
    _displayedScore = evt.getScore();
}

// From SongScore
void OledSsd1309::onMultiplierChanged(const EventMultiplierChanged& evt){
    _displayedMultiplier = evt.getMultiplier();
}

void OledSsd1309::setup(){
    Wire.begin(_sda, _scl);
    Wire.setClock(CLOCK);  
    _display->begin();
}

void OledSsd1309::tick() {
    if (!_display) {
        return;
    }

    uint32_t now = millis();

    if (now - _lastDrawMs >= FRAME_INTERVAL_MS) {
        _lastDrawMs = now;
        if (_isSongPlaying){
            showHud();
        }
        else{
            showMenu();
        }
    }
}

void OledSsd1309::_drawFallingNotes(uint8_t startX) {
    if (!_display || !_incomingNotes) {
        return;
    }

    const int16_t targetCenterY = static_cast<int16_t>(TARGET_BOX_Y) + (static_cast<int16_t>(TARGET_BOX_H) / 2);
    const int16_t hitTopY = targetCenterY - (static_cast<int16_t>(NOTE_H) / 2);
    const int16_t travelH = hitTopY - static_cast<int16_t>(NOTE_START_Y);

    _display->setDrawColor(COLOR_BLACK);

    vector<NoteInfo>::iterator i = _incomingNotes->begin();
    while (i != _incomingNotes->end()) {
        const NoteInfo& note = *i;
        const int32_t msLeft = note.timeMs - _songTimeMs;

        if (msLeft < -GRACE_MS) {
            i = _incomingNotes->erase(i);
            continue;
        }

        if (msLeft > static_cast<int32_t>(LOOKAHEAD_MS)) {
            ++i;
            continue;
        }

        int16_t noteY = 
            hitTopY - static_cast<int16_t>((msLeft * travelH) / 
            static_cast<int32_t>(LOOKAHEAD_MS));

        uint8_t lane = static_cast<uint8_t>(note.button);
        uint8_t noteX = static_cast<uint8_t>(
            startX + lane * (TARGET_BOX_W + TARGET_BOX_GAP) + NOTE_X_BUFFER);
        _display->drawBox(noteX, noteY, NOTE_W, NOTE_H);

        ++i;
    }
}

void OledSsd1309::_eraseNote(const NoteInfo& note){
    if (!_incomingNotes) {
        return;
    }

    vector<NoteInfo>::iterator i = _incomingNotes->begin();
    while (i != _incomingNotes->end()){
        const NoteInfo& currentNote = *i;
        if (currentNote.button == note.button 
            && currentNote.timeMs == note.timeMs){
            _incomingNotes->erase(i);
            break;
        }
        else{
            ++i;
        }
    }
}