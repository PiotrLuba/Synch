#ifndef VOICE_H
#define VOICE_H

#include <stdint.h>
#include "globals.h"
#include "freertos/FreeRTOS.h"

#define TABLE_SIZE 4096
#define MAX_VOICES 5

typedef enum
{
    SINE,
    TRIANGLE,
    SQUARE,
    SAWTOOTH
} WAVE_TYPE;

typedef struct
{
    int id;
    bool isActive;
    float freq;
    float phaseAcc;
    float phaseInc;
    float scaleFactor;
    WAVE_TYPE waveType;
} Voice;

typedef struct
{
    Voice voices[MAX_VOICES];
    int numofActiveVoices;
    SAMPLE_T *refWave;
} VoiceTable;

// Voice
SAMPLE_T VoiceGetNewSample(Voice *voice, SAMPLE_T *refWave);

// VoiceTable
SAMPLE_T *VoiceTableInitRefSine();
VoiceTable *VoiceTableInitTable();
void VoiceTableDestroy(VoiceTable *voiceTable);
void VoiceTableUpdateScaleFactor(VoiceTable *voiceTable);
void VoiceTableAddFrequency(VoiceTable *voiceTable, float frequency);
void VoiceTableRemoveFrequency(VoiceTable *voiceTable, float frequency);

#endif