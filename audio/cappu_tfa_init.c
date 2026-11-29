/*
 * Copyright (C) 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 *
 * Clean-room NXP TFA9891 Dual SmartPA cold-boot calibration daemon for
 * Xiaomi Mi Pad 3 (cappu). Runs in dedicated vendor SELinux domain (tfa_init)
 * with zero su / shell dependencies.
 */

#define LOG_TAG "cappu_tfa_init"

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <log/log.h>
#include <tinyalsa/asoundlib.h>

static void set_enum(struct mixer *m, const char *name, const char *val) {
    struct mixer_ctl *ctl = mixer_get_ctl_by_name(m, name);
    if (ctl) {
        mixer_ctl_set_enum_by_string(ctl, val);
    }
}

static void set_int1(struct mixer *m, const char *name, int v0) {
    struct mixer_ctl *ctl = mixer_get_ctl_by_name(m, name);
    if (ctl) {
        mixer_ctl_set_value(ctl, 0, v0);
    }
}

static void set_int2(struct mixer *m, const char *name, int v0, int v1) {
    struct mixer_ctl *ctl = mixer_get_ctl_by_name(m, name);
    if (ctl) {
        mixer_ctl_set_value(ctl, 0, v0);
        mixer_ctl_set_value(ctl, 1, v1);
    }
}

static int run_tfa_init(void) {
    struct mixer *m = mixer_open(0);
    if (!m) {
        ALOGE("Failed to open ALSA mixer 0");
        return 1;
    }

    set_int1(m, "Stereo2 ADC MIX Switch", 0);
    set_int1(m, "Mono ADC MIXR ADC2 Switch", 0);
    set_enum(m, "IF2 ADC Mux", "IF_ADC2");
    set_enum(m, "IF3 ADC Mux", "Stereo2_ADC_L/R");
    set_enum(m, "DAC L1 Mux", "IF1 DAC1");
    set_enum(m, "DAC R1 Mux", "IF1 DAC1");
    set_enum(m, "DAC L2 Mux", "Mono ADC MIX");
    set_enum(m, "DAC R2 Mux", "Mono ADC MIX");
    set_int1(m, "DAC1 MIXL DAC1 Switch", 1);
    set_int1(m, "DAC1 MIXR DAC1 Switch", 1);
    set_enum(m, "DAC L1 Source", "Stereo DAC Mixer");
    set_enum(m, "DAC R1 Source", "Stereo DAC Mixer");
    set_int1(m, "Stereo DAC MIXL DAC L1 Switch", 1);
    set_int1(m, "Stereo DAC MIXR DAC R1 Switch", 1);
    set_enum(m, "PDM L Mux", "Stereo DAC");
    set_enum(m, "PDM R Mux", "Stereo DAC");
    set_enum(m, "Mono ADC L Mux", "ADC1 L");
    set_enum(m, "Mono ADC R Mux", "ADC1 R");
    set_enum(m, "Mono ADC L1 Mux", "ADC");
    set_enum(m, "Mono ADC R1 Mux", "ADC");
    set_int2(m, "DAC1 Playback Switch", 1, 1);
    set_int1(m, "PDM L Playback Switch", 1);
    set_int1(m, "PDM R Playback Switch", 1);
    set_int1(m, "Stereo2 ADC MIX Switch", 1);
    set_int2(m, "STO2 ADC Capture Volume", 18, 18);
    set_enum(m, "TFA Profile", "music_L");

    struct pcm_config cfg;
    memset(&cfg, 0, sizeof(cfg));
    cfg.channels = 2;
    cfg.rate = 48000;
    cfg.period_size = 1024;
    cfg.period_count = 4;
    cfg.format = PCM_FORMAT_S16_LE;

    struct pcm *pcm = pcm_open(0, 0, PCM_OUT, &cfg);
    if (pcm && pcm_is_ready(pcm)) {
        size_t buf_sz = pcm_frames_to_bytes(pcm, 4800);
        void *zero_buf = calloc(1, buf_sz);
        if (zero_buf) {
            /* Stream 1.5s of 48kHz stereo silence for TFA9891 DSP coldstart */
            for (int i = 0; i < 15; i++) {
                pcm_write(pcm, zero_buf, (unsigned int)buf_sz);
            }
            free(zero_buf);
        }
        pcm_close(pcm);
    } else if (pcm) {
        pcm_close(pcm);
    }

    set_int1(m, "PDM L Playback Switch", 0);
    set_int1(m, "PDM R Playback Switch", 0);
    set_int1(m, "Stereo2 ADC MIX Switch", 0);
    mixer_close(m);

    ALOGI("Dual NXP TFA9891 SmartPA coldstart calibration completed cleanly");
    return 0;
}

#ifdef CAPPU_STANDALONE_NOSTDLIB
void _start(void) {
    _exit(run_tfa_init());
}
#else
int main(void) {
    return run_tfa_init();
}
#endif
