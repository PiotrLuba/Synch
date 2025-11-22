#ifndef MIXER_H
#define MIXER_H

#include <stdint.h>
#include "voice.h"

#define MIXER_TASK_PRIORITY 10

typedef struct
{
    VoiceTable *voiceTable;
} Mixer;

Mixer *MixerInit();
void MixerDestroy(Mixer *mixer);
void MixerGetOutputBuffer(Mixer *mixer, SAMPLE_T *outBuff);
void MixerTask(void *param);

#endif