#pragma once

#include <Arduino.h>

class DelayUtils
{
    public:
        static bool delay(uint32_t intervalle, uint32_t& dernierTemps) 
        {
            unsigned long tempsCourant = millis();
            if (tempsCourant - dernierTemps >= intervalle) 
            {
                return true;
            }
            return false;
        }
};
