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
    for (int sampleIdx = 0; sampleIdx < BUFFER_SIZE; ++sampleIdx)
    {
        for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
        {
            Voice *currentVoice = &(mixer->voiceTable->voices[voiceIdx]);
            if (currentVoice->isActive)
            {
                int16_t sample = VoiceGetNewSample(currentVoice, mixer->voiceTable->refWave);
                outBuff[sampleIdx] += sample;
            }
        }
    }
}
