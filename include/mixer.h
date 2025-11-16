#ifndef MIXER_H
#define MIXER_H

#include <stdint.h>
#include "voice.h"

typedef struct
{
    VoiceTable *voiceTable;
} Mixer;

Mixer *MixerInitMixer();
void MixerDestroyMixer(Mixer *mixer);
void MixerGetOutputBuffer(Mixer *mixer, int16_t *outBuff);

#endif