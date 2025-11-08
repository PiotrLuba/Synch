#include "freertos/FreeRTOS.h"
#include "globals.h"
#include "mixer.h"
#include "esp_log.h"
#include <string.h>

const char *TAG = "SYNTH";

void audio_mixer_task()
{
    VoiceTable *vt = VoiceTableInitTable();
    int16_t *outBuff = heap_caps_calloc(BUFFER_SIZE, sizeof(int16_t), MALLOC_CAP_8BIT);
    vt->voices[0].isActive = true;
    vt->voices[1].isActive = true;
    vt->voices[2].isActive = true;
    // vt->voices[3].isActive = true;
    // vt->voices[4].isActive = true;
    vt->voices[0].freq = 10;
    vt->voices[1].freq = 20;
    vt->voices[2].freq = 30;
    // vt->voices[3].freq = 40;
    // vt->voices[4].freq = 50;

    while (true)
    {
        memset(outBuff, 0, BUFFER_SIZE * sizeof(int16_t));
        MixerGetOutputBuffer(vt, outBuff);
#ifdef DEBUG_MIXER
        for (int index = 0; index < BUFFER_SIZE; ++index)
        {
            ESP_LOGI(TAG, "Mixer[%d]: %d", index, outBuff[index]);
            vTaskDelay(pdMS_TO_TICKS(10));
        }
#endif
    }
    vTaskDelete(NULL);
}

void app_main(void)
{
    vTaskDelay(pdMS_TO_TICKS(5000));
    xTaskCreate(audio_mixer_task, "audio_mixer", 4096, NULL, configMAX_PRIORITIES - 1, NULL);
}
