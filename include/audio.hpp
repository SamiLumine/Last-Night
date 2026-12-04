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
    LEVEL1, // during a run, looping: from the start
    LEVEL2, // from MUSIC_LEVEL2_TIME
    LEVEL3, // from MUSIC_LEVEL3_TIME to the end
    ENDING, // after a death, once
    COUNT
};

void MusicStart(Track track); // from the beginning, stopping the current track
void MusicCrossfade(Track track); // from the beginning, while the current track fades out
void MusicPause(bool paused); // keeps the position
void MusicUpdate(); // every frame: refills the stream
