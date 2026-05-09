> **WIP:** drumTTing is an early S2400-focused LV2 instrument prototype inspired by the Vermona drumDing analog percussion voice.

# drumTTing for S2400

drumTTing is an original monophonic analog-style percussion voice for the Isla Instruments S2400 DSP Card. It is not an emulation of any commercial instrument and uses no third-party samples, branding, panel artwork, GUI framework, JUCE, VST, or CLAP code.

## S2400 Scope

- LV2 instrument plugin.
- aarch64 / ARM64 Linux only.
- MIDI input, stereo audio output.
- MIDI Atom port at index 0, stereo audio outputs at indices 1 and 2.
- No audio input processing.
- No AUX section, no `aux_route`, no `aux_gain`.
- No GUI extension.
- 28 LV2 control parameters, below the S2400 32-parameter limit.

## Build on Ubuntu aarch64

```bash
cd ~/projects/drumTTing
make clean
make arm64
make check
```

The unpacked bundle is:

```
drumTTing.lv2/
```

The binary should report as an aarch64 shared object on the native ARM64 VM:

```bash
file drumTTing.lv2/drumTTing.so
```

Optional validators (used only if installed):

```bash
lv2_validate drumTTing.lv2/manifest.ttl drumTTing.lv2/drumTTing.ttl
lv2lint -Mpack urn:asier:lv2:drumtting
```

## Signal Chain

```
MIDI Note
   │
   ├─► VCO ──────────────────────────────────────────────┐
   │     └─ optional 5TH sub-osc (perfect fifth above)   │
   │                                                      │
   ├─► Click transient                                    │
   │                                                      │
   └─► Noise (Pink / Blue)                                │
                                                          │
              Routing Mixer (per source: –1=VCF, +1=direct)
                    │                    │
                    ▼                    │
                  VCF                   │
            (LP / BP / HP)              │
                    │                   │
                    └────────┬──────────┘
                             ▼
                           VCA × velocity
                             │
                           Drive (tanh saturation)
                             │
                           Gain (dB trim)
                             │
                          Compressor (SSL-style, 4:1)
                             │
                        Hard clip ±1
                             │
                       Out L  /  Out R
```

## Parameters

All 28 parameters in port order (indices 3–30):

### VCO

| Symbol | Name | Range | Default | Notes |
|---|---|---|---|---|
| `vco_wave` | VCO Wave | 0–1 | 0.25 | 0 = pure sine, 1 = saturated square-like |
| `vco_pitch` | VCO Pitch | 20–5000 Hz | 55 Hz | **Resting/body frequency** — this is what you hear after the pitch envelope decays |
| `vco_range` | VCO Range | 0/1 | Low | Low = ×1, High = ×8 (for cymbals/hi-hats) |
| `vco_pbend` | VCO PBend | –48–+48 st | +36 | Semitones added at trigger, decays to zero over `vco_penv` |
| `vco_penv` | VCO PEnv | 0.5–3000 ms | 45 ms | Pitch envelope decay time |
| `vco_decay` | VCO Decay | 1–5000 ms | 700 ms | VCO amplitude envelope decay |

### FM

| Symbol | Name | Range | Default | Notes |
|---|---|---|---|---|
| `fm_intensity` | FM Intensity | 0–1 | 0 | FM depth (quadratic taper, max ±24 semitones at full) |
| `fm_frequency` | FM Frequency | 0.1–8000 Hz | 100 Hz | FM modulator frequency |
| `fm_phase_reset` | FM Phase Reset | 0/1 | On | Reset FM phase on every trigger for consistent attack |

### VCF

| Symbol | Name | Range | Default | Notes |
|---|---|---|---|---|
| `vcf_type` | VCF Type | 0–1 | 0 | Continuous morph: 0 = LP, 0.5 = BP, 1 = HP |
| `vcf_cutoff` | VCF Cutoff | 20–20000 Hz | 12000 Hz | Filter cutoff frequency |
| `vcf_resonance` | VCF Resonance | 0–1 | 0.1 | Filter Q — approaches self-oscillation near 1 |
| `vcf_bend` | VCF Bend | –48–+48 st | 0 | Filter envelope amount in semitones |
| `vcf_env_time` | VCF Env Time | 0.5–5000 ms | 100 ms | Filter envelope decay time |

