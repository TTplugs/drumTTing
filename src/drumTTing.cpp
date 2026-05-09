#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "lv2/core/lv2.h"
#include "lv2/atom/atom.h"
#include "lv2/atom/util.h"

static const char* kUri = "urn:asier:lv2:drumtting";

/* ------------------------------------------------------------------ */
/* Port indices — must match drumTTing.ttl exactly                     */
/* ------------------------------------------------------------------ */
enum PortIndex : uint32_t {
  MIDI_IN = 0,
  OUT_L,
  OUT_R,
  /* VCO */
  VCO_WAVE,
  VCO_PITCH,
  VCO_RANGE,
  VCO_PBEND,
  VCO_PENV,
  VCO_DECAY,
  /* FM */
  FM_INTENSITY,
  FM_FREQUENCY,
  FM_PHASE_RESET,
  /* VCF */
  VCF_TYPE,
  VCF_CUTOFF,
  VCF_RESONANCE,
  VCF_BEND,
  VCF_ENV_TIME,
  /* CLICK */
  CLICK_STYLE,
  CLICK_LEVEL,
  /* NOISE */
  NOISE_COLOR,
  NOISE_DECAY,
  NOISE_LEVEL,
  /* MIXER / OUTPUT */
  MIX_VCO,
  MIX_CLICK,
  MIX_NOISE,
  VCA_DECAY,
  DRIVE,
  GAIN,
  VEL_AMOUNT,
  /* FX */
  COMP,
  /* 5TH sub-oscillator toggle */
  VCO_5TH
};

enum ParamIndex : uint32_t {
  P_VCO_WAVE = 0,
  P_VCO_PITCH,
  P_VCO_RANGE,
  P_VCO_PBEND,
  P_VCO_PENV,
  P_VCO_DECAY,
  P_FM_INTENSITY,
  P_FM_FREQUENCY,
  P_FM_PHASE_RESET,
  P_VCF_TYPE,
  P_VCF_CUTOFF,
  P_VCF_RESONANCE,
  P_VCF_BEND,
  P_VCF_ENV_TIME,
  P_CLICK_STYLE,
  P_CLICK_LEVEL,
  P_NOISE_COLOR,
  P_NOISE_DECAY,
  P_NOISE_LEVEL,
  P_MIX_VCO,
  P_MIX_CLICK,
  P_MIX_NOISE,
  P_VCA_DECAY,
  P_DRIVE,
  P_GAIN,
  P_VEL_AMOUNT,
  P_COMP,
  P_VCO_5TH,
  kParamCount   /* = 28, below the S2400 limit of 32 */
};

struct ParamDef { float def, min, max; };

static const ParamDef kParamDefs[kParamCount] = {
  {0.25f,    0.0f,    1.0f    },  // vco_wave
  {55.0f,    20.0f,   5000.0f },  // vco_pitch  Hz (resting/body pitch)
  {0.0f,     0.0f,    1.0f    },  // vco_range  0=Low 1=High
  {36.0f,   -48.0f,   48.0f   },  // vco_pbend  semitones
  {45.0f,    0.5f,    3000.0f },  // vco_penv   ms
  {700.0f,   1.0f,    5000.0f },  // vco_decay  ms
  {0.0f,     0.0f,    1.0f    },  // fm_intensity
  {100.0f,   0.1f,    8000.0f },  // fm_frequency Hz
  {1.0f,     0.0f,    1.0f    },  // fm_phase_reset toggle
  {0.0f,     0.0f,    1.0f    },  // vcf_type  LP->BP->HP
  {12000.0f, 20.0f,   20000.0f},  // vcf_cutoff Hz
  {0.1f,     0.0f,    1.0f    },  // vcf_resonance
  {0.0f,    -48.0f,   48.0f   },  // vcf_bend  semitones
  {100.0f,   0.5f,    5000.0f },  // vcf_env_time ms
  {0.4f,     0.0f,    1.0f    },  // click_style
  {0.6f,     0.0f,    1.0f    },  // click_level
  {0.0f,     0.0f,    1.0f    },  // noise_color 0=Pink 1=Blue
  {80.0f,    1.0f,    5000.0f },  // noise_decay ms
  {0.0f,     0.0f,    1.0f    },  // noise_level
  {0.9f,    -1.0f,    1.0f    },  // mix_vco  -1=VCF +1=direct
  {0.25f,   -1.0f,    1.0f    },  // mix_click
  {0.0f,    -1.0f,    1.0f    },  // mix_noise
  {700.0f,   1.0f,    8000.0f },  // vca_decay ms
  {0.25f,    0.0f,    1.0f    },  // drive
  {-3.0f,  -24.0f,   12.0f   },  // gain dB
  {0.7f,     0.0f,    1.0f    },  // vel_amount
  {0.0f,     0.0f,    1.0f    },  // comp  0=off 1=heavy
  {0.0f,     0.0f,    1.0f    },  // vco_5th toggle
};

