#ifndef I2S_DRIVER_H
#define I2S_DRIVER_H

#include "driver/i2s_std.h"
#include "driver/i2s_common.h"
#include "driver/i2s_types_legacy.h"
#include "driver/gpio.h"
#include "globals.h"

#define I2S_PORT (I2S_NUM_0)
#define I2S_SAMPLE_RATE (SAMPLE_RATE)
#define I2S_BITS_PER_SAMPLE (I2S_DATA_BIT_WIDTH_16BIT)
#define I2S_CHANNEL_FORMAT (I2S_CHANNEL_FMT_ONLY_RIGHT)

#define I2S_PIN_BCK (GPIO_NUM_2)
#define I2S_PIN_WS (GPIO_NUM_3)
#define I2S_PIN_DOUT (GPIO_NUM_4)
#define I2S_PIN_DIN (I2S_GPIO_UNUSED)
#define I2S_PIN_MCK (I2S_GPIO_UNUSED)

#define AUDIO_DRIVER_TASK_PRIORITY 10

typedef struct
{
    i2s_chan_config_t channelConfig;
    i2s_chan_handle_t channel;
    i2s_std_config_t stdConfig;
} AudioDriver;

AudioDriver *AudioDriverInit();
void AudioDriverDestroy(AudioDriver *audioDriver);
void AudioDriverProcessBuffer(AudioDriver *audioDriver, SAMPLE_T *src);
void AudioDriverTask(void *param);

#endif