### Click

| Symbol | Name | Range | Default | Notes |
|---|---|---|---|---|
| `click_style` | Click Style | 0–1 | 0.4 | 0 = low-freq thud, 1 = high-freq tick/buzz |
| `click_level` | Click Level | 0–1 | 0.6 | Click transient amplitude |

### Noise

| Symbol | Name | Range | Default | Notes |
|---|---|---|---|---|
| `noise_color` | Noise Color | 0/1 | Pink | 0 = Pink (–3 dB/oct), 1 = Blue (+6 dB/oct) |
| `noise_decay` | Noise Decay | 1–5000 ms | 80 ms | Noise amplitude envelope decay |
| `noise_level` | Noise Level | 0–1 | 0 | Noise source master level |

### Routing Mixer

Route values: negative → VCF bus, zero → muted, positive → direct VCA bus.

| Symbol | Name | Range | Default | Notes |
|---|---|---|---|---|
| `mix_vco` | MIX VCO | –1–+1 | +0.9 | VCO routing |
| `mix_click` | MIX Click | –1–+1 | +0.25 | Click routing |
| `mix_noise` | MIX Noise | –1–+1 | 0 | Noise routing |

### Output

| Symbol | Name | Range | Default | Notes |
|---|---|---|---|---|
| `vca_decay` | VCA Decay | 1–8000 ms | 700 ms | Main amplitude envelope decay |
| `drive` | Drive | 0–1 | 0.25 | Tanh soft saturation (pre-gain) |
| `gain` | Gain | –24–+12 dB | –3 dB | Master output level trim |
| `vel_amount` | VEL Amount | 0–1 | 0.7 | Velocity sensitivity (0 = fixed, 1 = full) |

### FX

| Symbol | Name | Range | Default | Notes |
|---|---|---|---|---|
| `comp` | Comp | 0–1 | 0 | SSL-style single-knob compressor (4:1, auto attack/release, make-up gain) |
| `vco_5th` | VCO 5th | 0/1 | Off | Adds a perfect-fifth sine (3/2 × VCO freq) for tonal body |

---

## Recipes

All recipes list all 28 parameters in the exact port order. Parameters not
explicitly noted as changed from default are included for completeness.

> **VCO_Range**: 0 = Low, 1 = High  
> **FM_Phase_Reset**: 0 = Off, 1 = On  
> **Noise_Color**: 0 = Pink, 1 = Blue  
> **VCO_5th**: 0 = Off, 1 = On  
> **Routing**: MIX values < 0 route to VCF bus, > 0 route direct to VCA

---

### Kick

Classic analog kick — deep sine sweep, strong click attack, wide body.

```
VCO_Wave        0.25      # slightly warm sine
VCO_Pitch       55.0      # A1, 55 Hz body pitch
VCO_Range       0         # Low
VCO_PBend       36.0      # large downward pitch sweep
VCO_PEnv        45.0      # 45 ms sweep time
VCO_Decay       700.0     # 700 ms oscillator body

FM_Intensity    0.0
FM_Frequency    100.0
FM_Phase_Reset  1

VCF_Type        0.0       # LP — let the kick body through
VCF_Cutoff      12000.0
VCF_Resonance   0.1
VCF_Bend        0.0
VCF_Env_Time    100.0

Click_Style     0.4
Click_Level     0.6

Noise_Color     0         # Pink
Noise_Decay     80.0
Noise_Level     0.0

MIX_VCO         0.9       # mostly direct
MIX_Click       0.25
MIX_Noise       0.0
VCA_Decay       700.0
Drive           0.3
Gain            -3.0
VEL_Amount      0.7
Comp            0.0
VCO_5th         0
```

---

### Punchy Kick

Tight, fast, modern kick — short pitch sweep gives a punchy attack transient.

