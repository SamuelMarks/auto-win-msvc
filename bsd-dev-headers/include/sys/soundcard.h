/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/soundcard.h> */
#ifndef SYS_SOUNDCARD_H
#define SYS_SOUNDCARD_H

/**
 * @file soundcard.h
 * @brief OSS/FreeBSD audio and MIDI device ioctl definitions
 * (<sys/soundcard.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/soundcard.h>`).
 */

/* clang-format off */
#include <sys/ioccom.h>
#include <sys/ioctl.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro AFMT_QUERY. */
#define AFMT_QUERY 0x00000000
/** @brief Macro AFMT_MU_LAW. */
#define AFMT_MU_LAW 0x00000001
/** @brief Macro AFMT_A_LAW. */
#define AFMT_A_LAW 0x00000002
/** @brief Macro AFMT_IMA_ADPCM. */
#define AFMT_IMA_ADPCM 0x00000004
/** @brief Macro AFMT_U8. */
#define AFMT_U8 0x00000008
/** @brief Macro AFMT_S16_LE. */
#define AFMT_S16_LE 0x00000010
/** @brief Macro AFMT_S16_BE. */
#define AFMT_S16_BE 0x00000020
/** @brief Macro AFMT_S8. */
#define AFMT_S8 0x00000040
/** @brief Macro AFMT_U16_LE. */
#define AFMT_U16_LE 0x00000080
/** @brief Macro AFMT_U16_BE. */
#define AFMT_U16_BE 0x00000100
/** @brief Macro AFMT_MPEG. */
#define AFMT_MPEG 0x00000200
/** @brief Macro AFMT_AC3. */
#define AFMT_AC3 0x00000400
/** @brief Macro AFMT_S32_LE. */
#define AFMT_S32_LE 0x00001000
/** @brief Macro AFMT_S32_BE. */
#define AFMT_S32_BE 0x00002000
/** @brief Macro AFMT_S24_LE. */
#define AFMT_S24_LE 0x00010000
/** @brief Macro AFMT_S24_BE. */
#define AFMT_S24_BE 0x00020000
/** @brief Macro AFMT_F32_LE. */
#define AFMT_F32_LE 0x00100000
/** @brief Macro AFMT_F32_BE. */
#define AFMT_F32_BE 0x00200000
/** @brief Macro AFMT_S16_NE. */
#define AFMT_S16_NE AFMT_S16_LE
/** @brief Macro AFMT_F32_NE. */
#define AFMT_F32_NE AFMT_F32_LE
/** @brief Macro AFMT_FLOAT. */
#define AFMT_FLOAT AFMT_F32_NE

/** @brief Macro SNDCTL_DSP_RESET. */
#define SNDCTL_DSP_RESET _IO('P', 0)
/** @brief Macro SNDCTL_DSP_SYNC. */
#define SNDCTL_DSP_SYNC _IO('P', 1)
/** @brief Macro SNDCTL_DSP_SPEED. */
#define SNDCTL_DSP_SPEED _IOWR('P', 2, int)
/** @brief Macro SNDCTL_DSP_STEREO. */
#define SNDCTL_DSP_STEREO _IOWR('P', 3, int)
/** @brief Macro SNDCTL_DSP_GETBLKSIZE. */
#define SNDCTL_DSP_GETBLKSIZE _IOWR('P', 4, int)
/** @brief Macro SNDCTL_DSP_SETFMT. */
#define SNDCTL_DSP_SETFMT _IOWR('P', 5, int)
/** @brief Macro SNDCTL_DSP_CHANNELS. */
#define SNDCTL_DSP_CHANNELS _IOWR('P', 6, int)
/** @brief Macro SOUND_PCM_WRITE_CHANNELS. */
#define SOUND_PCM_WRITE_CHANNELS _IOWR('P', 6, int)
/** @brief Macro SOUND_PCM_WRITE_FILTER. */
#define SOUND_PCM_WRITE_FILTER _IOWR('P', 7, int)
/** @brief Macro SNDCTL_DSP_POST. */
#define SNDCTL_DSP_POST _IO('P', 8)
/** @brief Macro SNDCTL_DSP_SUBDIVIDE. */
#define SNDCTL_DSP_SUBDIVIDE _IOWR('P', 9, int)
/** @brief Macro SNDCTL_DSP_SETFRAGMENT. */
#define SNDCTL_DSP_SETFRAGMENT _IOWR('P', 10, int)
/** @brief Macro SNDCTL_DSP_GETFMTS. */
#define SNDCTL_DSP_GETFMTS _IOR('P', 11, int)
/** @brief Macro SNDCTL_DSP_GETODELAY. */
#define SNDCTL_DSP_GETODELAY _IOR('P', 23, int)
/** @brief Macro SOUND_PCM_WRITE_BITS. */
#define SOUND_PCM_WRITE_BITS SNDCTL_DSP_SETFMT
/** @brief Macro SOUND_PCM_WRITE_RATE. */
#define SOUND_PCM_WRITE_RATE SNDCTL_DSP_SPEED

