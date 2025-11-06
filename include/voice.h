#ifndef VOICE_H
#define VOICE_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "esp_log.h"
#include "esp_partition.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"

#include "globals.h"

typedef struct
{
    int id;
    bool isActive;
    bool isValid;
    int freq;
    int phase;
    int16_t amplitude;
    int16_t *buffer;
} Voice;

typedef struct
{
    Voice voices[VOICE_MAX_VOICES];
} VoiceTable;

void RefSineInit(int16_t *refSine);
void VoiceInit(Voice *voice, int id);
void VoiceDestroy(Voice *voice);
void VoiceGenerateBuffer(Voice *voice, int16_t *refSine);
void VoiceTableGenerateAllActiveVoices(VoiceTable *voiceTable, int16_t *refSine);

#endif