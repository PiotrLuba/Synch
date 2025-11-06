#include "voice.h"

void VoiceInit(Voice *voice, int id)
{
    voice->id = id;
    voice->freq = 0;
    voice->amplitude = 0;
    voice->phase = 0;
    voice->isActive = false;
    voice->buffer = heap_caps_calloc(VOICE_BUFFER_SIZE, sizeof(int16_t), MALLOC_CAP_8BIT);
    voice->isValid = (voice->buffer != NULL);
}

void VoiceDestroy(Voice *voice)
{
    voice->freq = 0;
    voice->amplitude = 0;
    voice->phase = 0;
    voice->isActive = false;
    if (voice->isValid)
        free(voice->buffer);
}

void VoiceGenerateBuffer(Voice *voice, int16_t *refSine)
{
    for (int i = 0; i < VOICE_BUFFER_SIZE; ++i)
    {
        voice->buffer[i] = refSine[voice->phase];
#ifdef DEBUG
        ESP_LOGI(TAG, "Voice[%d][%d][%d]: %d", voice->id, i, voice->phase, voice->buffer[i]);
#endif
        voice->phase += voice->freq;
        if (voice->phase >= SAMPLE_RATE)
            voice->phase -= SAMPLE_RATE;
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void RefSineInit(int16_t *refSine)
{
    const esp_partition_t *sine48kPartition = esp_partition_find_first(
        ESP_PARTITION_TYPE_DATA,
        ESP_PARTITION_SUBTYPE_ANY,
        "sine48k");

    if (!sine48kPartition)
    {
        ESP_LOGE(TAG, "Sinewave partition not found!");
    }
    esp_partition_read(sine48kPartition, 0, refSine, NUM_SAMPLES * sizeof(int16_t));
}

void VoiceTableGenerateAllActiveVoices(VoiceTable *voiceTable, int16_t *refSine)
{
    for (int voiceIdx = 0; voiceIdx < VOICE_MAX_VOICES; ++voiceIdx)
    {
        Voice *currentVoice = &(voiceTable->voices[voiceIdx]);
        if (currentVoice->isActive)
            VoiceGenerateBuffer(currentVoice, refSine);
    }
}