```
VCO_Wave        0.2
VCO_Pitch       50.0      # slightly lower body
VCO_Range       0
VCO_PBend       40.0
VCO_PEnv        30.0      # fast sweep = punchy attack
VCO_Decay       500.0

FM_Intensity    0.0
FM_Frequency    100.0
FM_Phase_Reset  1

VCF_Type        0.0
VCF_Cutoff      10000.0
VCF_Resonance   0.0
VCF_Bend        -12.0     # filter sweeps down with envelope
VCF_Env_Time    60.0

Click_Style     0.3
Click_Level     0.8       # strong transient click

Noise_Color     0
Noise_Decay     60.0
Noise_Level     0.05

MIX_VCO         0.95
MIX_Click       0.4
MIX_Noise       -0.1      # tiny noise into VCF for texture
VCA_Decay       500.0
Drive           0.45
Gain            -3.0
VEL_Amount      0.8
Comp            0.3       # compressor glues the transient
VCO_5th         0
```

---

### Dusty Kick

Vintage, lo-fi kick — noise through a low filter gives dusty, roomy character.

```
VCO_Wave        0.2
VCO_Pitch       52.0
VCO_Range       0
VCO_PBend       30.0
VCO_PEnv        40.0
VCO_Decay       600.0

FM_Intensity    0.0
FM_Frequency    100.0
FM_Phase_Reset  1

VCF_Type        0.0
VCF_Cutoff      2500.0    # low cutoff gives muffled character
VCF_Resonance   0.1
VCF_Bend        -8.0
VCF_Env_Time    120.0

Click_Style     0.35
Click_Level     0.5

Noise_Color     0         # Pink
Noise_Decay     120.0
Noise_Level     0.12      # subtle noise body

MIX_VCO         0.75
MIX_Click       0.25
MIX_Noise       -0.35     # noise through filter
VCA_Decay       650.0
Drive           0.35
Gain            -3.0
VEL_Amount      0.7
Comp            0.0
VCO_5th         0
```

---

### Snare

Classic analog snare — oscillator body + noise tail, filter-shaped.

```
VCO_Wave        0.3
VCO_Pitch       180.0     # ~F#3, snare body pitch
VCO_Range       0
VCO_PBend       -12.0     # small upward sweep (tension)
VCO_PEnv        25.0
VCO_Decay       200.0

FM_Intensity    0.0
FM_Frequency    100.0
FM_Phase_Reset  1

VCF_Type        0.45      # near BP for body/crack
VCF_Cutoff      4000.0
VCF_Resonance   0.2
VCF_Bend        -6.0
VCF_Env_Time    80.0

Click_Style     0.5
Click_Level     0.7       # sharp attack transient

Noise_Color     0         # Pink — warm noise tail
Noise_Decay     220.0
Noise_Level     0.75

MIX_VCO         0.2       # VCO mostly direct for crack
MIX_Click       0.35
MIX_Noise       -0.8      # noise mostly through filter
VCA_Decay       350.0
Drive           0.25
Gain            -3.0
VEL_Amount      0.8
Comp            0.0
VCO_5th         0
```

---

### Rimshot

Sharp, percussive rimshot — fast pitch snap, BP filter, blue noise crack.

```
VCO_Wave        0.5
VCO_Pitch       350.0
VCO_Range       0
VCO_PBend       -6.0
VCO_PEnv        8.0       # very fast pitch snap
VCO_Decay       80.0

FM_Intensity    0.15
FM_Frequency    700.0     # adds slight metallic edge
FM_Phase_Reset  1

VCF_Type        0.5       # BP
VCF_Cutoff      5000.0
VCF_Resonance   0.35
VCF_Bend        0.0
VCF_Env_Time    50.0

Click_Style     0.7
Click_Level     0.9       # dominant click attack

Noise_Color     1         # Blue — bright crack
Noise_Decay     40.0
Noise_Level     0.3

MIX_VCO         -0.6      # VCO into filter
MIX_Click       0.7
MIX_Noise       -0.5
VCA_Decay       90.0
Drive           0.2
Gain            -3.0
VEL_Amount      0.9
Comp            0.0
VCO_5th         0
```

---

### Closed Hi-Hat

Tight metallic closed hat — high-range oscillator + blue noise through HP filter.

