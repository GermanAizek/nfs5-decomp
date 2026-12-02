#include "audio.h"
#include "vfs.h"

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef _WIN32
#include <SDL2/SDL.h>
#endif

#define AUDIO_SAMPLE_RATE 44100
#define MAX_BANK_SAMPLES  128
#define MAX_VOICES        16
#define MAX_SPEECH_CLIPS  96
#define MAX_AMBIENT_CLIPS 24
#define MAX_AMBIENT_NODES 64

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct {
    int      valid;
    int      sample_rate;
    int      num_samples;
    int      loop_start;
    int      loop_end;
    int      base_note;
    int16_t *pcm;
} DecodedSample;

typedef struct {
    char          name[48];
    DecodedSample sample;
} NamedSample;

typedef struct {
    float x, y, z;
    float max_dist;
    float vol;
    int   track_id;
    int   clip_idx;
} AmbientNode;

typedef struct {
    int            active;
    const DecodedSample *sample;
    double         pos;
    double         step;
    float          gain_l;
    float          gain_r;
    int            loop;
    int            category; /* 0=sfx, 1=speech, 2=ambient */
} MixerVoice;

static DecodedSample g_ui_bank[MAX_BANK_SAMPLES];
static DecodedSample g_coll_bank[MAX_BANK_SAMPLES];
static DecodedSample g_sdx_bank[MAX_BANK_SAMPLES];
static DecodedSample g_eng_bank[MAX_BANK_SAMPLES];
static NamedSample   g_speech_clips[MAX_SPEECH_CLIPS];
static int           g_speech_count = 0;

static int           g_amb_ids[MAX_AMBIENT_CLIPS];
static DecodedSample g_amb_clips[MAX_AMBIENT_CLIPS];
static int           g_amb_clip_count = 0;
static AmbientNode   g_amb_nodes[MAX_AMBIENT_NODES];
static int           g_amb_node_count = 0;

static int g_ui_count = 0;
static int g_coll_count = 0;
static int g_sdx_count = 0;
static int g_eng_count = 0;

static int   g_initialized = 0;
static float g_vol_music   = 1.0f;
static float g_vol_sfx     = 1.0f;
static float g_vol_engine  = 1.0f;
static float g_vol_speech  = 1.0f;
static float g_vol_ambient = 1.0f;
static int   g_quality     = 2;
static int   g_enable_3d   = 1;

static MixerVoice g_voices[MAX_VOICES];

/* Continuous engine 2-layer crossfading synth + real bank playback */
static int    g_eng_active = 0;
static float  g_eng_rpm = 950.0f;
static float  g_eng_redline = 6800.0f;
static float  g_eng_throttle = 0.0f;
static double g_eng_pos[2] = {0.0, 0.0};
static int    g_eng_slot[2] = {-1, -1};
static float  g_eng_weight[2] = {0.0f, 0.0f};
static double g_eng_step[2] = {0.36, 0.36};

/* Continuous tire/surface loop state (from sdXa16.bnk) */
static int    g_surf_active = 0;
static float  g_surf_skid_gain = 0.0f;
static float  g_surf_road_gain = 0.0f;
static double g_surf_skid_pos = 0.0;
static double g_surf_road_pos = 0.0;
static double g_surf_skid_step = 0.3628;
static double g_surf_road_step = 0.3628;

/* Spatial world ambient active node blend */
static int    g_world_amb_active = 0;
static int    g_world_amb_clip = -1;
static float  g_world_amb_gain_l = 0.0f;
static float  g_world_amb_gain_r = 0.0f;
static double g_world_amb_pos = 0.0;

/* Tone generator (backwards compatible with Audio_PlayTone) */
static float g_tone_phase = 0.0f;
static float g_tone_freq = 0.0f;
static float g_tone_timer = 0.0f;

/* CD player / music ambient theme state */
static int   g_music_playing = 0;
static int   g_music_track = 0;
static float g_music_elapsed = 0.0f;
static double g_music_phase = 0.0;

static unsigned int g_rng_state = 0x13572468u;
static int audio_rand_range(int lo, int hi)
{
    if (hi <= lo) return lo;
    g_rng_state = g_rng_state * 1664525u + 1013904223u;
    return lo + (int)((g_rng_state >> 16) % (unsigned int)(hi - lo + 1));
}

#ifndef _WIN32
static SDL_AudioDeviceID g_audio_dev = 0;
#endif

static uint32_t read_be_var(const uint8_t *p, int nbytes)
{
    uint32_t v = 0;
    for (int i = 0; i < nbytes; ++i) {
        v = (v << 8) | p[i];
    }
    return v;
}

