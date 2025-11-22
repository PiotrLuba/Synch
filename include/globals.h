#ifndef GLOBALS_H
#define GLOBALS_H

#define DEBUG_AUDIO_DRIVER

#define TASK_STACK_DEPTH 4096
#define SAMPLE_RATE 48000
#define BUFFER_SIZE 480
#define SAMPLE_T int16_t
#define AUDIO_BYTES_PER_SAMPLE sizeof(SAMPLE_T) // 16 bit mono
#define BUFFER_BYTE_SIZE (AUDIO_BYTES_PER_SAMPLE * BUFFER_SIZE)
#define BUFFER_COUNT 3
extern const char *TAG;

#endif