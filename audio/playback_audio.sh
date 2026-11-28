#!/system/bin/sh
# Clean-room NXP TFA9891 dual SmartPA (I2C-9 0x34 & 0x37) cold-boot calibration script
# for Xiaomi Mi Pad 3 (cappu) on LineageOS 17.1.
# Kernel snd_soc_tfa98xx performs full tfa98xx.cnt DSP & speaker impedance calibration
# automatically once 48kHz I2S clocks and RT5659 PDM speaker routing are active.

WAV_FILE="/system/etc/silence_short.wav"

chmod 0666 /dev/i2c-9 2>/dev/null

tinymix "Stereo2 ADC MIX Switch" 0
tinymix "Mono ADC MIXR ADC2 Switch" 0
tinymix "IF2 ADC Mux" "IF_ADC2"
tinymix "IF3 ADC Mux" "Stereo2_ADC_L/R"
tinymix "DAC L1 Mux" "IF1 DAC1"
tinymix "DAC R1 Mux" "IF1 DAC1"
tinymix "DAC L2 Mux" "Mono ADC MIX"
tinymix "DAC R2 Mux" "Mono ADC MIX"
tinymix "DAC1 MIXL DAC1 Switch" 1
tinymix "DAC1 MIXR DAC1 Switch" 1
tinymix "DAC L1 Source" "Stereo DAC Mixer"
tinymix "DAC R1 Source" "Stereo DAC Mixer"
tinymix "Stereo DAC MIXL DAC L1 Switch" 1
tinymix "Stereo DAC MIXR DAC R1 Switch" 1
tinymix "PDM L Mux" "Stereo DAC"
tinymix "PDM R Mux" "Stereo DAC"
tinymix "Mono ADC L Mux" "ADC1 L"
tinymix "Mono ADC R Mux" "ADC1 R"
tinymix "Mono ADC L1 Mux" "ADC"
tinymix "Mono ADC R1 Mux" "ADC"
tinymix "DAC1 Playback Switch" 1 1
tinymix "PDM L Playback Switch" 1
tinymix "PDM R Playback Switch" 1
tinymix "Stereo2 ADC MIX Switch" 1
tinymix "STO2 ADC Capture Volume" 18 18
tinymix "TFA Profile" "music_L"

# Play 2x 1s silent 48kHz WAV so kernel snd_soc_tfa98xx completes 0.7s coldstart calibration cleanly
tinyplay "" >/dev/null 2>&1
tinyplay "" >/dev/null 2>&1

tinymix "PDM L Playback Switch" 0
tinymix "PDM R Playback Switch" 0
tinymix "Stereo2 ADC MIX Switch" 0
setprop vendor.cappu.tfa_inited 1
exit 0
