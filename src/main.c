#include "freertos/FreeRTOS.h"

#include "mixer.h"
#include "audio_driver.h"
#include "globals.h"

const char *TAG = "SYNTH";

void app_main(void)
{
    vTaskDelay(pdMS_TO_TICKS(5000));
    QueueHandle_t audioQueue = xQueueCreate(BUFFER_COUNT, BUFFER_BYTE_SIZE);
    xTaskCreate(AudioDriverTask, "AudioDriver", TASK_STACK_DEPTH, audioQueue, MIXER_TASK_PRIORITY, NULL);
    xTaskCreate(MixerTask, "Mixer", TASK_STACK_DEPTH, audioQueue, AUDIO_DRIVER_TASK_PRIORITY, NULL);
}
