#ifndef VOICE_H
#define VOICE_H

#include <stdint.h>
#include "globals.h"
#include "freertos/FreeRTOS.h"

#define SAMPLE_RATE 48000
#define NUM_SAMPLES 48000
#define TABLE_SIZE 4096
#define MAX_VOICES 5
#define BUFFER_SIZE 480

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
    int16_t *refWave;
} VoiceTable;

// Voice
int16_t VoiceGetNewSample(Voice *voice, int16_t *refWave);

// VoiceTable
int16_t *VoiceTableInitRefSine();
VoiceTable *VoiceTableInitTable();
void VoiceTableDestroy(VoiceTable *voiceTable);
void VoiceTableUpdateScaleFactor(VoiceTable *voiceTable);
void VoiceTableAddFrequency(VoiceTable *voiceTable, float frequency);
void VoiceTableRemoveFrequency(VoiceTable *voiceTable, float frequency);

#endif