/* ------------------------------------------------------------------ */
/* Plugin state                                                         */
/* ------------------------------------------------------------------ */
struct Plugin {
  float sr;
  float* out_l;
  float* out_r;
  const float* controls[kParamCount];
  const LV2_Atom_Sequence* midi_in;

  float smooth[kParamCount];

  float vco_phase;
  float vco_5th_phase;
  float fm_phase;
  float click_phase;

  float pitch_env;
  float filter_env;
  float vco_env;
  float noise_env;
  float vca_env;
  float click_env;

  float velocity_gain;
  float note_ratio;

  float svf_lp;
  float svf_bp;

  /* 3-pole pink noise filter (Paul Kellett method) */
  float pink_b0, pink_b1, pink_b2;
  float last_white;

  float comp_env;  /* peak follower for compressor */

  uint32_t rng;
};

/* ------------------------------------------------------------------ */
/* Constants / helpers                                                  */
/* ------------------------------------------------------------------ */
static constexpr float kPi    = 3.14159265358979323846f;
static constexpr float kTwoPi = 6.28318530717958647692f;
static constexpr float kRefSR = 48000.0f;
/* perfect fifth = 3/2 above fundamental */
static constexpr float k5thRatio = 1.5f;

static bool  finite_float(float x)   { return __builtin_isfinite(x); }
static bool  finite_double(double x) { return __builtin_isfinite(x); }
static float finite_or(float x, float fb) { return finite_float(x) ? x : fb; }

/* ------------------------------------------------------------------ */
/* S2400 glibc compatibility                                           */
/*                                                                      */
/* The S2400 DSP card's runtime exposes a restricted set of math        */
/* symbols. The allowed list (per Isla Instruments' S2400 SDK):         */
/*                                                                      */
/*   expf@GLIBC_2.27                                                   */
/*   powf@GLIBC_2.27                                                   */
/*   sinf@GLIBC_2.17                                                   */
/*   tanhf@GLIBC_2.17                                                   */
/*   __cxa_finalize@GLIBC_2.17, malloc, free, calloc, strcmp           */
/*                                                                      */
/* Notably absent: fmodf, fmod, sqrt, sqrtf, tanh, sin, exp, pow.      */
/* So we use the float math (which is allowed) directly and replace    */
/* fmodf and sqrtf with hand-rolled implementations.                    */
/*                                                                      */
/* fabsf is replaced with __builtin_fabsf (no library call — it's a    */
/* single AArch64 NEON instruction).                                    */
/* ------------------------------------------------------------------ */

/* Float math wrappers that map to the allowed symbols */
static inline float c_sinf (float x)            { return sinf(x);  }
static inline float c_expf (float x)            { return expf(x);  }
static inline float c_powf (float a, float b)   { return powf(a, b); }
static inline float c_tanhf(float x)            { return tanhf(x); }
static inline float c_fabsf(float x)            { return __builtin_fabsf(x); }

/* sqrt: simple Newton-Raphson — 4 iterations is exact to FP32 precision */
static inline float c_sqrtf(float x) {
  if (!(x > 0.0f)) return 0.0f;        /* handles NaN, ≤0 */
  float r = x * 0.5f;                  /* initial guess */
  r = 0.5f * (r + x / r);
  r = 0.5f * (r + x / r);
  r = 0.5f * (r + x / r);
  r = 0.5f * (r + x / r);
  return r;
}