```
VCO_Wave        0.75
VCO_Pitch       400.0     # High range ×8 = 3200 Hz
VCO_Range       1         # High
VCO_PBend       0.0
VCO_PEnv        5.0
VCO_Decay       80.0

FM_Intensity    0.0
FM_Frequency    100.0
FM_Phase_Reset  1

VCF_Type        1.0       # HP — cut the low end
VCF_Cutoff      7000.0
VCF_Resonance   0.15
VCF_Bend        0.0
VCF_Env_Time    50.0

Click_Style     0.6
Click_Level     0.4

Noise_Color     1         # Blue — bright metallic noise
Noise_Decay     60.0
Noise_Level     0.85

MIX_VCO         0.3       # small VCO for metallic shimmer
MIX_Click       0.2
MIX_Noise       -0.9      # noise through HP filter
VCA_Decay       65.0
Drive           0.15
Gain            -3.0
VEL_Amount      0.7
Comp            0.0
VCO_5th         0
```

---

### Open Hi-Hat

Long metallic open hat — same character as closed but with extended decay.

```
VCO_Wave        0.75
VCO_Pitch       400.0     # High range ×8 = 3200 Hz
VCO_Range       1         # High
VCO_PBend       0.0
VCO_PEnv        5.0
VCO_Decay       500.0     # longer oscillator tail

FM_Intensity    0.0
FM_Frequency    100.0
FM_Phase_Reset  1

VCF_Type        1.0       # HP
VCF_Cutoff      5000.0
VCF_Resonance   0.2
VCF_Bend        0.0
VCF_Env_Time    100.0

Click_Style     0.6
Click_Level     0.3

Noise_Color     1         # Blue
Noise_Decay     700.0     # long noise decay
Noise_Level     0.85

MIX_VCO         0.25
MIX_Click       0.15
MIX_Noise       -0.85
VCA_Decay       700.0
Drive           0.15
Gain            -3.0
VEL_Amount      0.7
Comp            0.0
VCO_5th         0
```

---

### Tom

Pitched analog tom — slow pitch sweep, long decay, clean sine body.

```
VCO_Wave        0.2
VCO_Pitch       95.0      # ~G2, mid tom body
VCO_Range       0
VCO_PBend       18.0      # upward pitch sweep (characteristic tom)
VCO_PEnv        90.0      # slow sweep for tuned feel
VCO_Decay       950.0

FM_Intensity    0.0
FM_Frequency    100.0
FM_Phase_Reset  1

VCF_Type        0.0       # LP — keep the low body
VCF_Cutoff      8000.0
VCF_Resonance   0.1
VCF_Bend        0.0
VCF_Env_Time    100.0

Click_Style     0.3
Click_Level     0.25

Noise_Color     0
Noise_Decay     80.0
Noise_Level     0.0

MIX_VCO         0.9
MIX_Click       0.3
MIX_Noise       0.0
VCA_Decay       900.0
Drive           0.2
Gain            -3.0
VEL_Amount      0.7
Comp            0.0
VCO_5th         0
```

---

### Floor Tom

Deep, warm floor tom — VCO 5th adds resonant warmth to the low body.

```
VCO_Wave        0.15      # near-pure sine
VCO_Pitch       65.0      # ~C2
VCO_Range       0
VCO_PBend       24.0
VCO_PEnv        120.0     # slow sweep for heavy feel
VCO_Decay       1200.0

FM_Intensity    0.0
FM_Frequency    100.0
FM_Phase_Reset  1

VCF_Type        0.0
VCF_Cutoff      6000.0
VCF_Resonance   0.0
VCF_Bend        0.0
VCF_Env_Time    150.0

Click_Style     0.25
Click_Level     0.3

Noise_Color     0
Noise_Decay     80.0
Noise_Level     0.0

MIX_VCO         0.9
MIX_Click       0.3
MIX_Noise       0.0
VCA_Decay       1100.0
Drive           0.2
Gain            -3.0
VEL_Amount      0.6
Comp            0.0
VCO_5th         1         # 5th adds warm lower partial resonance
```

---

### Metallic Perc

Inharmonic metallic hit — heavy FM + BP filter resonance, 5th for bell overtones.

```
VCO_Wave        0.55
VCO_Pitch       200.0     # High range ×8 = 1600 Hz carrier
VCO_Range       1         # High
VCO_PBend       0.0
VCO_PEnv        10.0
VCO_Decay       350.0

FM_Intensity    0.7       # heavy FM = inharmonic spectrum
FM_Frequency    1700.0    # non-integer ratio for metallic feel
FM_Phase_Reset  1

VCF_Type        0.5       # BP — shape the metallic frequency band
VCF_Cutoff      6000.0
VCF_Resonance   0.45
VCF_Bend        0.0
VCF_Env_Time    100.0

Click_Style     0.5
Click_Level     0.3

Noise_Color     1         # Blue
Noise_Decay     80.0
Noise_Level     0.0

MIX_VCO         -0.8      # VCO through filter for resonant shaping
MIX_Click       0.4
MIX_Noise       0.0
VCA_Decay       280.0
Drive           0.2
Gain            -3.0
VEL_Amount      0.7
Comp            0.0
VCO_5th         1         # 5th creates bell-like upper partial
```

