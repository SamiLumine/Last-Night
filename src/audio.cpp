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

// "Level 1" of the Retro Game Music Pack by Juhani Junkala, CC0, re-encoded from WAV to QOA (2.6 MB instead of 13)
static const char* MUSIC_PATH = "assets/music/level1.qoa";
static const float MUSIC_VOLUME = 0.35f; // under the sound effects
static Music music = {};

void AudioLoad()
{
    for (int i = 0; i < (int)Sfx::COUNT; i++) {
        sounds[i] = LoadSound(FILES[i].path);
        SetSoundVolume(sounds[i], FILES[i].volume);
    }
    music = LoadMusicStream(MUSIC_PATH);
    SetMusicVolume(music, MUSIC_VOLUME);
}

void AudioUnload()
{
    for (Sound& sound : sounds) UnloadSound(sound);
    UnloadMusicStream(music);
}

void PlaySfx(Sfx sfx)
{
    PlaySound(sounds[(int)sfx]);
}

void MusicStart()
{
    StopMusicStream(music); // rewinds
    PlayMusicStream(music);
}

void MusicStop()
{
    StopMusicStream(music);
}

void MusicPause(bool paused)
{
    if (paused) PauseMusicStream(music);
    else ResumeMusicStream(music);
}

void MusicUpdate()
{
    UpdateMusicStream(music);
}
