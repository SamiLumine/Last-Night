#include "../include/audio.hpp"
#include "raylib.h"

struct SfxFile {
    const char* path;
    float       volume; // frequent sounds are quieter
};

// In the order of Sfx. Sounds by Juhani Junkala (SubspaceAudio), CC0.
static const SfxFile FILES[(int)Sfx::COUNT] = {
    { "assets/sounds/sfx_wpn_sword3.wav",          0.5f },
    { "assets/sounds/sfx_weapon_singleshot2.wav",  0.5f },
    { "assets/sounds/sfx_wpn_laser1.wav",          0.4f },
    { "assets/sounds/sfx_damage_hit2.wav",         0.3f },
    { "assets/sounds/sfx_exp_shortest_soft1.wav",  0.4f },
    { "assets/sounds/sfx_sounds_damage1.wav",      0.8f },
    { "assets/sounds/sfx_deathscream_human4.wav",  0.8f },
    { "assets/sounds/sfx_movement_jump5.wav",      0.5f },
    { "assets/sounds/sfx_coin_single3.wav",        0.3f },
    { "assets/sounds/sfx_sounds_powerup3.wav",     0.6f },
    { "assets/sounds/sfx_exp_short_soft1.wav",     0.5f },
    { "assets/sounds/sfx_movement_portal5.wav",    0.6f },
    { "assets/sounds/sfx_menu_select2.wav",        0.5f },
};

// Empty until AudioLoad: playing an empty sound does nothing, as in the simulator
static Sound sounds[(int)Sfx::COUNT] = {};

// In the order of Track. Retro Game Music Pack by Juhani Junkala, CC0, re-encoded from WAV to QOA (five times smaller)
static const char* TRACK_PATHS[(int)Track::COUNT] = {
    "assets/music/title.qoa",
    "assets/music/level1.qoa",
    "assets/music/level2.qoa",
    "assets/music/level3.qoa",
    "assets/music/ending.qoa",
};
static const float MUSIC_VOLUME = 0.35f; // under the sound effects
static Music tracks[(int)Track::COUNT] = {};
static Music* music = &tracks[0]; // the track that plays

void AudioLoad()
{
    for (int i = 0; i < (int)Sfx::COUNT; i++) {
        sounds[i] = LoadSound(FILES[i].path);
        SetSoundVolume(sounds[i], FILES[i].volume);
    }
    for (int i = 0; i < (int)Track::COUNT; i++) {
        tracks[i] = LoadMusicStream(TRACK_PATHS[i]);
        SetMusicVolume(tracks[i], MUSIC_VOLUME);
    }
    tracks[(int)Track::ENDING].looping = false;
}

void AudioUnload()
{
    for (Sound& sound : sounds) UnloadSound(sound);
    for (Music& track : tracks) UnloadMusicStream(track);
}

void PlaySfx(Sfx sfx)
{
    PlaySound(sounds[(int)sfx]);
}

void MusicStart(Track track)
{
    StopMusicStream(*music);
    music = &tracks[(int)track];
    StopMusicStream(*music); // rewinds
    PlayMusicStream(*music);
}

void MusicPause(bool paused)
{
    if (paused) PauseMusicStream(*music);
    else ResumeMusicStream(*music);
}

void MusicUpdate()
{
    UpdateMusicStream(*music);
}
