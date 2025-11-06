#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "esp_log.h"
#include "esp_partition.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "globals.h"
#include "voice.h"

const char *TAG = "SYNTH";

void audio_mixer_task()
{
    bool isRunning = true;
    int16_t *refSine = heap_caps_malloc(NUM_SAMPLES * sizeof(int16_t), MALLOC_CAP_8BIT);
    RefSineInit(refSine);
    VoiceTable *voiceTable = heap_caps_calloc(1, sizeof(VoiceTable), MALLOC_CAP_8BIT);
    for (int voiceIdx = 0; voiceIdx < VOICE_MAX_VOICES; ++voiceIdx)
        VoiceInit(&(voiceTable->voices[voiceIdx]), voiceIdx);

    voiceTable->voices[0].freq = 10;
    voiceTable->voices[1].freq = 20;
    voiceTable->voices[0].isActive = true;
    voiceTable->voices[1].isActive = true;
    while (isRunning)
    {
        VoiceTableGenerateAllActiveVoices(voiceTable, refSine);
    }
}

void app_main(void)
{
    vTaskDelay(pdMS_TO_TICKS(5000));
    xTaskCreate(audio_mixer_task, "audio_mixer", 4096, NULL, configMAX_PRIORITIES - 1, NULL);
}
