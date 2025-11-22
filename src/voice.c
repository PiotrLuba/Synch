#include "voice.h"
#include "esp_partition.h"
#include "esp_log.h"
#include "freertos/task.h"
#include "globals.h"

SAMPLE_T *VoiceTableInitRefSine()
{
    SAMPLE_T *refSine = heap_caps_calloc(TABLE_SIZE, sizeof(SAMPLE_T), MALLOC_CAP_8BIT);
    if (refSine == NULL)
    {
        ESP_LOGE(TAG, "Could not allocate space for ref sine!");
        return NULL;
    }
    const esp_partition_t *sinePartition = esp_partition_find_first(
        ESP_PARTITION_TYPE_DATA,
        ESP_PARTITION_SUBTYPE_ANY,
        "sine");
    if (!sinePartition)
    {
        ESP_LOGE(TAG, "Sinewave partition not found!");
        return NULL;
    }
    esp_partition_read(sinePartition, 0, refSine, TABLE_SIZE * sizeof(SAMPLE_T));
    return refSine;
}

SAMPLE_T VoiceGetNewSample(Voice *voice, SAMPLE_T *refWave)
{
    voice->phaseAcc += voice->phaseInc;
    if (voice->phaseAcc >= TABLE_SIZE)
        voice->phaseAcc -= TABLE_SIZE;
    int index = (int)voice->phaseAcc;
    float fraction = voice->phaseAcc - index;
    SAMPLE_T sample = (SAMPLE_T)((refWave[index] * (1 - fraction) + refWave[(index + 1) % TABLE_SIZE] * fraction) / voice->scaleFactor);
    return sample;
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
        voiceTable->voices[voiceIdx].scaleFactor = 1.0F;
        voiceTable->voices[voiceIdx].phaseAcc = 0.0F;
        voiceTable->voices[voiceIdx].phaseInc = 0.0F;
        voiceTable->voices[voiceIdx].waveType = SINE;
        voiceTable->voices[voiceIdx].isActive = false;
    }
    voiceTable->refWave = VoiceTableInitRefSine();
    if (voiceTable->refWave == NULL)
    {
        ESP_LOGE(TAG, "Error when allocating space for ref sine!");
        return NULL;
    }
    voiceTable->numofActiveVoices = 0;
    return voiceTable;
}

void VoiceTableDestroy(VoiceTable *voiceTable)
{
    if (voiceTable != NULL)
    {
        free(voiceTable->refWave);
        free(voiceTable);
    }
}

void VoiceTableUpdateScaleFactor(VoiceTable *voiceTable)
{
    for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
    {
        Voice *currentVoice = &(voiceTable->voices[voiceIdx]);
        if (currentVoice->isActive)
        {
            currentVoice->scaleFactor = (float)voiceTable->numofActiveVoices;
        }
    }
}

void VoiceTableAddFrequency(VoiceTable *voiceTable, float frequency)
{
    for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
    {
        Voice *currentVoice = &(voiceTable->voices[voiceIdx]);
        if (!currentVoice->isActive)
        {
            currentVoice->freq = frequency;
            currentVoice->phaseAcc = 0.0F;
            currentVoice->phaseInc = frequency * TABLE_SIZE / (float)SAMPLE_RATE;
            currentVoice->isActive = true;
            voiceTable->numofActiveVoices++;
            VoiceTableUpdateScaleFactor(voiceTable);
            return;
        }
    }
    ESP_LOGE(TAG, "Could not allocate frequency: ran out of inactive voices!");
}

void VoiceTableRemoveFrequency(VoiceTable *voiceTable, float frequency)
{
    for (int voiceIdx = 0; voiceIdx < MAX_VOICES; ++voiceIdx)
    {
        Voice *currentVoice = &(voiceTable->voices[voiceIdx]);
        if (currentVoice->isActive && currentVoice->freq == frequency)
        {
            currentVoice->isActive = false;
            currentVoice->freq = 0;
            voiceTable->numofActiveVoices--;
            VoiceTableUpdateScaleFactor(voiceTable);
            return;
        }
    }
    ESP_LOGE(TAG, "Could find an active voice with freqency == %f", frequency);
}
