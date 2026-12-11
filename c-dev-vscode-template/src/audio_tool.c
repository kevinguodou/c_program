#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <stdio.h>
#include <string.h>

void record_data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    ma_encoder* pEncoder = (ma_encoder*)pDevice->pUserData;
    if (pEncoder != NULL) {
        ma_encoder_write_pcm_frames(pEncoder, pInput, frameCount, NULL);
    }
    (void)pOutput;
}

void record_file(const char* filepath) {
    ma_encoder_config encoderConfig = ma_encoder_config_init(ma_encoding_format_wav, ma_format_f32, 2, 44100);
    ma_encoder encoder;
    if (ma_encoder_init_file(filepath, &encoderConfig, &encoder) != MA_SUCCESS) {
        printf("Failed to initialize encoder for %s\n", filepath);
        return;
    }

    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_capture);
    deviceConfig.capture.format   = encoder.config.format;
    deviceConfig.capture.channels = encoder.config.channels;
    deviceConfig.sampleRate       = encoder.config.sampleRate;
    deviceConfig.dataCallback     = record_data_callback;
    deviceConfig.pUserData        = &encoder;

    ma_device device;
    if (ma_device_init(NULL, &deviceConfig, &device) != MA_SUCCESS) {
        printf("Failed to open capture device.\n");
        ma_encoder_uninit(&encoder);
        return;
    }

    ma_device_start(&device);
    printf(">> Recording to %s... Press Enter to stop.\n", filepath);
    getchar();

    ma_device_uninit(&device);
    ma_encoder_uninit(&encoder);
    printf(">> Recording saved to %s\n", filepath);
}

void play_data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    ma_decoder* pDecoder = (ma_decoder*)pDevice->pUserData;
    if (pDecoder == NULL) return;
    
    ma_uint64 framesRead = 0;
    ma_decoder_read_pcm_frames(pDecoder, pOutput, frameCount, &framesRead);
    
    if (framesRead < frameCount) {
        ma_uint32 framesRemaining = frameCount - (ma_uint32)framesRead;
        ma_uint32 bytesToZero = framesRemaining * pDevice->playback.channels * ma_get_bytes_per_sample(pDevice->playback.format);
        
        void* pTail = (ma_uint8*)pOutput + (framesRead * pDevice->playback.channels * ma_get_bytes_per_sample(pDevice->playback.format));
        memset(pTail, 0, bytesToZero);
    }
    
    (void)pInput;
}

void play_file(const char* filepath) {
    ma_decoder decoder;
    if (ma_decoder_init_file(filepath, NULL, &decoder) != MA_SUCCESS) {
        printf("Could not load file: %s\n", filepath);
        return;
    }

    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format  = decoder.outputFormat;
    deviceConfig.playback.channels = decoder.outputChannels;
    deviceConfig.sampleRate       = decoder.outputSampleRate;
    deviceConfig.dataCallback     = play_data_callback;
    deviceConfig.pUserData        = &decoder;

    ma_device device;
    if (ma_device_init(NULL, &deviceConfig, &device) != MA_SUCCESS) {
        printf("Failed to open playback device.\n");
        ma_decoder_uninit(&decoder);
        return;
    }

    ma_device_start(&device);
    printf(">> Playing %s... Press Enter to stop.\n", filepath);
    getchar();

    ma_device_uninit(&device);
    ma_decoder_uninit(&decoder);
    printf(">> Stopped playing.\n");
}

int main(int argc, char** argv) {
    if (argc < 3) {
        printf("Usage:\n");
        printf("  %s record <filename.wav>\n", argv[0]);
        printf("  %s play <filename.wav>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "record") == 0) {
        record_file(argv[2]);
    } else if (strcmp(argv[1], "play") == 0) {
        play_file(argv[2]);
    } else {
        printf("Unknown command: %s\n", argv[1]);
        return 1;
    }

    return 0;
}