static uint16_t read_u16_le(const uint8_t *p)
{
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static uint32_t read_u32_le(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static int32_t read_i32_le(const uint8_t *p)
{
    return (int32_t)read_u32_le(p);
}

static uint32_t read_u32_be(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static int16_t clamp_i16(int32_t v)
{
    if (v > 32767) return 32767;
    if (v < -32768) return -32768;
    return (int16_t)v;
}

/* EA-XA 4-bit ADPCM mono decoder: 15 bytes per 28 samples */
static int decode_ea_xa_mono(const uint8_t *src, size_t avail, int16_t *dst, int num_samples)
{
    static const int c1_tbl[4] = { 0, 240, 460, 392 };
    static const int c2_tbl[4] = { 0,   0, -208, -220 };
    int h1 = 0, h2 = 0;
    int out_idx = 0;
    size_t pos = 0;

    while (out_idx < num_samples && pos < avail) {
        uint8_t hdr = src[pos++];
        int ci = (hdr >> 4) & 3;
        int sh = hdr & 0x0F;
        int scale_shift = (sh <= 12) ? (12 - sh) : 0;
        int c1 = c1_tbl[ci];
        int c2 = c2_tbl[ci];

        for (int b = 0; b < 14 && pos < avail && out_idx < num_samples; ++b, ++pos) {
            uint8_t byte_val = src[pos];
            int nibs[2];
            nibs[0] = (byte_val >> 4) & 0x0F;
            nibs[1] = byte_val & 0x0F;
            for (int n = 0; n < 2 && out_idx < num_samples; ++n) {
                int s = (nibs[n] >= 8) ? (nibs[n] - 16) : nibs[n];
                int32_t pred = (h1 * c1 + h2 * c2 + 128) >> 8;
                int32_t val = pred + (int32_t)(s * (1 << scale_shift));
                int16_t cval = clamp_i16(val);
                h2 = h1;
                h1 = cval;
                dst[out_idx++] = cval;
            }
        }
    }
    return out_idx;
}

static void free_sample(DecodedSample *s)
{
    if (!s) return;
    if (s->pcm) {
        free(s->pcm);
        s->pcm = NULL;
    }
    memset(s, 0, sizeof(*s));
}

static int decode_pt_sample(const uint8_t *bank_data, size_t bank_size, size_t pt_off, DecodedSample *out)
{
    if (!bank_data || pt_off + 8 > bank_size || memcmp(bank_data + pt_off, "PT\0\0", 4) != 0) {
        return 0;
    }

    int ch = 1;
    int num_samples = 0;
    int rate = 22050;
    int codec = -1;
    int loop_start = -1;
    int loop_end = -1;
    int base_note = 60;
    size_t data_off = 0;

    size_t p = pt_off + 4;
    while (p < bank_size) {
        uint8_t tag = bank_data[p++];
        if (tag == 0xFF) break;
        if (tag == 0xFD || tag == 0xFE || tag == 0xFC) continue;
        if (p >= bank_size) break;
        uint8_t len = bank_data[p++];
        if (len > 8 || p + len > bank_size) break;
        uint32_t val = read_be_var(bank_data + p, len);
        p += len;

        switch (tag) {
        case 0x80: ch = (int)val; break;
        case 0x85: num_samples = (int)val; break;
        case 0x84: rate = (int)val; break;
        case 0xA0: codec = (int)val; break;
        case 0x86: loop_start = (int)val; break;
        case 0x87: loop_end = (int)val; break;
        case 0x88: data_off = (size_t)val; break;
        case 0x07: base_note = (int)val; break;
        default: break;
        }
    }

    if (num_samples <= 0 || num_samples > 2000000 || data_off == 0 || data_off >= bank_size) {
        return 0;
    }
    if (rate < 4000 || rate > 96000) rate = 22050;
    if (ch < 1 || ch > 2) ch = 1;

    int16_t *pcm = (int16_t*)calloc((size_t)num_samples + 4, sizeof(int16_t));
    if (!pcm) return 0;

    size_t avail = bank_size - data_off;
    const uint8_t *payload = bank_data + data_off;

    if (codec == 9) {
        /* 8-bit signed PCM */
        int cnt = (int)(avail < (size_t)num_samples ? avail : (size_t)num_samples);
        for (int i = 0; i < cnt; ++i) {
            pcm[i] = (int16_t)((int8_t)payload[i]) * 256;
        }
        num_samples = cnt;
    } else if (codec == 8) {
        /* 16-bit signed LE PCM */
        int max_s = (int)(avail / 2u);
        int cnt = (max_s < num_samples) ? max_s : num_samples;
        for (int i = 0; i < cnt; ++i) {
            pcm[i] = (int16_t)read_u16_le(payload + i * 2);
        }
        num_samples = cnt;
    } else {
        /* EA-XA 4-bit ADPCM */
        int decoded = decode_ea_xa_mono(payload, avail, pcm, num_samples);
        if (decoded <= 0) {
            free(pcm);
            return 0;
        }
        num_samples = decoded;
    }

    if (loop_end > num_samples - 1) loop_end = num_samples - 1;
    if (loop_start < 0 || loop_end <= loop_start) {
        loop_start = -1;
        loop_end = -1;
    }

    out->valid = 1;
    out->sample_rate = rate;
    out->num_samples = num_samples;
    out->loop_start = loop_start;
    out->loop_end = loop_end;
    out->base_note = base_note;
    out->pcm = pcm;
    return 1;
}

static int load_bnk_memory(const uint8_t *buf, size_t sz, DecodedSample *bank, int max_slots)
{
    if (!buf || sz < 20 || memcmp(buf, "BNKl", 4) != 0) return 0;
    uint16_t count = read_u16_le(buf + 6);
    if ((int)count > max_slots) count = (uint16_t)max_slots;
    if (20u + (size_t)count * 4u > sz) return 0;

    int loaded = 0;
    for (int i = 0; i < (int)count; ++i) {
        int32_t rel = read_i32_le(buf + 20 + i * 4);
        if (rel <= 0) continue;
        size_t pt_off = (size_t)(20 + i * 4) + (size_t)rel;
        if (decode_pt_sample(buf, sz, pt_off, &bank[i])) {
            loaded++;
        }
    }
    return loaded;
}

static uint8_t* read_file_vfs_or_disk(const char *path, size_t *out_sz)
{
    size_t sz = 0;
    uint8_t *vfs_buf = (uint8_t*)VFS_ReadFile(path, &sz);
    if (vfs_buf && sz > 0) {
        uint8_t *copy = (uint8_t*)malloc(sz);
        if (copy) {
            memcpy(copy, vfs_buf, sz);
            VFS_FreeFile(vfs_buf);
            if (out_sz) *out_sz = sz;
            return copy;
        }
        VFS_FreeFile(vfs_buf);
    } else if (vfs_buf) {
        VFS_FreeFile(vfs_buf);
    }

    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long fsz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (fsz <= 0) {
        fclose(f);
        return NULL;
    }
    uint8_t *buf = (uint8_t*)malloc((size_t)fsz);
    if (!buf) {
        fclose(f);
        return NULL;
    }
    size_t rd = fread(buf, 1, (size_t)fsz, f);
    fclose(f);
    if (out_sz) *out_sz = rd;
    return buf;
}

static int load_bnk_file(const char *path, DecodedSample *bank, int max_slots)
{
    size_t sz = 0;
    uint8_t *buf = read_file_vfs_or_disk(path, &sz);
    if (!buf) return 0;
    int n = load_bnk_memory(buf, sz, bank, max_slots);
    free(buf);
    return n;
}

static int load_viv_first_bnk(const char *path, DecodedSample *bank, int max_slots)
{
    size_t sz = 0;
    uint8_t *buf = read_file_vfs_or_disk(path, &sz);
    if (!buf || sz < 16 || memcmp(buf, "BIGF", 4) != 0) {
        if (buf) free(buf);
        return 0;
    }
    uint32_t count = read_u32_be(buf + 8);
    size_t pos = 16;
    int loaded = 0;
    for (uint32_t i = 0; i < count && pos + 9 <= sz; ++i) {
        uint32_t eoff = read_u32_be(buf + pos);
        uint32_t esz  = read_u32_be(buf + pos + 4);
        pos += 8;
        const char *ename = (const char*)(buf + pos);
        while (pos < sz && buf[pos] != '\0') pos++;
        if (pos < sz) pos++;
        if (strstr(ename, ".bnk") != NULL && eoff + esz <= sz && esz >= 16) {
            loaded = load_bnk_memory(buf + eoff, esz, bank, max_slots);
            if (loaded > 0) break;
        }
    }
    free(buf);
    return loaded;
}

static int load_speech_viv(const char *path)
{
    size_t sz = 0;
    uint8_t *buf = read_file_vfs_or_disk(path, &sz);
    if (!buf || sz < 16 || memcmp(buf, "BIGF", 4) != 0) {
        if (buf) free(buf);
        return 0;
    }
    uint32_t count = read_u32_be(buf + 8);
    size_t pos = 16;
    for (uint32_t i = 0; i < count && pos + 9 <= sz && g_speech_count < MAX_SPEECH_CLIPS; ++i) {
        uint32_t eoff = read_u32_be(buf + pos);
        uint32_t esz  = read_u32_be(buf + pos + 4);
        pos += 8;
        const char *ename = (const char*)(buf + pos);
        while (pos < sz && buf[pos] != '\0') pos++;
        if (pos < sz) pos++;

        /* Load race countdown, lap records, and finish placements */
        if ((strncmp(ename, "sor-a-", 6) == 0 ||
             strncmp(ename, "place-", 6) == 0 ||
             strncmp(ename, "record-", 7) == 0 ||
             strcmp(ename, "pg-youlostrace.bnk") == 0 ||
             strcmp(ename, "pg-gotbesttime.bnk") == 0) &&
            eoff + esz <= sz && esz >= 16) {
            DecodedSample tmp[4];
            memset(tmp, 0, sizeof(tmp));
            if (load_bnk_memory(buf + eoff, esz, tmp, 4) > 0 && tmp[0].valid) {
                NamedSample *ns = &g_speech_clips[g_speech_count++];
                snprintf(ns->name, sizeof(ns->name), "%s", ename);
                ns->sample = tmp[0];
                for (int k = 1; k < 4; ++k) free_sample(&tmp[k]);
            }
        }
    }
    free(buf);
    return g_speech_count;
}

static void load_farmland_ambient_scn(void)
{
    size_t scn_sz = 0;
    uint8_t *scn = read_file_vfs_or_disk("GameData/Track/farmland_audio.scn", &scn_sz);
    if (!scn) return;

    char *text = (char*)malloc(scn_sz + 1);
    if (!text) {
        free(scn);
        return;
    }
    memcpy(text, scn, scn_sz);
    text[scn_sz] = '\0';
    free(scn);

    int needed_ids[MAX_AMBIENT_CLIPS];
    int needed_count = 0;

    const char *cur = text;
    while ((cur = strstr(cur, "AUDIO_ELEMENT")) != NULL && g_amb_node_count < MAX_AMBIENT_NODES) {
        const char *eol = strchr(cur, '\n');
        if (!eol) break;
        const char *line2 = eol + 1;
        const char *eol2 = strchr(line2, '\n');
        if (!eol2) break;
        const char *line3 = eol2 + 1;

        float ax = 0, ay = 0, az = 0;
        int dummy = 0, tid = 0;
        float dist1 = 100.0f, dist2 = 50.0f;
        int v1 = 60, v2 = 20;
        if (sscanf(line2, "%f %f %f", &ax, &ay, &az) == 3 &&
            sscanf(line3, "%d %d %f %f %d %d", &dummy, &tid, &dist1, &dist2, &v1, &v2) >= 5 &&
            tid > 0) {
            AmbientNode *nd = &g_amb_nodes[g_amb_node_count++];
            nd->x = ax;
            nd->y = ay;
            nd->z = az;
            nd->max_dist = (dist1 > 20.0f) ? dist1 : 80.0f;
            nd->vol = (float)(v1 > 100 ? 100 : (v1 < 15 ? 40 : v1)) / 100.0f;
            nd->track_id = tid;
            nd->clip_idx = -1;

            int exists = 0;
            for (int k = 0; k < needed_count; ++k) {
                if (needed_ids[k] == tid) { exists = 1; break; }
            }
            if (!exists && needed_count < MAX_AMBIENT_CLIPS) {
                needed_ids[needed_count++] = tid;
            }
        }
        cur = line3;
    }
    free(text);

    if (needed_count == 0) return;

    size_t viv_sz = 0;
    uint8_t *viv = read_file_vfs_or_disk("GameData/Sounds/track.viv", &viv_sz);
    if (!viv || viv_sz < 16 || memcmp(viv, "BIGF", 4) != 0) {
        if (viv) free(viv);
        return;
    }
    uint32_t count = read_u32_be(viv + 8);
    size_t pos = 16;
    for (uint32_t i = 0; i < count && pos + 9 <= viv_sz && g_amb_clip_count < MAX_AMBIENT_CLIPS; ++i) {
        uint32_t eoff = read_u32_be(viv + pos);
        uint32_t esz  = read_u32_be(viv + pos + 4);
        pos += 8;
        const char *ename = (const char*)(viv + pos);
        while (pos < viv_sz && viv[pos] != '\0') pos++;
        if (pos < viv_sz) pos++;

        /* Match _<id>.bnk in entry filename */
        const char *us = strrchr(ename, '_');
        if (!us) continue;
        int eid = atoi(us + 1);
        int match = 0;
        for (int k = 0; k < needed_count; ++k) {
            if (needed_ids[k] == eid) { match = 1; break; }
        }
        if (match && eoff + esz <= viv_sz && esz >= 16) {
            DecodedSample tmp[4];
            memset(tmp, 0, sizeof(tmp));
            if (load_bnk_memory(viv + eoff, esz, tmp, 4) > 0 && tmp[0].valid) {
                int cidx = g_amb_clip_count++;
                g_amb_ids[cidx] = eid;
                g_amb_clips[cidx] = tmp[0];
                if (g_amb_clips[cidx].loop_start < 0) {
                    g_amb_clips[cidx].loop_start = 0;
                    g_amb_clips[cidx].loop_end = g_amb_clips[cidx].num_samples - 1;
                }
                for (int k = 1; k < 4; ++k) free_sample(&tmp[k]);
            }
        }
    }
    free(viv);

    for (int n = 0; n < g_amb_node_count; ++n) {
        for (int c = 0; c < g_amb_clip_count; ++c) {
            if (g_amb_ids[c] == g_amb_nodes[n].track_id) {
                g_amb_nodes[n].clip_idx = c;
                break;
            }
        }
    }
}

static float sample_linear(const DecodedSample *s, double pos)
{
    if (!s || !s->valid || !s->pcm || s->num_samples <= 0) return 0.0f;
    int i0 = (int)pos;
    if (i0 < 0) i0 = 0;
    if (i0 >= s->num_samples) i0 = s->num_samples - 1;
    int i1 = (i0 + 1 < s->num_samples) ? (i0 + 1) : ((s->loop_start >= 0) ? s->loop_start : i0);
    float frac = (float)(pos - (double)i0);
    if (frac < 0.0f) frac = 0.0f;
    if (frac > 1.0f) frac = 1.0f;
    float a = (float)s->pcm[i0];
    float b = (float)s->pcm[i1];
    return (a + (b - a) * frac) / 32768.0f;
}

static double advance_loop_pos(const DecodedSample *s, double pos, double step, int *ended)
{
    pos += step;
    if (s->loop_start >= 0 && s->loop_end > s->loop_start) {
        double ls = (double)s->loop_start;
        double le = (double)s->loop_end;
        double span = le - ls;
        if (pos >= le && span > 1.0) {
            pos = ls + fmod(pos - ls, span);
        }
    } else if (pos >= (double)(s->num_samples - 1)) {
        if (ended) *ended = 1;
    }
    return pos;
}

#ifndef _WIN32
static void audio_callback(void *userdata, Uint8 *stream, int len)
{
    (void)userdata;
    int16_t *buf = (int16_t*)stream;
    int frames = len / (2 * (int)sizeof(int16_t));

    for (int i = 0; i < frames; ++i) {
        float mix_l = 0.0f;
        float mix_r = 0.0f;

        /* 1. One-shot & voice channels */
        for (int v = 0; v < MAX_VOICES; ++v) {
            MixerVoice *mv = &g_voices[v];
            if (!mv->active || !mv->sample || !mv->sample->valid) continue;
            float s = sample_linear(mv->sample, mv->pos);
            float cat_vol = (mv->category == 1) ? g_vol_speech : ((mv->category == 2) ? g_vol_ambient : g_vol_sfx);
            mix_l += s * mv->gain_l * cat_vol;
            mix_r += s * mv->gain_r * cat_vol;

            int ended = 0;
            mv->pos = advance_loop_pos(mv->sample, mv->pos, mv->step, &ended);
            if (ended) {
                mv->active = 0;
            }
        }

        /* 2. Porsche Flat-6 2-layer Engine Synth */
        if (g_eng_active && g_vol_engine > 0.005f) {
            float eng_gain = (0.38f + 0.34f * g_eng_throttle) * g_vol_engine;
            for (int k = 0; k < 2; ++k) {
                int sl = g_eng_slot[k];
                float w = g_eng_weight[k];
                if (sl >= 0 && sl < MAX_BANK_SAMPLES && w > 0.01f && g_eng_bank[sl].valid) {
                    float s = sample_linear(&g_eng_bank[sl], g_eng_pos[k]);
                    mix_l += s * eng_gain * w;
                    mix_r += s * eng_gain * w;
                    g_eng_pos[k] = advance_loop_pos(&g_eng_bank[sl], g_eng_pos[k], g_eng_step[k], NULL);
                }
            }
        }

        /* 3. Tire squeal & off-road gravel loops (from sdXa16.bnk) */
        if (g_surf_active && g_vol_sfx > 0.005f) {
            if (g_surf_skid_gain > 0.01f && g_sdx_bank[17].valid) {
                float sk = sample_linear(&g_sdx_bank[17], g_surf_skid_pos);
                mix_l += sk * g_surf_skid_gain * g_vol_sfx * 0.45f;
                mix_r += sk * g_surf_skid_gain * g_vol_sfx * 0.45f;
                g_surf_skid_pos = advance_loop_pos(&g_sdx_bank[17], g_surf_skid_pos, g_surf_skid_step, NULL);
            }
            if (g_surf_road_gain > 0.01f && g_sdx_bank[4].valid) {
                float rd = sample_linear(&g_sdx_bank[4], g_surf_road_pos);
                mix_l += rd * g_surf_road_gain * g_vol_sfx * 0.35f;
                mix_r += rd * g_surf_road_gain * g_vol_sfx * 0.35f;
                g_surf_road_pos = advance_loop_pos(&g_sdx_bank[4], g_surf_road_pos, g_surf_road_step, NULL);
            }
        }

        /* 4. Spatial 3D world ambient loop (Normandie birds/forest) */
        if (g_world_amb_active && g_world_amb_clip >= 0 && g_world_amb_clip < g_amb_clip_count && g_vol_ambient > 0.005f) {
            const DecodedSample *as = &g_amb_clips[g_world_amb_clip];
            float amb = sample_linear(as, g_world_amb_pos);
            mix_l += amb * g_world_amb_gain_l * g_vol_ambient * 0.45f;
            mix_r += amb * g_world_amb_gain_r * g_vol_ambient * 0.45f;
            g_world_amb_pos = advance_loop_pos(as, g_world_amb_pos, (double)as->sample_rate / AUDIO_SAMPLE_RATE, NULL);
        }

        /* 5. Options CD-Player ambient theme preview (subtle warm chord pulse when started) */
        if (g_music_playing && g_vol_music > 0.005f) {
            static const float s_track_roots[4] = { 110.0f, 130.81f, 146.83f, 98.0f };
            float f0 = s_track_roots[g_music_track & 3];
            float beat = 0.5f + 0.5f * sinf((float)g_music_phase * 2.0f);
            float pad = 0.35f * sinf((float)g_music_phase * f0) +
                        0.22f * sinf((float)g_music_phase * (f0 * 1.5f)) +
                        0.15f * beat * sinf((float)g_music_phase * (f0 * 2.0f));
            mix_l += pad * g_vol_music * 0.16f;
            mix_r += pad * g_vol_music * 0.16f;
            g_music_phase += (2.0 * M_PI) / AUDIO_SAMPLE_RATE;
            if (g_music_phase > 10000.0 * M_PI) g_music_phase -= 10000.0 * M_PI;
            g_music_elapsed += 1.0f / AUDIO_SAMPLE_RATE;
        }

        /* 6. Legacy Audio_PlayTone overlay */
        if (g_tone_timer > 0.0f && g_tone_freq > 0.0f) {
            float t = sinf(g_tone_phase) * 0.22f * g_vol_sfx;
            mix_l += t;
            mix_r += t;
            g_tone_phase += (2.0f * (float)M_PI * g_tone_freq) / AUDIO_SAMPLE_RATE;
            if (g_tone_phase > 2.0f * (float)M_PI) g_tone_phase -= 2.0f * (float)M_PI;
            g_tone_timer -= 1.0f / AUDIO_SAMPLE_RATE;
        }

        /* Soft saturation into 16-bit PCM */
        if (mix_l > 0.98f) mix_l = 0.98f;
        if (mix_l < -0.98f) mix_l = -0.98f;
        if (mix_r > 0.98f) mix_r = 0.98f;
        if (mix_r < -0.98f) mix_r = -0.98f;

        buf[i * 2]     = (int16_t)(mix_l * 28000.0f);
        buf[i * 2 + 1] = (int16_t)(mix_r * 28000.0f);
    }
}
#endif

static void load_all_sound_banks(void)
{
    g_ui_count = load_bnk_file("GameData/Sounds/fesfx.bnk", g_ui_bank, MAX_BANK_SAMPLES);
    if (g_ui_count == 0) {
        g_ui_count = load_bnk_file("GameData/Sounds/lilfesfx.bnk", g_ui_bank, MAX_BANK_SAMPLES);
    }
    g_coll_count = load_bnk_file("GameData/Sounds/SND_coll.bnk", g_coll_bank, MAX_BANK_SAMPLES);
    if (g_coll_count == 0) {
        g_coll_count = load_bnk_file("GameData/Sounds/LilSND_coll.bnk", g_coll_bank, MAX_BANK_SAMPLES);
    }
    g_sdx_count = load_bnk_file("GameData/Sounds/sdXa16.bnk", g_sdx_bank, MAX_BANK_SAMPLES);
    g_eng_count = load_viv_first_bnk("GameData/Sounds/sd3a16.viv", g_eng_bank, MAX_BANK_SAMPLES);
    if (g_eng_count == 0) {
        g_eng_count = load_viv_first_bnk("GameData/Sounds/sd3a.viv", g_eng_bank, MAX_BANK_SAMPLES);
    }
    load_speech_viv("GameData/Speech/zzzxeng.viv");
    load_farmland_ambient_scn();
}

int Audio_Init(void)
{
    if (g_initialized) return 1;

    memset(g_voices, 0, sizeof(g_voices));
    load_all_sound_banks();
    g_initialized = 1;

#ifndef _WIN32
    const char *no_audio = getenv("NFS5_NO_AUDIO");
    if (no_audio && strcmp(no_audio, "1") == 0) {
        return 1;
    }

    if (SDL_WasInit(SDL_INIT_AUDIO) == 0) {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
            return 1; /* Headless / no audio hardware: banks loaded for diagnostics */
        }
    }

    SDL_AudioSpec wanted, have;
    memset(&wanted, 0, sizeof(wanted));
    wanted.freq = AUDIO_SAMPLE_RATE;
    wanted.format = AUDIO_S16SYS;
    wanted.channels = 2;
    wanted.samples = 1024;
    wanted.callback = audio_callback;

    g_audio_dev = SDL_OpenAudioDevice(NULL, 0, &wanted, &have, 0);
    if (g_audio_dev != 0) {
        SDL_PauseAudioDevice(g_audio_dev, 0);
    }
#endif
    return 1;
}

void Audio_Shutdown(void)
{
#ifndef _WIN32
    if (g_audio_dev != 0) {
        SDL_CloseAudioDevice(g_audio_dev);
        g_audio_dev = 0;
    }
#endif
    for (int i = 0; i < MAX_BANK_SAMPLES; ++i) {
        free_sample(&g_ui_bank[i]);
        free_sample(&g_coll_bank[i]);
        free_sample(&g_sdx_bank[i]);
        free_sample(&g_eng_bank[i]);
    }
    for (int i = 0; i < g_speech_count; ++i) free_sample(&g_speech_clips[i].sample);
    for (int i = 0; i < g_amb_clip_count; ++i) free_sample(&g_amb_clips[i]);
    g_speech_count = 0;
    g_amb_clip_count = 0;
    g_amb_node_count = 0;
    g_ui_count = g_coll_count = g_sdx_count = g_eng_count = 0;
    g_eng_active = 0;
    g_surf_active = 0;
    g_world_amb_active = 0;
    g_music_playing = 0;
    g_initialized = 0;
}

static void lock_audio(void)
{
#ifndef _WIN32
    if (g_audio_dev != 0) SDL_LockAudioDevice(g_audio_dev);
#endif
}

static void unlock_audio(void)
{
#ifndef _WIN32
    if (g_audio_dev != 0) SDL_UnlockAudioDevice(g_audio_dev);
#endif
}

static void spawn_voice(const DecodedSample *s, float vol, float pan, float pitch_mul, int loop, int category)
{
    if (!g_initialized || !s || !s->valid || vol <= 0.005f) return;
    if (pan < -1.0f) pan = -1.0f;
    if (pan > 1.0f) pan = 1.0f;
    if (pitch_mul < 0.25f) pitch_mul = 0.25f;
    if (pitch_mul > 4.0f) pitch_mul = 4.0f;

    float gl = vol * (g_enable_3d ? (0.5f * (1.0f - 0.6f * pan)) : 0.75f);
    float gr = vol * (g_enable_3d ? (0.5f * (1.0f + 0.6f * pan)) : 0.75f);

    lock_audio();
    int pick = -1;
    for (int i = 0; i < MAX_VOICES; ++i) {
        if (!g_voices[i].active) {
            pick = i;
            break;
        }
    }
    if (pick < 0) pick = 0;

    g_voices[pick].active = 1;
    g_voices[pick].sample = s;
    g_voices[pick].pos = 0.0;
    g_voices[pick].step = ((double)s->sample_rate / AUDIO_SAMPLE_RATE) * (double)pitch_mul;
    g_voices[pick].gain_l = gl;
    g_voices[pick].gain_r = gr;
    g_voices[pick].loop = loop;
    g_voices[pick].category = category;
    unlock_audio();
}

void Audio_PlayTone(float freq_hz, float duration_sec)
{
    if (!g_initialized) return;
    lock_audio();
    g_tone_freq = freq_hz;
    g_tone_timer = duration_sec;
    unlock_audio();
}

void Audio_PlayEngineSound(float rpm_factor)
{
    float norm = rpm_factor;
    if (norm < 0.0f) norm = 0.0f;
    if (norm > 1.0f) norm = 1.0f;
    Audio_UpdateEngine(1, 950.0f + norm * 5800.0f, norm, norm * 180.0f, 6800.0f);
}

void Audio_SetVolumes(int music_pct, int sfx_pct, int engine_pct, int speech_pct, int ambient_pct)
{
    lock_audio();
    g_vol_music   = (music_pct   < 0 ? 0 : (music_pct   > 100 ? 100 : music_pct)) / 100.0f;
    g_vol_sfx     = (sfx_pct     < 0 ? 0 : (sfx_pct     > 100 ? 100 : sfx_pct)) / 100.0f;
    g_vol_engine  = (engine_pct  < 0 ? 0 : (engine_pct  > 100 ? 100 : engine_pct)) / 100.0f;
    g_vol_speech  = (speech_pct  < 0 ? 0 : (speech_pct  > 100 ? 100 : speech_pct)) / 100.0f;
    g_vol_ambient = (ambient_pct < 0 ? 0 : (ambient_pct > 100 ? 100 : ambient_pct)) / 100.0f;
    unlock_audio();
}

void Audio_SetQuality(int quality_level, int enable_3d)
{
    lock_audio();
    g_quality = quality_level;
    g_enable_3d = enable_3d ? 1 : 0;
    unlock_audio();
}

void Audio_PlayBankSample(const char *bank_tag, int slot_index, float volume, float pan, float pitch_mul)
{
    if (!bank_tag || slot_index < 0 || slot_index >= MAX_BANK_SAMPLES) return;
    const DecodedSample *bank = NULL;
    int category = 0;
    if (strcmp(bank_tag, "ui") == 0) bank = g_ui_bank;
    else if (strcmp(bank_tag, "coll") == 0) bank = g_coll_bank;
    else if (strcmp(bank_tag, "sdx") == 0) bank = g_sdx_bank;
    else if (strcmp(bank_tag, "eng") == 0) bank = g_eng_bank;
    if (bank && bank[slot_index].valid) {
        spawn_voice(&bank[slot_index], volume, pan, pitch_mul, 0, category);
    }
}

void Audio_PlayUISound(int ui_event)
{
    if (!g_initialized) Audio_Init();
    int slot = 9;
    float vol = 0.55f;
    switch (ui_event) {
    case AUDIO_UI_HOVER:      slot = 8;  vol = 0.35f; break;
    case AUDIO_UI_CLICK:      slot = 9;  vol = 0.60f; break;
    case AUDIO_UI_CONFIRM:    slot = 6;  vol = 0.68f; break;
    case AUDIO_UI_BACK:       slot = 5;  vol = 0.65f; break;
    case AUDIO_UI_TAB:        slot = 3;  vol = 0.58f; break;
    case AUDIO_UI_RACE_START: slot = 4;  vol = 0.78f; break;
    case AUDIO_UI_ERROR:      slot = 48; vol = 0.65f; break;
    default:                  slot = 9;  vol = 0.55f; break;
    }
    if (g_ui_bank[slot].valid) {
        spawn_voice(&g_ui_bank[slot], vol, 0.0f, 1.0f, 0, 0);
    }
}

void Audio_PlaySpeech(const char *clip_name)
{
    if (!clip_name || !g_initialized) return;
    char alt[56];
    snprintf(alt, sizeof(alt), "%s.bnk", clip_name);
    for (int i = 0; i < g_speech_count; ++i) {
        if (strcmp(g_speech_clips[i].name, clip_name) == 0 ||
            strcmp(g_speech_clips[i].name, alt) == 0) {
            spawn_voice(&g_speech_clips[i].sample, 0.90f, 0.0f, 1.0f, 0, 1);
            return;
        }
    }
}

void Audio_PlayCollision(float impact, float pan)
{
    if (!g_initialized) return;
    if (impact < 0.05f) impact = 0.05f;
    if (impact > 1.5f) impact = 1.5f;

    /* Pick intensity-appropriate valid collision slot from SND_coll.bnk */
    static const int light_slots[5]  = { 0, 4, 5, 8, 10 };
    static const int heavy_slots[6]  = { 2, 3, 6, 7, 13, 15 };
    int slot = (impact < 0.45f)
               ? light_slots[audio_rand_range(0, 4)]
               : heavy_slots[audio_rand_range(0, 5)];

    if (g_coll_bank[slot].valid) {
        float pitch = 0.92f + 0.16f * (float)audio_rand_range(0, 100) / 100.0f;
        spawn_voice(&g_coll_bank[slot], 0.45f + 0.45f * (impact / 1.5f), pan, pitch, 0, 0);
    }
}

void Audio_PlayGearShift(int gear)
{
    if (!g_initialized) return;
    int slot = g_eng_bank[4].valid ? 4 : (g_sdx_bank[2].valid ? 2 : -1);
    if (slot >= 0) {
        const DecodedSample *s = (slot == 4) ? &g_eng_bank[4] : &g_sdx_bank[2];
        spawn_voice(s, 0.48f, 0.0f, 0.92f + (float)gear * 0.03f, 0, 0);
    }
}

void Audio_UpdateEngine(int active, float rpm, float throttle, float speed_kmh, float redline_rpm)
{
    (void)speed_kmh;
    if (!g_initialized) return;
    if (redline_rpm < 4000.0f) redline_rpm = 6800.0f;
    if (rpm < 750.0f) rpm = 750.0f;
    if (rpm > redline_rpm + 400.0f) rpm = redline_rpm + 400.0f;
    if (throttle < 0.0f) throttle = 0.0f;
    if (throttle > 1.0f) throttle = 1.0f;

    /* RPM zones in sd3a16.bnk: slots 64..67 (on-throttle), 80..83 (off-throttle coast) */
    static const int on_slots[4]  = { 64, 65, 66, 67 };
    static const int off_slots[4] = { 80, 81, 82, 83 };
    const int *bank_slots = (throttle > 0.25f) ? on_slots : off_slots;
    float norm = (rpm - 850.0f) / (redline_rpm - 850.0f);
    if (norm < 0.0f) norm = 0.0f;
    if (norm > 1.0f) norm = 1.0f;

    float zone = norm * 3.0f;
    int z0 = (int)zone;
    if (z0 < 0) z0 = 0;
    if (z0 > 2) z0 = 2;
    int z1 = z0 + 1;
    float frac = zone - (float)z0;
    if (frac < 0.0f) frac = 0.0f;
    if (frac > 1.0f) frac = 1.0f;

    int s0 = bank_slots[z0];
    int s1 = bank_slots[z1];
    if (!g_eng_bank[s0].valid) s0 = 64;
    if (!g_eng_bank[s1].valid) s1 = s0;

    static const float z_centers[4] = { 0.12f, 0.42f, 0.72f, 0.96f };
    float p0 = 0.75f + (norm - z_centers[z0]) * 1.15f + (g_quality >= 2 ? 0.02f : 0.0f);
    float p1 = 0.75f + (norm - z_centers[z1]) * 1.15f + (g_quality >= 2 ? 0.02f : 0.0f);
    if (p0 < 0.5f) p0 = 0.5f;
    if (p1 < 0.5f) p1 = 0.5f;

    lock_audio();
    g_eng_active = active ? 1 : 0;
    g_eng_rpm = rpm;
    g_eng_redline = redline_rpm;
    g_eng_throttle = throttle;
    g_eng_slot[0] = s0;
    g_eng_slot[1] = s1;
    g_eng_weight[0] = 1.0f - frac;
    g_eng_weight[1] = frac;
    if (g_eng_bank[s0].valid) g_eng_step[0] = ((double)g_eng_bank[s0].sample_rate / AUDIO_SAMPLE_RATE) * (double)p0;
    if (g_eng_bank[s1].valid) g_eng_step[1] = ((double)g_eng_bank[s1].sample_rate / AUDIO_SAMPLE_RATE) * (double)p1;
    unlock_audio();
}

void Audio_UpdateSurface(int active, float speed_kmh, float lateral_slip, float offroad_factor)
{
    if (!g_initialized) return;
    float abs_spd = fabsf(speed_kmh);
    float skid = (abs_spd > 20.0f && lateral_slip > 0.25f)
                 ? fminf(1.0f, (lateral_slip - 0.25f) * 1.25f * fminf(1.0f, abs_spd / 80.0f))
                 : 0.0f;
    float road = (abs_spd > 15.0f)
                 ? fminf(1.0f, (abs_spd / 220.0f) * (0.35f + 0.65f * offroad_factor))
                 : 0.0f;

    lock_audio();
    g_surf_active = active ? 1 : 0;
    g_surf_skid_gain = skid;
    g_surf_road_gain = road;
    if (g_sdx_bank[17].valid) {
        g_surf_skid_step = ((double)g_sdx_bank[17].sample_rate / AUDIO_SAMPLE_RATE) * (0.85 + 0.35 * skid);
    }
    if (g_sdx_bank[4].valid) {
        g_surf_road_step = ((double)g_sdx_bank[4].sample_rate / AUDIO_SAMPLE_RATE) * (0.70 + 0.55 * (abs_spd / 240.0));
    }
    unlock_audio();
}

void Audio_UpdateWorldAmbient(int active, float cam_x, float cam_y, float cam_z)
{
    if (!g_initialized) return;
    if (!active || g_amb_node_count == 0 || g_amb_clip_count == 0) {
        lock_audio();
        g_world_amb_active = 0;
        unlock_audio();
        return;
    }

    int best_idx = -1;
    float best_gain = 0.0f;
    float best_dx = 0.0f;

    for (int i = 0; i < g_amb_node_count; ++i) {
        if (g_amb_nodes[i].clip_idx < 0) continue;
        float dx = g_amb_nodes[i].x - cam_x;
        float dy = g_amb_nodes[i].y - cam_y;
        float dz = g_amb_nodes[i].z - cam_z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist < g_amb_nodes[i].max_dist) {
            float g = (1.0f - dist / g_amb_nodes[i].max_dist) * g_amb_nodes[i].vol;
            if (g > best_gain) {
                best_gain = g;
                best_idx = g_amb_nodes[i].clip_idx;
                best_dx = dx / fmaxf(1.0f, dist);
            }
        }
    }

    lock_audio();
    if (best_idx >= 0 && best_gain > 0.02f) {
        g_world_amb_active = 1;
        g_world_amb_clip = best_idx;
        float pan = g_enable_3d ? fmaxf(-0.7f, fminf(0.7f, best_dx)) : 0.0f;
        g_world_amb_gain_l = best_gain * (0.7f - 0.3f * pan);
        g_world_amb_gain_r = best_gain * (0.7f + 0.3f * pan);
    } else {
        g_world_amb_active = 0;
    }
    unlock_audio();
}

void Audio_SetMusicControl(int playing, int track_index)
{
    if (!g_initialized) Audio_Init();
    lock_audio();
    if (track_index != g_music_track) {
        g_music_track = track_index & 3;
        g_music_elapsed = 0.0f;
        g_music_phase = 0.0;
    }
    g_music_playing = playing ? 1 : 0;
    if (!g_music_playing) {
        g_music_elapsed = 0.0f;
    }
    unlock_audio();
}

int   Audio_GetMusicTrack(void)      { return g_music_track; }
int   Audio_IsMusicPlaying(void)     { return g_music_playing; }
float Audio_GetMusicElapsedSec(void) { return g_music_elapsed; }

int Audio_GetLoadedBankStats(int *out_ui, int *out_coll, int *out_sdx, int *out_eng, int *out_speech, int *out_ambient)
{
    if (out_ui) *out_ui = g_ui_count;
    if (out_coll) *out_coll = g_coll_count;
    if (out_sdx) *out_sdx = g_sdx_count;
    if (out_eng) *out_eng = g_eng_count;
    if (out_speech) *out_speech = g_speech_count;
    if (out_ambient) *out_ambient = g_amb_clip_count;
    return g_initialized ? (g_ui_count + g_coll_count + g_sdx_count + g_eng_count + g_speech_count + g_amb_clip_count) : 0;
}
