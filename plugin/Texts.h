/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "DOUBLE", u8"How many more players join in, from one to four on each side." },
    { "RATE", u8"How fast they waver." },
    { "DEPTH", u8"How far they waver." },
    { "DRIFT", u8"How human they are: everybody wanders off a little on his own." },
    { "SPREAD", u8"How far apart they stand." },
    { "TONE", u8"The players darker or brighter." },
    { "LOW CUT", u8"The bass is not doubled below this, it stays firm." },
    { "MIX", u8"Dry to wet." },
    { "DISPLAY", u8"Every line behind a head is one more player." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"An ensemble chorus: one voice becomes a crowd.", u8"" },
    { 'H', u8"A crowd in 10 seconds", u8"" },
    { 'R', u8"STEP 1", u8"Load it on a synth, a guitar or a voice (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"Turn DOUBLE." },
    { 'R', u8"STEP 3", u8"RATE low and DEPTH high for wide, the other way round for vibrato." },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
