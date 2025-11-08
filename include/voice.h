#ifndef VOICE_H
#define VOICE_H

#include <stdint.h>
#include "globals.h"
#include "freertos/FreeRTOS.h"

#define SAMPLE_RATE 48000
#define NUM_SAMPLES 48000
#define MAX_VOICES 5
#define BUFFER_SIZE 480

typedef struct
{
    int id;
    bool isActive;
    int freq;
    int phase;
    int16_t scaleFactor;
} Voice;

typedef struct
{
    Voice voices[MAX_VOICES];
    int16_t *refSine;
} VoiceTable;

void VoiceGetNewBuffer(Voice *voice, int16_t *refSine, int16_t *outBuff);
int16_t *VoiceTableInitRefSine();
VoiceTable *VoiceTableInitTable();
void VoiceTableDestroy(VoiceTable *voiceTable);
#endif