#include "mixer.h"
#include "globals.h"

void MixerGetOutputBuffer(VoiceTable *voiceTable, int16_t *outBuff)
{
    int numOfActiveVoices = 0;
    int16_t *voiceBuff = heap_caps_calloc(BUFFER_SIZE, sizeof(int16_t), MALLOC_CAP_8BIT);
    for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
    {
        Voice *currentVoice = &(voiceTable->voices[voiceIdx]);
        if (currentVoice->isActive)
        {
            ++numOfActiveVoices;
        }
    }
    for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
    {
        Voice *currentVoice = &(voiceTable->voices[voiceIdx]);
        if (currentVoice->isActive)
        {
            currentVoice->scaleFactor = numOfActiveVoices;
            VoiceGetNewBuffer(currentVoice, voiceTable->refSine, voiceBuff);
            for (int index = 0; index < BUFFER_SIZE; ++index)
            {
                outBuff[index] += voiceBuff[index];
            }
        }
    }
    free(voiceBuff);
}