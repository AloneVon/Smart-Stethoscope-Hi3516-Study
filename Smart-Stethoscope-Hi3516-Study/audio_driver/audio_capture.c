/*
 * audio_capture.c
 * 基于 Linux ALSA (Advanced Linux Sound Architecture) 的音频采集实现
 */
#include <stdio.h>
#include <stdlib.h>
#include <alsa/asoundlib.h>

// 音频参数配置：16kHz 采样率, 单声道, 16bit 量化
#define SAMPLE_RATE 16000
#define CHANNELS 1
#define SAMPLE_FMT SND_PCM_FORMAT_S16_LE

int main() {
    int rc;
    snd_pcm_t *handle;
    snd_pcm_hw_params_t *params;
    unsigned int val = SAMPLE_RATE;
    int dir;
    snd_pcm_uframes_t frames = 32;
    char *buffer;
    int size;

    // 1. 打开 PCM 设备 (录音模式)
    rc = snd_pcm_open(&handle, "default", SND_PCM_STREAM_CAPTURE, 0);
    if (rc < 0) {
        fprintf(stderr, "unable to open pcm device: %s\n", snd_strerror(rc));
        exit(1);
    }

    // 2. 分配硬件参数对象
    snd_pcm_hw_params_alloca(&params);
    snd_pcm_hw_params_any(handle, params);

    // 3. 设置参数 (交错模式, 16位小端, 通道数, 采样率)
    snd_pcm_hw_params_set_access(handle, params, SND_PCM_ACCESS_RW_INTERLEAVED);
    snd_pcm_hw_params_set_format(handle, params, SAMPLE_FMT);
    snd_pcm_hw_params_set_channels(handle, params, CHANNELS);
    snd_pcm_hw_params_set_rate_near(handle, params, &val, &dir);

    // 4. 将参数写入驱动
    rc = snd_pcm_hw_params(handle, params);
    if (rc < 0) {
        fprintf(stderr, "unable to set hw parameters: %s\n", snd_strerror(rc));
        exit(1);
    }

    // 5. 开始循环采集
    snd_pcm_hw_params_get_period_size(params, &frames, &dir);
    size = frames * 2; // 2 bytes/sample, 1 channel
    buffer = (char *) malloc(size);

    printf("Start recording... (Press Ctrl+C to stop)\n");
    while (1) {
        rc = snd_pcm_readi(handle, buffer, frames);
        if (rc == -EPIPE) {
            /* EPIPE means overrun */
            fprintf(stderr, "overrun occurred\n");
            snd_pcm_prepare(handle);
        } else if (rc < 0) {
            fprintf(stderr, "error from read: %s\n", snd_strerror(rc));
        } else if (rc != (int)frames) {
            fprintf(stderr, "short read, read %d frames\n", rc);
        }
        
        // TODO: 将 buffer 中的 PCM 数据送入 MFCC 提取模块或通过 Socket 发送
    }

    snd_pcm_drain(handle);
    snd_pcm_close(handle);
    free(buffer);
    return 0;
}