/* MIDI controller numbers */
/** @brief Macro CTL_BANK_SELECT. */
#define CTL_BANK_SELECT 0x00
/** @brief Macro CTL_MODWHEEL. */
#define CTL_MODWHEEL 0x01
/** @brief Macro CTL_BREATH. */
#define CTL_BREATH 0x02
/** @brief Macro CTL_FOOT. */
#define CTL_FOOT 0x04
/** @brief Macro CTL_PORTAMENTO_TIME. */
#define CTL_PORTAMENTO_TIME 0x05
/** @brief Macro CTL_DATA_ENTRY. */
#define CTL_DATA_ENTRY 0x06
/** @brief Macro CTL_MAIN_VOLUME. */
#define CTL_MAIN_VOLUME 0x07
/** @brief Macro CTL_BALANCE. */
#define CTL_BALANCE 0x08
/** @brief Macro CTL_PAN. */
#define CTL_PAN 0x0a
/** @brief Macro CTL_EXPRESSION. */
#define CTL_EXPRESSION 0x0b
/** @brief Macro CTL_GENERAL_PURPOSE1. */
#define CTL_GENERAL_PURPOSE1 0x10
/** @brief Macro CTL_GENERAL_PURPOSE2. */
#define CTL_GENERAL_PURPOSE2 0x11
/** @brief Macro CTL_GENERAL_PURPOSE3. */
#define CTL_GENERAL_PURPOSE3 0x12
/** @brief Macro CTL_GENERAL_PURPOSE4. */
#define CTL_GENERAL_PURPOSE4 0x13
/** @brief Macro CTL_DAMPER_PEDAL. */
#define CTL_DAMPER_PEDAL 0x40
/** @brief Macro CTL_SUSTAIN. */
#define CTL_SUSTAIN CTL_DAMPER_PEDAL
/** @brief Macro CTL_HOLD. */
#define CTL_HOLD CTL_DAMPER_PEDAL
/** @brief Macro CTL_PORTAMENTO. */
#define CTL_PORTAMENTO 0x41
/** @brief Macro CTL_SOSTENUTO. */
#define CTL_SOSTENUTO 0x42
/** @brief Macro CTL_SOFT_PEDAL. */
#define CTL_SOFT_PEDAL 0x43
/** @brief Macro CTL_HOLD2. */
#define CTL_HOLD2 0x45
/** @brief Macro CTL_GENERAL_PURPOSE5. */
#define CTL_GENERAL_PURPOSE5 0x50
/** @brief Macro CTL_GENERAL_PURPOSE6. */
#define CTL_GENERAL_PURPOSE6 0x51
/** @brief Macro CTL_GENERAL_PURPOSE7. */
#define CTL_GENERAL_PURPOSE7 0x52
/** @brief Macro CTL_GENERAL_PURPOSE8. */
#define CTL_GENERAL_PURPOSE8 0x53
/** @brief Macro CTL_EXT_EFF_DEPTH. */
#define CTL_EXT_EFF_DEPTH 0x5b
/** @brief Macro CTL_TREMOLO_DEPTH. */
#define CTL_TREMOLO_DEPTH 0x5c
/** @brief Macro CTL_CHORUS_DEPTH. */
#define CTL_CHORUS_DEPTH 0x5d
/** @brief Macro CTL_DETUNE_DEPTH. */
#define CTL_DETUNE_DEPTH 0x5e
/** @brief Macro CTL_CELESTE_DEPTH. */
#define CTL_CELESTE_DEPTH CTL_DETUNE_DEPTH
/** @brief Macro CTL_PHASER_DEPTH. */
#define CTL_PHASER_DEPTH 0x5f
/** @brief Macro CTL_DATA_INCREMENT. */
#define CTL_DATA_INCREMENT 0x60
/** @brief Macro CTL_DATA_DECREMENT. */
#define CTL_DATA_DECREMENT 0x61
/** @brief Macro CTL_NONREG_PARM_NUM_LSB. */
#define CTL_NONREG_PARM_NUM_LSB 0x62
/** @brief Macro CTL_NONREG_PARM_NUM_MSB. */
#define CTL_NONREG_PARM_NUM_MSB 0x63
/** @brief Macro CTL_REGIST_PARM_NUM_LSB. */
#define CTL_REGIST_PARM_NUM_LSB 0x64
/** @brief Macro CTL_REGIST_PARM_NUM_MSB. */
#define CTL_REGIST_PARM_NUM_MSB 0x65

/** @brief Macro MIDI_NOTEOFF. */
#define MIDI_NOTEOFF 0x80
/** @brief Macro MIDI_NOTEON. */
#define MIDI_NOTEON 0x90
/** @brief Macro MIDI_KEY_PRESSURE. */
#define MIDI_KEY_PRESSURE 0xA0
/** @brief Macro MIDI_CTL_CHANGE. */
#define MIDI_CTL_CHANGE 0xB0
/** @brief Macro MIDI_PGM_CHANGE. */
#define MIDI_PGM_CHANGE 0xC0
/** @brief Macro MIDI_CHN_PRESSURE. */
#define MIDI_CHN_PRESSURE 0xD0
/** @brief Macro MIDI_PITCH_BEND. */
#define MIDI_PITCH_BEND 0xE0
/** @brief Macro MIDI_SYSTEM_PREFIX. */
#define MIDI_SYSTEM_PREFIX 0xF0

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_SOUNDCARD_H */