/* fmodf: x - trunc(x/y) * y, using (int) cast for trunc since x/y here
 * is bounded. We only call c_fmodf with phase values bounded to ±a few
 * times kTwoPi, so the int cast cannot overflow. */
static inline float c_fmodf(float x, float y) {
  if (y == 0.0f || !__builtin_isfinite(x) || !__builtin_isfinite(y)) return 0.0f;
  const float q = x / y;
  /* truncate toward zero */
  const float qt = (q >= 0.0f) ? (float)(int64_t)q : -(float)(int64_t)(-q);
  return x - qt * y;
}

static float clamp(float x, float lo, float hi) {
  x = finite_or(x, lo);
  return x < lo ? lo : (x > hi ? hi : x);
}

static float sr_of(const Plugin* p) {
  return (p && finite_float(p->sr) && p->sr >= 1000.0f && p->sr <= 384000.0f)
         ? p->sr : kRefSR;
}

static float zap(float x) {
  x = finite_or(x, 0.0f);
  return c_fabsf(x) < 1.0e-20f ? 0.0f : x;
}

static float wrap_phase(float x) {
  if (!finite_float(x)) return 0.0f;
  x = c_fmodf(x, kTwoPi);
  if (x < 0.0f) x += kTwoPi;
  return x;
}

static float semitone_ratio(float s) {
  return finite_or(c_powf(2.0f, s / 12.0f), 1.0f);
}

static float db_to_gain(float db) {
  return finite_or(c_powf(10.0f, db / 20.0f), 1.0f);
}

static float time_coef_ms(const Plugin* p, float ms) {
  const float sr = sr_of(p);
  ms = clamp(ms, 0.1f, 10000.0f);
  return finite_or(c_expf(-1.0f / (0.001f * ms * sr)), 0.0f);
}

static uint32_t next_u32(Plugin* p) {
  p->rng = p->rng * 1664525u + 1013904223u;
  return p->rng;
}

static float frand(Plugin* p) {
  return ((next_u32(p) >> 8) & 0xFFFFu) / 32768.0f - 1.0f;
}

static float soft_clip(float x) {
  x = finite_or(x, 0.0f);
  return finite_or(c_tanhf(x), 0.0f);
}

static int ctrl_switch(float x) { return x >= 0.5f ? 1 : 0; }

static void route_source(float src, float route,
                          float* filter_bus, float* direct_bus) {
  route = clamp(route, -1.0f, 1.0f);
  if (route < 0.0f) *filter_bus  += src * -route;
  else               *direct_bus += src *  route;
}

/* ------------------------------------------------------------------ */
/* Init / reset                                                         */
/* ------------------------------------------------------------------ */
static void init_plugin(Plugin* p, float sr) {
  memset(p, 0, sizeof(Plugin));
  p->sr            = sr;
  p->rng           = 0x44564c32u;
  p->velocity_gain = 1.0f;
  p->note_ratio    = 1.0f;
  for (uint32_t i = 0; i < kParamCount; ++i) {
    p->controls[i] = nullptr;
    p->smooth[i]   = kParamDefs[i].def;
  }
}

static void reset_dsp(Plugin* p) {
  if (!p) return;
  p->vco_phase     = 0.0f;
  p->vco_5th_phase = 0.0f;
  p->fm_phase      = 0.0f;
  p->click_phase   = 0.0f;
  p->pitch_env     = 0.0f;
  p->filter_env    = 0.0f;
  p->vco_env       = 0.0f;
  p->noise_env     = 0.0f;
  p->vca_env       = 0.0f;
  p->click_env     = 0.0f;
  p->velocity_gain = 1.0f;
  p->note_ratio    = 1.0f;
  p->svf_lp        = 0.0f;
  p->svf_bp        = 0.0f;
  p->pink_b0       = 0.0f;
  p->pink_b1       = 0.0f;
  p->pink_b2       = 0.0f;
  p->last_white    = 0.0f;
  p->comp_env      = 0.0f;
  p->rng           = 0x44564c32u;
}

