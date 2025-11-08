#include "mixer.h"
#include "globals.h"
#include "esp_log.h"

Mixer *MixerInitMixer()
{
    Mixer *mixer = heap_caps_calloc(1, sizeof(Mixer), MALLOC_CAP_8BIT);
    mixer->voiceTable = VoiceTableInitTable();
    return mixer;
}

void MixerDestroyMixer(Mixer *mixer)
{
    if (mixer == NULL)
        return;
    VoiceTableDestroy(mixer->voiceTable);
    free(mixer);
}

void MixerGetOutputBuffer(Mixer *mixer, int16_t *outBuff)
{
    int numOfActiveVoices = 0;
    int16_t *voiceBuff = heap_caps_calloc(BUFFER_SIZE, sizeof(int16_t), MALLOC_CAP_8BIT);
    for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
    {
        Voice *currentVoice = &(mixer->voiceTable->voices[voiceIdx]);
        if (currentVoice->isActive)
        {
            ++numOfActiveVoices;
        }
    }
    for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
    {
        Voice *currentVoice = &(mixer->voiceTable->voices[voiceIdx]);
        if (currentVoice->isActive)
        {
            currentVoice->scaleFactor = numOfActiveVoices;
            VoiceGetNewBuffer(currentVoice, mixer->voiceTable->refWave, voiceBuff);
            for (int index = 0; index < BUFFER_SIZE; ++index)
            {
                outBuff[index] += voiceBuff[index];
            }
        }
    }
    free(voiceBuff);
}

void MixerAddFrequency(Mixer *mixer, int frequency)
{
    for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
    {
        Voice *currentVoice = &(mixer->voiceTable->voices[voiceIdx]);
        if (!currentVoice->isActive)
        {
            currentVoice->freq = frequency;
            currentVoice->isActive = true;
            return;
        }
    }
    ESP_LOGE(TAG, "Could not allocate frequency: ran out of inactive voices!");
}

void MixerRemoveFrequency(Mixer *mixer, int frequency)
{
    for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
    {
        Voice *currentVoice = &(mixer->voiceTable->voices[voiceIdx]);
        if (currentVoice->isActive && currentVoice->freq == frequency)
        {
            currentVoice->isActive = false;
            currentVoice->freq = 0;
            return;
        }
    }
    ESP_LOGE(TAG, "Could find an active voice with freqency == %d", frequency);
}