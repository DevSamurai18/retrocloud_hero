#pragma once

#include <Utilify/BasicVector.h>
#include "Interfaces/IUI.h"

class CompositeUI : public IUI {
    public:
        CompositeUI();
        void addUI(IUI* ui);
        void showHud() override;
        void showMenu() override;
        void updateSongNameList(const vector<String>& songList) override;
        void onHitEvaluated(const EventHitEvaluated& evt) override;
        void onButtonInteracted(const EventButtonInteracted& evt) override;
        void onIncomingNotesFound(const EventIncomingNotesFound& evt) override;
        void onSongTimeChanged(const EventSongTimeChanged& evt) override;
        void onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt) override;
        void onMenuIndexChanged(const EventMenuIndexChanged& evt) override;
        void onScoreChanged(const EventScoreChanged& evt) override;
        void onMultiplierChanged(const EventMultiplierChanged& evt) override;
        void tick();


    private:
        vector<IUI*>* _uis;
};