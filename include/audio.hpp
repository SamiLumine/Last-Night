#pragma once

// Sound effects, one per game event
enum class Sfx {
    SWORD,        // swordsman swing
    ARROW,        // archer shot
    ORB,          // wizard shot
    ENEMY_HIT,
    ENEMY_DEATH,
    PLAYER_HIT,
    PLAYER_DEATH,
    JUMP,
    PICKUP,       // experience crystal
    LEVEL_UP,
    EXPLOSION,    // explosive arrow
    SPELL,        // any ability cast
    SELECT,       // choice in a menu
    COUNT
};

void AudioLoad();   // after InitAudioDevice
void AudioUnload(); // before CloseAudioDevice
// Replays the sound from its start if it is already playing: a burst of hits makes one sound, not a roar
void PlaySfx(Sfx sfx);

// Background music: one track plays at a time
enum class Track {
    TITLE,  // title screen and hero choice, looping
    LEVEL,  // during a run, looping
    ENDING, // after a death, once
    COUNT
};

void MusicStart(Track track); // from the beginning, stopping the current track
void MusicPause(bool paused); // keeps the position
void MusicUpdate(); // every frame: refills the stream