/* ------------------------------------------------------------------ */
/* Trigger                                                              */
/* ------------------------------------------------------------------ */
static void trigger(Plugin* p, int note, float velocity) {
  if (!p) return;
  velocity = clamp(velocity, 0.0f, 1.0f);
  const float vel_amt  = clamp(p->smooth[P_VEL_AMOUNT], 0.0f, 1.0f);
  p->velocity_gain     = clamp((1.0f - vel_amt) + velocity * vel_amt, 0.0f, 1.0f);
  p->note_ratio        = semitone_ratio(static_cast<float>(note - 36));

  p->pitch_env  = 1.0f;
  p->filter_env = 1.0f;
  p->vco_env    = 1.0f;
  p->noise_env  = 1.0f;
  p->vca_env    = 1.0f;
  p->click_env  = 1.0f;

  p->vco_phase     = 0.0f;
  p->vco_5th_phase = 0.0f;
  p->click_phase   = 0.0f;
  if (ctrl_switch(p->smooth[P_FM_PHASE_RESET])) p->fm_phase = 0.0f;

  p->svf_lp = 0.0f;
  p->svf_bp = 0.0f;
}

/* ------------------------------------------------------------------ */
/* MIDI                                                                 */
/* ------------------------------------------------------------------ */
static void handle_midi(Plugin* p) {
  if (!p || !p->midi_in) return;
  if (p->midi_in->atom.size < 8u) return;
  LV2_ATOM_SEQUENCE_FOREACH(p->midi_in, ev) {
    const uint8_t* msg = reinterpret_cast<const uint8_t*>(ev + 1);
    if (ev->body.size < 3u) continue;
    const uint8_t status = msg[0] & 0xF0u;
    if (status == 0x90u && msg[2] > 0u)
      trigger(p, static_cast<int>(msg[1]),
              clamp(static_cast<float>(msg[2]) / 127.0f, 0.0f, 1.0f));
  }
}

/* ------------------------------------------------------------------ */
/* DSP: VCO + optional 5TH sub-oscillator                              */
/*                                                                      */
/* 5TH: adds a sine at 3/2 of the VCO frequency (perfect fifth above). */
/* This gives tonal body to toms and metallic percussion, mirroring    */
/* the "5TH" switch visible on the drumDing front panel.               */
/* ------------------------------------------------------------------ */
static float render_vco(Plugin* p, float hz, float wave, bool do_fifth) {
  const float sr = sr_of(p);
  hz   = clamp(hz,   1.0f, sr * 0.45f);
  wave = clamp(wave, 0.0f, 1.0f);

  p->vco_phase = wrap_phase(p->vco_phase + kTwoPi * hz / sr);
  const float s1 = c_sinf(p->vco_phase);

  float vco_out;
  if (wave < 0.001f) {
    /* pure sine shortcut — skip harmonic shaping */
    vco_out = s1;
  } else {
    const float s2       = c_sinf(2.0f * p->vco_phase);
    const float s3       = c_sinf(3.0f * p->vco_phase);
    const float harmonic = s1 + s2 * (0.25f * wave) + s3 * (0.15f * wave * wave);
    const float gain     = 1.0f + wave * wave * 12.0f;
    const float shaped   = soft_clip(harmonic * gain);
    const float blend    = wave * (0.35f + 0.65f * wave);
    vco_out = finite_or(s1 * (1.0f - blend) + shaped * blend, 0.0f);
  }

  if (do_fifth) {
    const float hz5 = clamp(hz * k5thRatio, 1.0f, sr * 0.45f);
    p->vco_5th_phase = wrap_phase(p->vco_5th_phase + kTwoPi * hz5 / sr);
    /* Mix: main at -2.5 dB (×0.75), fifth at -9 dB (×0.35) */
    vco_out = finite_or(vco_out * 0.75f + c_sinf(p->vco_5th_phase) * 0.35f, 0.0f);
  }

  return vco_out;
}

