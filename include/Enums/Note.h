#pragma once
#include <Arduino.h>

enum class Note : uint8_t {
    NCm1 = 0,   NCsm1 = 1,   NDm1 = 2,   NDsm1 = 3,   NEm1 = 4,   NFm1 = 5,
    NFsm1 = 6,  NGm1 = 7,    NGsm1 = 8,  NAm1 = 9,    NAsm1 = 10, NBm1 = 11,

    NC0 = 12,   NCs0 = 13,   ND0 = 14,   NDs0 = 15,   NE0 = 16,   NF0 = 17,
    NFs0 = 18,  NG0 = 19,    NGs0 = 20,  NA0 = 21,    NAs0 = 22,  NB0 = 23,

    NC1 = 24,   NCs1 = 25,   ND1 = 26,   NDs1 = 27,   NE1 = 28,   NF1 = 29,
    NFs1 = 30,  NG1 = 31,    NGs1 = 32,  NA1 = 33,    NAs1 = 34,  NB1 = 35,

    NC2 = 36,   NCs2 = 37,   ND2 = 38,   NDs2 = 39,   NE2 = 40,   NF2 = 41,
    NFs2 = 42,  NG2 = 43,    NGs2 = 44,  NA2 = 45,    NAs2 = 46,  NB2 = 47,

    NC3 = 48,   NCs3 = 49,   ND3 = 50,   NDs3 = 51,   NE3 = 52,   NF3 = 53,
    NFs3 = 54,  NG3 = 55,    NGs3 = 56,  NA3 = 57,    NAs3 = 58,  NB3 = 59,

    NC4 = 60,   NCs4 = 61,   ND4 = 62,   NDs4 = 63,   NE4 = 64,   NF4 = 65,
    NFs4 = 66,  NG4 = 67,    NGs4 = 68,  NA4 = 69,    NAs4 = 70,  NB4 = 71,

    NC5 = 72,   NCs5 = 73,   ND5 = 74,   NDs5 = 75,   NE5 = 76,   NF5 = 77,
    NFs5 = 78,  NG5 = 79,    NGs5 = 80,  NA5 = 81,    NAs5 = 82,  NB5 = 83,

    NC6 = 84,   NCs6 = 85,   ND6 = 86,   NDs6 = 87,   NE6 = 88,   NF6 = 89,
    NFs6 = 90,  NG6 = 91,    NGs6 = 92,  NA6 = 93,    NAs6 = 94,  NB6 = 95,

    NC7 = 96,   NCs7 = 97,   ND7 = 98,   NDs7 = 99,   NE7 = 100,  NF7 = 101,
    NFs7 = 102, NG7 = 103,   NGs7 = 104, NA7 = 105,   NAs7 = 106, NB7 = 107,

    NC8 = 108,  NCs8 = 109,  ND8 = 110,  NDs8 = 111,  NE8 = 112,  NF8 = 113,
    NFs8 = 114, NG8 = 115,   NGs8 = 116, NA8 = 117,   NAs8 = 118, NB8 = 119,

    NC9 = 120,  NCs9 = 121,  ND9 = 122,  NDs9 = 123,  NE9 = 124,  NF9 = 125,
    NFs9 = 126, NG9 = 127,

    Invalid = 255
};