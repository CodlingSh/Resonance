#ifndef SOUNDS_H
#define SOUNDS_H

#include <CHGame.h>

enum SoundID : uint8_t {
    SFX_SWAP,
    SFX_DROP,
    SFX_BEAM,
    SFX_POWER_RED,
    SFX_POWER_BLUE,
    SFX_POWER_GREEN,
    SFX_POWER_YELLOW,
    SFX_POWER_PURPLE,
    SFX_DESTROY,
    SFX_GAME_OVER,
    SOUND_COUNT
};

// Quick crystal swapping sound
AUDIO_STEPS(swapSound) = {
    AUDIO_STEP(1400, 800, 30),
    AUDIO_STEP(800, 1600, 30)
};

// Crystal landing with a little bounce
AUDIO_STEPS(dropSound) = {
    AUDIO_STEP(700, 250, 30),
    AUDIO_STEP(250, 120, 35),
    AUDIO_STEP(300, 150, 25)
};

// Resonance beam activation
AUDIO_STEPS(beamSound) = {
    AUDIO_STEP(320, 180, 20),
    AUDIO_STEP(180, 100, 40),
    AUDIO_STEP(100,  70, 30)
};

// RED - Punchy energy burst
AUDIO_STEPS(powerRed) = {
    AUDIO_STEP(523, 1047, 25),
    AUDIO_STEP(1047, 784, 25),
    AUDIO_STEP(784, 523, 30)
};

// BLUE - Water droplet
AUDIO_STEPS(powerBlue) = {
    AUDIO_STEP(587, 1175, 30),
    AUDIO_STEP(1175, 1760, 25),
    AUDIO_STEP(1760, 1175, 25)
};

// GREEN - Playful double chirp
AUDIO_STEPS(powerGreen) = {
    AUDIO_STEP(659, 988, 25),
    AUDIO_STEP(659, 988, 25),
    AUDIO_STEP(988, 1319, 30)
};

// YELLOW - Bright crystal chime
AUDIO_STEPS(powerYellow) = {
    AUDIO_STEP(784, 0, 25),
    AUDIO_STEP(1175, 0, 25),
    AUDIO_STEP(1568, 0, 35)
};

// PURPLE - Mystical resonance
AUDIO_STEPS(powerPurple) = {
    AUDIO_STEP(880, 1760, 25),
    AUDIO_STEP(1760, 1320, 20),
    AUDIO_STEP(1320, 1760, 20),
    AUDIO_STEP(1760, 880, 35)
};

AUDIO_STEPS(destroySound) = {
    AUDIO_STEP(2400, 1200, 20),
    AUDIO_STEP(3200, 1600, 15),
    AUDIO_STEP(1800, 600, 25),
    AUDIO_STEP(2600, 900, 15),
    AUDIO_STEP(1200, 400, 25),
    AUDIO_STEP(1600, 500, 15),
    AUDIO_STEP(800, 200, 30),
    AUDIO_STEP(400, 100, 35)
};

AUDIO_STEPS(gameOverSound) = {
    AUDIO_STEP(784, 0, 140),  // G5
    AUDIO_STEP(622, 0, 140),  // Eb5
    AUDIO_STEP(523, 0, 180),  // C5
    AUDIO_STEP(587, 0, 140),  // D5
    AUDIO_STEP(494, 0, 140),  // B4
    AUDIO_STEP(392, 0, 220),  // G4
    AUDIO_STEP(415, 0, 180),  // Ab4
    AUDIO_STEP(392, 0, 180),  // G4
    AUDIO_STEP(311, 0, 220),  // Eb4
    AUDIO_STEP(262, 0, 500)   // C4
};

const audio::Effect sounds[] = {
    AUDIO_EFFECT(swapSound, 2 | audio::GLIDE),
    AUDIO_EFFECT(dropSound, 3 | audio::GLIDE),
    AUDIO_EFFECT(beamSound, 0 | audio::GLIDE | audio::SOFT),
    AUDIO_EFFECT(powerRed, 1 | audio::GLIDE | audio::SOFT),
    AUDIO_EFFECT(powerBlue, 1 | audio::GLIDE | audio::SOFT),
    AUDIO_EFFECT(powerGreen, 1 | audio::GLIDE | audio::SOFT),
    AUDIO_EFFECT(powerYellow, 1 | audio::SOFT),
    AUDIO_EFFECT(powerPurple, 1 | audio::GLIDE | audio::SOFT),
    AUDIO_EFFECT(destroySound, 4),
    AUDIO_EFFECT(gameOverSound, 5)
};

#endif