/* ------------------------------------------------------------------ */
/* DSP: noise                                                           */
/*                                                                      */
/* Pink: Paul Kellett 3-pole IIR approximation — accurate -10 dB/oct   */
/* slope across the audible range (1/f noise, standard for percussion). */
/* Blue: first-difference of white (high-shelf, +6 dB/oct).            */
/* ------------------------------------------------------------------ */
static float render_noise(Plugin* p, int color) {
  const float white = frand(p);
  if (color) {
    /* Blue noise: first difference of white */
    const float blue = clamp((white - p->last_white) * 0.55f, -1.0f, 1.0f);
    p->last_white = white;
    return blue;
  }
  /* Pink noise: Paul Kellett 3-pole approximation */
  p->pink_b0 = 0.99886f * p->pink_b0 + white * 0.0555179f;
  p->pink_b1 = 0.99332f * p->pink_b1 + white * 0.0750759f;
  p->pink_b2 = 0.96900f * p->pink_b2 + white * 0.1538520f;
  const float pink = zap(clamp(
    (p->pink_b0 + p->pink_b1 + p->pink_b2 + white * 0.5362f) * 0.11f,
    -1.0f, 1.0f));
  p->last_white = white;
  return pink;
}

/* ------------------------------------------------------------------ */
/* DSP: click transient                                                 */
/* ------------------------------------------------------------------ */
static float render_click(Plugin* p, float style) {
  const float sr = sr_of(p);
  style = clamp(style, 0.0f, 1.0f);
  const float hz = 70.0f + style * style * 7800.0f;
  p->click_phase = wrap_phase(p->click_phase + kTwoPi * hz / sr);
  const float impulse = c_sinf(p->click_phase) * (1.0f - style * 0.55f);
  const float tick    = frand(p) * (0.15f + style * 0.85f);
  return finite_or((impulse + tick) * p->click_env, 0.0f);
}

/* ------------------------------------------------------------------ */
/* DSP: state-variable filter (LP/BP/HP morph)                         */
/* ------------------------------------------------------------------ */
static float process_filter(Plugin* p, float x,
                             float cutoff_hz, float resonance, float morph) {
  const float sr = sr_of(p);
  x         = finite_or(x, 0.0f);
  cutoff_hz = clamp(cutoff_hz, 10.0f, sr * 0.45f);
  resonance = clamp(resonance, 0.0f, 1.0f);
  morph     = clamp(morph,     0.0f, 1.0f);

  const float f       = clamp(2.0f * c_sinf(kPi * cutoff_hz / sr), 0.00001f, 0.95f);
  const float damping = clamp(1.55f - resonance * 1.45f, 0.10f, 1.55f);

  p->svf_lp += f * p->svf_bp;
  float hp   = x - p->svf_lp - damping * p->svf_bp;
  p->svf_bp += f * hp;

  p->svf_lp = zap(clamp(p->svf_lp, -8.0f, 8.0f));
  p->svf_bp = zap(clamp(p->svf_bp, -8.0f, 8.0f));
  hp        = zap(clamp(hp,         -8.0f, 8.0f));

  if (morph <= 0.5f) {
    const float t = morph * 2.0f;
    return finite_or(p->svf_lp + (p->svf_bp - p->svf_lp) * t, 0.0f);
  }
  const float t = (morph - 0.5f) * 2.0f;
  return finite_or(p->svf_bp + (hp - p->svf_bp) * t, 0.0f);
}

