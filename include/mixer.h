#ifndef MIXER_H
#define MIXER_H

#include <stdint.h>
#include "voice.h"

void MixerGetOutputBuffer(VoiceTable *voiceTable, int16_t *outBuff);
// int MixerAddFrequency(); // Will return Voice ID allocated for that frequency
// void MixerRemoveFrequency(int id) // Will need Voice ID allocated for that frequency

#endif