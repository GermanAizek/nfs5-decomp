#ifndef NFS5_AUDIO_H
#define NFS5_AUDIO_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    AUDIO_UI_HOVER = 0,
    AUDIO_UI_CLICK,
    AUDIO_UI_CONFIRM,
    AUDIO_UI_BACK,
    AUDIO_UI_TAB,
    AUDIO_UI_RACE_START,
    AUDIO_UI_ERROR
} AudioUIEvent;

int  Audio_Init(void);
void Audio_Shutdown(void);
void Audio_PlayTone(float freq_hz, float duration_sec);
void Audio_PlayEngineSound(float rpm_factor);

void Audio_SetVolumes(int music_pct, int sfx_pct, int engine_pct, int speech_pct, int ambient_pct);
void Audio_SetQuality(int quality_level, int enable_3d);

void Audio_PlayUISound(int ui_event);
void Audio_PlayBankSample(const char *bank_tag, int slot_index, float volume, float pan, float pitch_mul);
void Audio_PlaySpeech(const char *clip_name);
void Audio_PlayCollision(float impact, float pan);
void Audio_PlayGearShift(int gear);

void Audio_UpdateEngine(int active, float rpm, float throttle, float speed_kmh, float redline_rpm);
void Audio_UpdateSurface(int active, float speed_kmh, float lateral_slip, float offroad_factor);
void Audio_UpdateWorldAmbient(int active, float cam_x, float cam_y, float cam_z);

void Audio_SetMusicControl(int playing, int track_index);
int  Audio_GetMusicTrack(void);
int  Audio_IsMusicPlaying(void);
float Audio_GetMusicElapsedSec(void);
int  Audio_GetLoadedBankStats(int *out_ui, int *out_coll, int *out_sdx, int *out_eng, int *out_speech, int *out_ambient);

#ifdef __cplusplus
}
#endif

#endif /* NFS5_AUDIO_H */