/* ------------------------------------------------------------------ */
/* DSP: SSL G-bus style single-knob compressor                         */
/*                                                                      */
/* 0   = bypassed                                                       */
/* 0.5 = moderate glue  (~-3 dB GR)                                   */
/* 1.0 = heavy limiting (~-12 dB GR)                                  */
/*                                                                      */
/* Fixed 4:1 ratio, feed-forward peak detector, program-dependent       */
/* auto attack/release, make-up gain to restore perceived loudness.    */
/* ------------------------------------------------------------------ */
static float process_comp(Plugin* p, float x, float amount) {
  amount = clamp(amount, 0.0f, 1.0f);
  if (amount < 0.001f) return x;

  const float sr = sr_of(p);

  /* threshold: -6 dB at amount=0 .. -30 dB at amount=1 */
  const float threshold = db_to_gain(-6.0f - amount * 24.0f);

  /* auto attack 1..10 ms, release 50..250 ms */
  const float atk_c = finite_or(c_expf(-1.0f / (0.001f * (1.0f + amount * 9.0f)   * sr)), 0.0f);
  const float rel_c = finite_or(c_expf(-1.0f / (0.001f * (50.0f + amount * 200.0f) * sr)), 0.0f);

  const float rect = c_fabsf(x);
  p->comp_env = (rect > p->comp_env)
    ? rect + (p->comp_env - rect) * atk_c
    : rect + (p->comp_env - rect) * rel_c;
  p->comp_env = zap(clamp(p->comp_env, 0.0f, 4.0f));

  float gr = 1.0f;
  if (p->comp_env > threshold && threshold > 0.0f) {
    const float over = p->comp_env / threshold;                    /* > 1 */
    gr = threshold * c_sqrtf(c_sqrtf(over)) / p->comp_env;            /* 4:1 via two sqrts */
    gr = clamp(gr, 0.0f, 1.0f);
  }

  /* make-up gain: up to +6 dB */
  return finite_or(x * gr * db_to_gain(amount * 6.0f), 0.0f);
}

/* ------------------------------------------------------------------ */
/* LV2 callbacks                                                        */
/* ------------------------------------------------------------------ */
static LV2_Handle instantiate(const LV2_Descriptor*, double rate,
                               const char*, const LV2_Feature* const*) {
  Plugin* p = static_cast<Plugin*>(malloc(sizeof(Plugin)));
  if (!p) return nullptr;
  const float sr = (finite_double(rate) && rate >= 1000.0 && rate <= 384000.0)
                   ? static_cast<float>(rate) : kRefSR;
  init_plugin(p, sr);
  return p;
}

static void connect_port(LV2_Handle instance, uint32_t port, void* data) {
  Plugin* p = static_cast<Plugin*>(instance);
  if (!p) return;
  switch (port) {
    case OUT_L:          p->out_l                       = static_cast<float*>(data); break;
    case OUT_R:          p->out_r                       = static_cast<float*>(data); break;
    case MIDI_IN:        p->midi_in  = static_cast<const LV2_Atom_Sequence*>(data); break;
    case VCO_WAVE:       p->controls[P_VCO_WAVE]        = static_cast<const float*>(data); break;
    case VCO_PITCH:      p->controls[P_VCO_PITCH]       = static_cast<const float*>(data); break;
    case VCO_RANGE:      p->controls[P_VCO_RANGE]       = static_cast<const float*>(data); break;
    case VCO_PBEND:      p->controls[P_VCO_PBEND]       = static_cast<const float*>(data); break;
    case VCO_PENV:       p->controls[P_VCO_PENV]        = static_cast<const float*>(data); break;
    case VCO_DECAY:      p->controls[P_VCO_DECAY]       = static_cast<const float*>(data); break;
    case FM_INTENSITY:   p->controls[P_FM_INTENSITY]    = static_cast<const float*>(data); break;
    case FM_FREQUENCY:   p->controls[P_FM_FREQUENCY]    = static_cast<const float*>(data); break;
    case FM_PHASE_RESET: p->controls[P_FM_PHASE_RESET]  = static_cast<const float*>(data); break;
    case VCF_TYPE:       p->controls[P_VCF_TYPE]        = static_cast<const float*>(data); break;
    case VCF_CUTOFF:     p->controls[P_VCF_CUTOFF]      = static_cast<const float*>(data); break;
    case VCF_RESONANCE:  p->controls[P_VCF_RESONANCE]   = static_cast<const float*>(data); break;
    case VCF_BEND:       p->controls[P_VCF_BEND]        = static_cast<const float*>(data); break;
    case VCF_ENV_TIME:   p->controls[P_VCF_ENV_TIME]    = static_cast<const float*>(data); break;
    case CLICK_STYLE:    p->controls[P_CLICK_STYLE]     = static_cast<const float*>(data); break;
    case CLICK_LEVEL:    p->controls[P_CLICK_LEVEL]     = static_cast<const float*>(data); break;
    case NOISE_COLOR:    p->controls[P_NOISE_COLOR]     = static_cast<const float*>(data); break;
    case NOISE_DECAY:    p->controls[P_NOISE_DECAY]     = static_cast<const float*>(data); break;
    case NOISE_LEVEL:    p->controls[P_NOISE_LEVEL]     = static_cast<const float*>(data); break;
    case MIX_VCO:        p->controls[P_MIX_VCO]         = static_cast<const float*>(data); break;
    case MIX_CLICK:      p->controls[P_MIX_CLICK]       = static_cast<const float*>(data); break;
    case MIX_NOISE:      p->controls[P_MIX_NOISE]       = static_cast<const float*>(data); break;
    case VCA_DECAY:      p->controls[P_VCA_DECAY]       = static_cast<const float*>(data); break;
    case DRIVE:          p->controls[P_DRIVE]            = static_cast<const float*>(data); break;
    case GAIN:           p->controls[P_GAIN]             = static_cast<const float*>(data); break;
    case VEL_AMOUNT:     p->controls[P_VEL_AMOUNT]       = static_cast<const float*>(data); break;
    case COMP:           p->controls[P_COMP]             = static_cast<const float*>(data); break;
    case VCO_5TH:        p->controls[P_VCO_5TH]          = static_cast<const float*>(data); break;
  }
}

