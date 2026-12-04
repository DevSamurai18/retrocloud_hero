#include "Entities/SongScore.h"

#include "Configs/GameConfig.h"

SongScore::SongScore() :
    _multiplier(MIN_MULTIPLIER),
    _comboCounter(0),
    _score(MIN_SCORE){
    //
}

void SongScore::onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt){
    _multiplier = MIN_MULTIPLIER;
    _score = MIN_SCORE;
}

// from HitEvaluator
void SongScore::onHitEvaluated(const EventHitEvaluated& evt){
    HitRating rating = evt.getHitRating();
    bool multiplierChanged = false;
    
    if (rating == HitRating::Miss){
        _comboCounter = 0;

        if (_multiplier != MIN_MULTIPLIER){
            _multiplier = MIN_MULTIPLIER;
            multiplierChanged = true;
        }
    }
    else{
        ++_comboCounter;
    }

    if (_multiplier < MAX_MULTIPLIER
    && _comboCounter == MULTIPLIER_THRESHOLD * _multiplier){
        ++_multiplier;
        multiplierChanged = true;
    }

    if (multiplierChanged){
        EventMultiplierChanged multiEvt(_multiplier);
        notifyObservers(multiEvt);
    }

    if (_score == MAX_SCORE){
        return;
    }

    uint16_t points = _getPoints(rating);
    if (_score + points <= MAX_SCORE){
        _score += points;
    }
    else{
        _score = MAX_SCORE;
    }

    EventScoreChanged scoreEvt(_score);
    notifyObservers(scoreEvt);
}

uint16_t SongScore::_getPoints(HitRating hitRating){
    switch(hitRating){
        case HitRating::Perfect: {
            return _multiplier * PERFECT_POINTS;
        }
        case HitRating::Great: {
            return _multiplier * GREAT_POINTS;
        }
        case HitRating::Good: {
            return _multiplier * GOOD_POINTS;
        }
        case HitRating::Miss: {
            return MISS_POINTS;
        }
        default: {
            return MISS_POINTS;
        }
    }
}