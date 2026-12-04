#include "Entities/CompositeUI.h"

CompositeUI::CompositeUI() :
    _uis(new vector<IUI*>()){

}

void CompositeUI::addUI(IUI* ui) {
    if (ui) {
        _uis->push_back(ui);
    }
}

void CompositeUI::showMenu() {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->showMenu();
        }
    }
}

void CompositeUI::showHud() {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->showHud();
        }
    }
}

void CompositeUI::onHitEvaluated(const EventHitEvaluated& evt) {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->onHitEvaluated(evt);
        }
    }
}

void CompositeUI::onButtonInteracted(const EventButtonInteracted& evt) {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->onButtonInteracted(evt);
        }
    }
}

void CompositeUI::onIncomingNotesFound(const EventIncomingNotesFound& evt) {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->onIncomingNotesFound(evt);
        }
    }
}

void CompositeUI::onSongTimeChanged(const EventSongTimeChanged& evt) {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->onSongTimeChanged(evt);
        }
    }
}

void CompositeUI::onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt) {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->onSongPlaybackStateChanged(evt);
        }
    }
}

void CompositeUI::onMenuIndexChanged(const EventMenuIndexChanged& evt) {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->onMenuIndexChanged(evt);
        }
    }
}

void CompositeUI::onScoreChanged(const EventScoreChanged& evt) {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->onScoreChanged(evt);
        }
    }
}

void CompositeUI::onMultiplierChanged(const EventMultiplierChanged& evt) {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->onMultiplierChanged(evt);
        }
    }
}

void CompositeUI::updateSongNameList(const vector<String>& songList) {
    for (size_t i = 0; i < _uis->size(); i++) {
        IUI* ui = _uis->at(i);
        if (ui) {
            ui->updateSongNameList(songList);
        }
    }
}