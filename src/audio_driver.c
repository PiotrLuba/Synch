#include <string.h>
#include "audio_driver.h"
#include "freertos/FreeRTOS.h"
#include "esp_system.h"
#include "esp_log.h"

AudioDriver *AudioDriverInit()
{
    AudioDriver *driver = heap_caps_calloc(1, sizeof(AudioDriver), MALLOC_CAP_8BIT);
    i2s_chan_config_t channelConfig = I2S_CHANNEL_DEFAULT_CONFIG(I2S_PORT, I2S_ROLE_MASTER);
    channelConfig.dma_desc_num = 4;
    channelConfig.dma_frame_num = BUFFER_SIZE;
    channelConfig.auto_clear = true;

    i2s_std_config_t stdConfig = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(I2S_SAMPLE_RATE),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_BITS_PER_SAMPLE, I2S_CHANNEL_FORMAT),
        .gpio_cfg = {
            .mclk = I2S_PIN_MCK,
            .bclk = I2S_PIN_BCK,
            .ws = I2S_PIN_WS,
            .dout = I2S_PIN_DOUT,
            .din = I2S_PIN_DIN,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };

    driver->channelConfig = channelConfig;
    driver->stdConfig = stdConfig;

    ESP_ERROR_CHECK(i2s_new_channel(&driver->channelConfig, &driver->channel, NULL));
    ESP_ERROR_CHECK(i2s_channel_init_std_mode(driver->channel, &driver->stdConfig));
    ESP_ERROR_CHECK(i2s_channel_enable(driver->channel));
    ESP_LOGI(TAG, "I2S channel 0 initialized in standard mode.");

    return driver;
}

void AudioDriverDestroy(AudioDriver *audioDriver)
{
    ESP_ERROR_CHECK(i2s_channel_disable(audioDriver->channel));
    ESP_ERROR_CHECK(i2s_del_channel(audioDriver->channel));
    free(audioDriver);
}

void AudioDriverProcessBuffer(AudioDriver *audioDriver, SAMPLE_T *src)
{
    size_t bytes_written = 0;
    esp_err_t ret = i2s_channel_write(audioDriver->channel, src, BUFFER_BYTE_SIZE, &bytes_written, portMAX_DELAY);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "I2S write error: %s", esp_err_to_name(ret));
    }
    else if (bytes_written < BUFFER_SIZE)
    {
        ESP_LOGW(TAG, "I2S write underrun: wrote %d of %d bytes", bytes_written, BUFFER_SIZE);
    }
#ifdef DEBUG_AUDIO_DRIVER
    else
    {
        ESP_LOGI(TAG, "I2S write success: wrote %d bytes", bytes_written);
    }
#endif
}

void AudioDriverTask(void *param)
{
    QueueHandle_t audioQueue = (QueueHandle_t)param;
    AudioDriver *audioDriver = AudioDriverInit();
    SAMPLE_T inBuff[BUFFER_SIZE];
    while (true)
    {
        memset(inBuff, 0, BUFFER_BYTE_SIZE);
        xQueueReceive(audioQueue, inBuff, portMAX_DELAY);
        AudioDriverProcessBuffer(audioDriver, inBuff);
    }
    AudioDriverDestroy(audioDriver);
    vTaskDelete(NULL);
}