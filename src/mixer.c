#include <string.h>
#include "mixer.h"
#include "globals.h"
#include "esp_log.h"

Mixer *MixerInit()
{
    Mixer *mixer = heap_caps_calloc(1, sizeof(Mixer), MALLOC_CAP_8BIT);
    mixer->voiceTable = VoiceTableInitTable();
    return mixer;
}

void MixerDestroy(Mixer *mixer)
{
    if (mixer == NULL)
        return;
    VoiceTableDestroy(mixer->voiceTable);
    free(mixer);
}

void MixerGetOutputBuffer(Mixer *mixer, SAMPLE_T *outBuff)
{
    for (int sampleIdx = 0; sampleIdx < BUFFER_SIZE; ++sampleIdx)
    {
        for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
        {
            Voice *currentVoice = &(mixer->voiceTable->voices[voiceIdx]);
            if (currentVoice->isActive)
            {
                SAMPLE_T sample = VoiceGetNewSample(currentVoice, mixer->voiceTable->refWave);
                outBuff[sampleIdx] += sample;
            }
        }
    }
}

void MixerTask(void *param)
{
    QueueHandle_t audioQueue = (QueueHandle_t)param;
    Mixer *mixer = MixerInit();
    SAMPLE_T outBuff[BUFFER_SIZE];
    VoiceTableAddFrequency(mixer->voiceTable, 10);
    VoiceTableAddFrequency(mixer->voiceTable, 20);
    while (true)
    {
        memset(outBuff, 0, BUFFER_BYTE_SIZE);
        MixerGetOutputBuffer(mixer, outBuff);
        xQueueSend(audioQueue, outBuff, portMAX_DELAY);
        vTaskDelay(1);
    }
    MixerDestroy(mixer);
    vTaskDelete(NULL);
}
