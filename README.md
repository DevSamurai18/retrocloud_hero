# RetroCloud Hero — Portable Retro Synth Rhythm Game
**Version 1.0**

A portable synthwave rhythm game built for the ESP32, featuring 4-lane note scrolling, combo multipliers, and real-time audio/visual feedback.

## Hardware & Tech Stack
- **Microcontroller:** ESP32
- **Display:** OLED SSD1309 Display 
- **Audio:** MAX98357A I2S Class D audio Amp/DAC
- **Controls:** 4 keyboard keys
- **Firmware:** C++ / Arduino / PlatformIO

## Setup & Installation
1. Clone this repository.
2. Upload the filesystem image (audio/song data) to your ESP32.
3. Build and flash the firmware project onto your ESP32.

## User Manual

### Menu Navigation
- **Button 1:** Navigate up
- **Button 2:** Navigate down
- **Button 3:** unused
- **Button 4:** Confirm selection

### Gameplay
- Once a song is selected, the track begins automatically and notes scroll down 4 lanes.
- Press the button corresponding to each lane (**Buttons 1–4**, left to right) as a note aligns with the center of the target box at the bottom to score points.
- Chain consecutive accurate hits to build a combo multiplier and increase the point value per note.
- When the song finishes, the game automatically returns to the main menu.

---


© 2026 Nicolas Dignard. All Rights Reserved. Shared for portfolio review only.