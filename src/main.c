#include "freertos/FreeRTOS.h"
#include "globals.h"
#include "mixer.h"
#include "esp_log.h"
#include <string.h>

const char *TAG = "SYNTH";

void audio_mixer_task()
{
    Mixer *mixer = MixerInitMixer();
    int16_t *outBuff = heap_caps_calloc(BUFFER_SIZE, sizeof(int16_t), MALLOC_CAP_8BIT);
    VoiceTableAddFrequency(mixer->voiceTable, 10);
    VoiceTableAddFrequency(mixer->voiceTable, 20);
    // VoiceTableAddFrequency(mixer->voiceTable, 30);
    // VoiceTableAddFrequency(mixer->voiceTable, 40);
    // VoiceTableAddFrequency(mixer->voiceTable, 50);
    // VoiceTableAddFrequency(mixer->voiceTable, 60);
    // VoiceTableRemoveFrequency(mixer->voiceTable, 19);
    // VoiceTableRemoveFrequency(mixer->voiceTable, 10);
    // VoiceTableAddFrequency(mixer->voiceTable, 60);

    int i = 0;
    while (i < 10)
    {
        memset(outBuff, 0, BUFFER_SIZE * sizeof(int16_t));
        MixerGetOutputBuffer(mixer, outBuff);
#ifdef DEBUG_MIXER
        for (int index = 0; index < BUFFER_SIZE; ++index)
        {
            ESP_LOGI(TAG, "Mixer[%d]: %d", index, outBuff[index]);
            vTaskDelay(pdMS_TO_TICKS(10));
        }
#endif
        ++i;
    }
    MixerDestroyMixer(mixer);
    vTaskDelete(NULL);
}

void app_main(void)
{
    vTaskDelay(pdMS_TO_TICKS(5000));
    xTaskCreate(audio_mixer_task, "audio_mixer", 4096, NULL, configMAX_PRIORITIES - 1, NULL);
}
