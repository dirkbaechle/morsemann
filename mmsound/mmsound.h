#ifndef MMSOUND_H
#define MMSOUND_H

#include <string>

/** defines for the different sound systems */
#define MMSL_NONE       0
#define MMSL_ALSA       1
#define MMSL_PORTAUDIO  2
#define MMSL_PULSEAUDIO 3

extern bool mmslInitSoundSystem(int system, const std::string &device="default");
extern int mmslGetSoundSystem();
extern void mmslPrepareSoundStream();
extern void mmslEnforcePlayStateForStream();
extern void mmslDrainSoundStream();
extern void mmslCloseSoundSystem();

extern bool mmslSoundSystemAvailable(int system);

extern void mmslSetBpm(unsigned int bpm);
extern void mmslUpdateDotLengthForBpm(double unitsPerCharacter);
extern unsigned int mmslGetBpm();
extern void mmslSetSpeedMode(unsigned int speedMode);
extern unsigned int mmslGetSpeedMode();
extern void mmslSetDelayFactor(unsigned int factor);
extern unsigned int mmslGetDelayFactor();
extern void mmslSetSmoothening(unsigned int smoothen);
extern unsigned int mmslGetSmoothening();
extern void mmslSetFrequency(unsigned int frequency);
extern unsigned int mmslGetFrequency();


extern void mmslPlayPause(unsigned long int duration);
extern void mmslPlayPauseWord();
extern void mmslPlayErrorTone();
extern void mmslMorseWord(const std::string &msg);

#endif
