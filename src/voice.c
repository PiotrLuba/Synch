#include "voice.h"
#include "esp_partition.h"
#include "esp_log.h"
#include "freertos/task.h"

int16_t *VoiceTableInitRefSine()
{
    int16_t *refSine = heap_caps_calloc(NUM_SAMPLES, sizeof(int16_t), MALLOC_CAP_8BIT);
    if (refSine == NULL)
    {
        ESP_LOGE(TAG, "Could not allocate space for ref sine!");
        return NULL;
    }
    const esp_partition_t *sine48kPartition = esp_partition_find_first(
        ESP_PARTITION_TYPE_DATA,
        ESP_PARTITION_SUBTYPE_ANY,
        "sine48k");
    if (!sine48kPartition)
    {
        ESP_LOGE(TAG, "Sinewave partition not found!");
        return NULL;
    }
    esp_partition_read(sine48kPartition, 0, refSine, NUM_SAMPLES * sizeof(int16_t));
    return refSine;
}

void VoiceGetNewBuffer(Voice *voice, int16_t *refSine, int16_t *outBuff)
{
    for (int i = 0; i < BUFFER_SIZE; ++i)
    {
        outBuff[i] = refSine[voice->phase] / (voice->scaleFactor);
#ifdef DEBUG_VOICES
        ESP_LOGI(TAG, "Voice[%d][%d][%d]: %d", voice->id, i, voice->phase, outBuff[i]);
        vTaskDelay(pdMS_TO_TICKS(10));
#endif
        voice->phase += voice->freq;
        if (voice->phase >= SAMPLE_RATE)
            voice->phase -= SAMPLE_RATE;
    }
}

VoiceTable *VoiceTableInitTable()
{
    VoiceTable *voiceTable = heap_caps_calloc(1, sizeof(VoiceTable), MALLOC_CAP_8BIT);
    if (voiceTable == NULL)
    {
        ESP_LOGE(TAG, "Could not allocate space for init table!");
        return NULL;
    }
    for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
    {
        voiceTable->voices[voiceIdx].id = voiceIdx;
        voiceTable->voices[voiceIdx].scaleFactor = 1;
    }
    voiceTable->refSine = VoiceTableInitRefSine();
    if (voiceTable->refSine == NULL)
    {
        ESP_LOGE(TAG, "Error when allocating space for ref sine!");
        return NULL;
    }
    return voiceTable;
}

void VoiceTableDestroy(VoiceTable *voiceTable)
{
    if (voiceTable != NULL)
    {
        free(voiceTable->refSine);
        free(voiceTable);
    }
}
