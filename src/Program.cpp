#include "Program.h"

#include <LittleFS.h>
#include "Configs/IOConfig.h"
#include "Configs/AudioConfig.h"
#include "Entities/SongParserCsv.h"
#include "Entities/Key.h"
#include "Entities/OledSsd1309.h"
#include "Entities/I2sMax98357.h"
#include "Interfaces/IObserver.h"

void _audioTask(void* param);
vector<Song> _parseSongs();
vector<String> _extractSongNames(const vector<Song>& songs);

Program::Program() :
    _display(new OledSsd1309(DISPLAY_SDA, DISPLAY_SCL)),
    _uis(new CompositeUI()),
    _songParser(new SongParserCsv()),
    _songClock(new SongClock()),
    _audioOutput(new I2sMax98357(
        PIN_BCLK,
        PIN_WS,
        PIN_DOUT,
        SAMPLE_RATE
    )),
    _audioSynth(new AudioSynth(_audioOutput)),
    _songPlayer(new SongPlayer(_audioSynth)),
    _songScore(new SongScore()),
    _menuNavigator(new MenuNavigator()),
    _hitEvaluator(new HitEvaluator()),
    _gameManager(new GameManager(_songParser, _songClock, _songPlayer)),
    _buttonManager(new ButtonManager()),
    _button1(new Key(Button::Button1, BUTTON1_PIN)),
    _button2(new Key(Button::Button2, BUTTON2_PIN)),
    _button3(new Key(Button::Button3, BUTTON3_PIN)),
    _button4(new Key(Button::Button4, BUTTON4_PIN)),
    _songs(){
    //
}

Program::~Program() {

}
    
void Program::setup() {
    LittleFS.begin(true);

    // Run audio on its own thread
    xTaskCreatePinnedToCore(
        _audioTask,
        "AudioTask",
        4096,
        _audioSynth,
        2,
        nullptr,
        0 
    );

    _display->setup();
    _audioOutput->setup();
    _button1->setup();
    _button2->setup();
    _button3->setup();
    _button4->setup();

    _uis->addUI(_display);

    _assignButtons();
    _registerObservers();
    _loadSongs();
}

void Program::tick() {
    _gameManager->tick();
    _buttonManager->tick();
    _display->tick();
}

void Program::_assignButtons(){
    _buttonManager->assignButton(Button::Button1, _button1);
    _buttonManager->assignButton(Button::Button2, _button2);
    _buttonManager->assignButton(Button::Button3, _button3);
    _buttonManager->assignButton(Button::Button4, _button4);
}

void Program::_loadSongs(){
    _songs = _parseSongs();
    _menuNavigator->loadSongList(_songs);
    _uis->updateSongNameList(_extractSongNames(_songs));
}

void Program::_registerObservers(){
    _buttonManager->registerObserver(_uis);
    _buttonManager->registerObserver(_hitEvaluator);
    _buttonManager->registerObserver(_menuNavigator);
    _songScore->registerObserver(
        static_cast<IObserver<EventScoreChanged>*>(_uis)
    );
    _songScore->registerObserver(
        static_cast<IObserver<EventMultiplierChanged>*>(_uis)
    );
    _songPlayer->registerObserver(
        static_cast<IObserver<EventIncomingNotesFound>*>(_uis)
    );
    _songPlayer->registerObserver(
        static_cast<IObserver<EventSongPlaybackStateChanged>*>(_uis)
    );
    _songPlayer->registerObserver(_hitEvaluator);
    _songPlayer->registerObserver(_menuNavigator);
    _songPlayer->registerObserver(_songScore);
    _songPlayer->registerObserver(_gameManager);
    _songClock->registerObserver(_uis);
    _songClock->registerObserver(_songPlayer);
    _songClock->registerObserver(_hitEvaluator);
    _menuNavigator->registerObserver(_uis);
    _menuNavigator->registerObserver(_gameManager);
    _hitEvaluator->registerObserver(_uis);
    _hitEvaluator->registerObserver(_songScore);
    _hitEvaluator->registerObserver(_audioSynth);
}

vector<Song> _parseSongs() {
    vector<Song> songs;

    File songsDir = LittleFS.open("/songs");
    if (!songsDir || !songsDir.isDirectory()) {
        return songs;
    }

    File entry = songsDir.openNextFile();
    while (entry) {
        if (entry.isDirectory()) {
            String rawName = String(entry.name());

            int lastSlash = rawName.lastIndexOf('/');
            String folderName = (lastSlash >= 0) 
                ? rawName.substring(lastSlash + 1) 
                : rawName;

            if (folderName.length() > 0) {
                String folderPath = "/songs/" + folderName;
                String mainPath = folderPath + "/play.csv";
                String backingPath = folderPath + "/bg.csv";

                String mainName = folderName;
                mainName.replace('-', ' ');

                if (LittleFS.exists(mainPath)) {
                    songs.emplace_back(mainPath, mainName, backingPath);
                    Serial.print(backingPath);
                    Serial.print(mainPath);
                }
            }
        }
        entry.close();
        entry = songsDir.openNextFile();
    }

    songsDir.close();
    return songs;
}

vector<String> _extractSongNames(const vector<Song>& songs) {
    std::vector<String> names;
    names.reserve(songs.size());

    for (const Song& song : songs) {
        names.push_back(song.getMainName());
    }

    return names;
}

void _audioTask(void* param) {
    AudioSynth* synth = static_cast<AudioSynth*>(param);
    for (;;) { 
        if (synth != nullptr) {
            synth->tick();
        }
    }
}

