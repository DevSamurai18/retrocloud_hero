#pragma once

#include "Enums/HitRating.h"

class UIUtils{
    public:
        static const char* ratingToStr(HitRating rating) {
            switch (rating) {
                case HitRating::Perfect: 
                    return "PERFECT";
                case HitRating::Great:   
                    return "GREAT";
                case HitRating::Good:    
                    return "GOOD";
                case HitRating::Miss:    
                    return "MISS";
                case HitRating::Empty:    
                    return "";
                default:                 
                    return "";
            }
        }
};