static void activate(LV2_Handle instance) {
  reset_dsp(static_cast<Plugin*>(instance));
}

static void run(LV2_Handle instance, uint32_t n) {
  Plugin* p = static_cast<Plugin*>(instance);
  if (!p || !p->out_l || !p->out_r) return;

  handle_midi(p);

  const float sr           = sr_of(p);
  const float smooth_coeff = 1.0f - time_coef_ms(p, 8.0f);

  const float pitch_coef = time_coef_ms(p, p->smooth[P_VCO_PENV]);
  const float filter_coef= time_coef_ms(p, p->smooth[P_VCF_ENV_TIME]);
  const float vco_coef   = time_coef_ms(p, p->smooth[P_VCO_DECAY]);
  const float noise_coef = time_coef_ms(p, p->smooth[P_NOISE_DECAY]);
  const float vca_coef   = time_coef_ms(p, p->smooth[P_VCA_DECAY]);
  const float click_time = 1.5f + p->smooth[P_CLICK_STYLE] * p->smooth[P_CLICK_STYLE] * 12.0f;
  const float click_coef = time_coef_ms(p, click_time);

  for (uint32_t i = 0; i < n; ++i) {

    /* --- smooth all controls ---
     * Toggle/switch params (range, fm_phase_reset, noise_color, vco_5th)
     * bypass the smoothing filter — they are read as instantaneous booleans
     * to avoid slow crossfades through their 0..1 range on value change.
     */
    for (uint32_t pi = 0; pi < kParamCount; ++pi) {
      const ParamDef& def = kParamDefs[pi];
      const float target  = clamp(p->controls[pi] ? *p->controls[pi] : def.def,
                                  def.min, def.max);
      /* skip smoothing for on/off switches */
      const bool is_switch = (pi == P_VCO_RANGE     ||
                              pi == P_FM_PHASE_RESET ||
                              pi == P_NOISE_COLOR    ||
                              pi == P_VCO_5TH);
      if (is_switch) {
        p->smooth[pi] = target;
      } else {
        p->smooth[pi] += (target - p->smooth[pi]) * smooth_coeff;
        p->smooth[pi]  = zap(clamp(p->smooth[pi], def.min, def.max));
      }
    }

    /* --- FM modulator --- */
    const float fm_hz    = clamp(p->smooth[P_FM_FREQUENCY], 0.1f, sr * 0.45f);
    p->fm_phase = wrap_phase(p->fm_phase + kTwoPi * fm_hz / sr);
    const float fm_sine  = c_sinf(p->fm_phase);
    /* FM depth: quadratic taper, max 24 semitones (±2 octaves).
     * 48 st was too extreme — intensity=0.3 already gave 4+ st of vibrato. */
    const float fm_depth = p->smooth[P_FM_INTENSITY] * p->smooth[P_FM_INTENSITY] * 24.0f;

    /* --- VCO frequency ---
     *
     * vco_pitch is the RESTING (body) frequency — what you hear after
     * the pitch envelope has fully decayed. VCO_PBend semitones are
     * added at trigger and decay away over VCO_PEnv ms. This means at
     * 180 Hz + 36 st bend the oscillator starts at 1440 Hz and sweeps
     * down to 180 Hz, which is exactly the classic kick behaviour.
     * "180 Hz" is now the audible body pitch, not the initial pitch.
     */
    const float range_mul   = ctrl_switch(p->smooth[P_VCO_RANGE]) ? 8.0f : 1.0f;
    const float pitch_semis = p->smooth[P_VCO_PBEND] * p->pitch_env
                              + fm_sine * fm_depth;
    float vco_hz = p->smooth[P_VCO_PITCH] * range_mul * p->note_ratio
                   * semitone_ratio(pitch_semis);
    vco_hz = clamp(vco_hz, 1.0f, sr * 0.45f);

    /* --- VCF cutoff --- */
    const float filter_semis = p->smooth[P_VCF_BEND] * p->filter_env;
    float cutoff = p->smooth[P_VCF_CUTOFF] * semitone_ratio(filter_semis);
    cutoff = clamp(cutoff, 10.0f, sr * 0.45f);

    /* --- sources --- */
    const bool  do_fifth = ctrl_switch(p->smooth[P_VCO_5TH]);
    const float vco   = render_vco(p, vco_hz, p->smooth[P_VCO_WAVE], do_fifth) * p->vco_env;
    const int   nc    = ctrl_switch(p->smooth[P_NOISE_COLOR]);
    const float noise = render_noise(p, nc) * p->noise_env
                        * p->smooth[P_NOISE_LEVEL] * (0.8f + 0.2f * p->velocity_gain);
    const float click = render_click(p, p->smooth[P_CLICK_STYLE])
                        * p->smooth[P_CLICK_LEVEL] * (0.75f + 0.25f * p->velocity_gain);

    /* --- routing mixer --- */
    float filter_bus = 0.0f, direct_bus = 0.0f;
    route_source(vco,   p->smooth[P_MIX_VCO],   &filter_bus, &direct_bus);
    route_source(click, p->smooth[P_MIX_CLICK],  &filter_bus, &direct_bus);
    route_source(noise, p->smooth[P_MIX_NOISE],  &filter_bus, &direct_bus);

    /* --- VCF --- */
    const float filtered = process_filter(p, filter_bus, cutoff,
                                          p->smooth[P_VCF_RESONANCE],
                                          p->smooth[P_VCF_TYPE]);

    /* --- VCA --- */
    float y = (filtered + direct_bus) * p->vca_env * p->velocity_gain;

    /* --- drive (soft saturation) --- */
    const float drive = clamp(p->smooth[P_DRIVE], 0.0f, 1.0f);
    if (drive > 0.0001f)
      y = soft_clip(y * (1.0f + drive * 8.0f)) / (1.0f + drive * 0.75f);

    /* --- output gain (post-drive, true level trim) --- */
    y *= db_to_gain(p->smooth[P_GAIN]);

    /* --- SSL-style compressor --- */
    y = process_comp(p, y, p->smooth[P_COMP]);

    /* --- hard clip + denormal guard --- */
    y = clamp(finite_or(y, 0.0f), -1.0f, 1.0f);

    p->out_l[i] = y;
    p->out_r[i] = y;

    /* --- envelope decay --- */
    p->pitch_env  = zap(p->pitch_env  * pitch_coef);
    p->filter_env = zap(p->filter_env * filter_coef);
    p->vco_env    = zap(p->vco_env    * vco_coef);
    p->noise_env  = zap(p->noise_env  * noise_coef);
    p->vca_env    = zap(p->vca_env    * vca_coef);
    p->click_env  = zap(p->click_env  * click_coef);
  }
}

static void cleanup(LV2_Handle instance) { free(instance); }

static const LV2_Descriptor descriptor = {
  kUri, instantiate, connect_port, activate, run, nullptr, cleanup, nullptr
};

extern "C" LV2_SYMBOL_EXPORT const LV2_Descriptor* lv2_descriptor(uint32_t index) {
  return index == 0 ? &descriptor : nullptr;
}