---

### Cowbell

Inharmonic FM cowbell — classic analog bell tone with resonant BP character.

```
VCO_Wave        0.6
VCO_Pitch       562.0     # ~C#5
VCO_Range       0
VCO_PBend       0.0
VCO_PEnv        5.0
VCO_Decay       400.0

FM_Intensity    0.5
FM_Frequency    845.0     # ~G#5, non-integer ratio for inharmonic bell
FM_Phase_Reset  1

VCF_Type        0.5       # BP
VCF_Cutoff      3500.0
VCF_Resonance   0.5       # resonant peak for bell character
VCF_Bend        0.0
VCF_Env_Time    200.0

Click_Style     0.6
Click_Level     0.4

Noise_Color     1
Noise_Decay     80.0
Noise_Level     0.0

MIX_VCO         -0.85     # VCO into resonant filter
MIX_Click       0.5
MIX_Noise       0.0
VCA_Decay       500.0
Drive           0.15
Gain            -3.0
VEL_Amount      0.7
Comp            0.0
VCO_5th         1         # 5th = second bell partial, adds tonal richness
```

---

### Clap

Noise-based clap — pink noise through a resonant BP filter, minimal oscillator.

```
VCO_Wave        0.0
VCO_Pitch       200.0
VCO_Range       0
VCO_PBend       0.0
VCO_PEnv        5.0
VCO_Decay       100.0

FM_Intensity    0.0
FM_Frequency    100.0
FM_Phase_Reset  1

VCF_Type        0.5       # BP — shape the clap body
VCF_Cutoff      1800.0
VCF_Resonance   0.35
VCF_Bend        0.0
VCF_Env_Time    60.0

Click_Style     0.55
Click_Level     0.5

Noise_Color     0         # Pink — warm clap tone
Noise_Decay     150.0
Noise_Level     0.9       # noise is the main source

MIX_VCO         0.0       # VCO muted — clap is all noise
MIX_Click       0.6
MIX_Noise       -0.9      # noise through BP filter
VCA_Decay       160.0
Drive           0.3
Gain            -3.0
VEL_Amount      0.85
Comp            0.0
VCO_5th         0
```

---

## DSP Notes

**VCO pitch** — `vco_pitch` is the resting (body) frequency after the pitch
envelope fully decays. At trigger, the pitch starts at `vco_pitch + vco_pbend`
semitones and sweeps back down over `vco_penv` ms. A kick at 55 Hz with +36 st
bend starts at 440 Hz and sweeps to 55 Hz.

**Routing mixer** — each source (VCO, Click, Noise) has a bipolar route
control. Negative values send the source into the VCF bus (pre-filter).
Positive values bypass the filter and go direct to the VCA. At zero the source
is muted. Intermediate values do proportional routing to one bus only —
there is no split routing at intermediate values.

**FM** — the modulator is a free-running sine oscillator. `fm_phase_reset`
causes it to restart at trigger, giving a consistent FM attack timbre.
Depth is quadratic (intensity²) with a maximum of ±24 semitones at full.

**5TH** — adds a pure sine at 3/2 × the VCO frequency (a perfect fifth
above). The fifth runs as a separate phase accumulator and is mixed at
–9 dBr relative to the main oscillator. Inspired by the 5TH switch on the
Vermona drumDing front panel.

**Compressor** — SSL G-Bus style 4:1 VCA compressor with feed-forward peak
detection. Attack scales from 1 ms (light) to 10 ms (heavy), release from
50 ms to 250 ms, both program-dependent. Make-up gain up to +6 dB. Placed
post-drive before the final hard clip.

**Pink noise** — uses the Paul Kellett 3-pole IIR approximation for accurate
–3 dB/octave (1/f) spectrum across the audible range.
