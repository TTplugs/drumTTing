> **WIP:** drumTTing is an early S2400-focused LV2 instrument prototype inspired by the Vermona drumDing analog percussion voice.

# drumTTing for S2400

drumTTing is an original monophonic analog-style percussion voice for the Isla Instruments S2400 DSP Card. It is not an emulation of any commercial instrument and uses no third-party samples, branding, panel artwork, GUI framework, JUCE, VST, or CLAP code.

## S2400 Scope

- LV2 instrument.
- aarch64 / ARM64 Linux.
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

```text
drumTTing.lv2
```

The binary should report as an aarch64 shared object on the native ARM64 VM:

```bash
file drumTTing.lv2/drumTTing.so
```

Optional validators are used only if installed:

```bash
lv2_validate drumTTing.lv2/manifest.ttl drumTTing.lv2/drumTTing.ttl
lv2lint -Mpack urn:asier:lv2:drumtting
```

## Parameters

VCO:

- `vco_wave`: sine-like to saturated square-like shaping.
- `vco_pitch`: 20 Hz to 5000 Hz, the resting body frequency.
- `vco_range`: Low or High (×8 multiplier).
- `vco_pbend`: pitch envelope amount, -48 to +48 semitones.
- `vco_penv`: pitch envelope decay time.
- `vco_decay`: VCO source decay before the routing mixer.

FM:

- `fm_intensity`: bounded pitch FM depth, max ±24 semitones.
- `fm_frequency`: FM sine frequency.
- `fm_phase_reset`: reset FM phase on trigger.

VCF:

- `vcf_type`: continuous morph low-pass to band-pass to high-pass.
- `vcf_cutoff`, `vcf_resonance`.
- `vcf_bend`, `vcf_env_time`.

Click and noise:

- `click_style`, `click_level`.
- `noise_color`: Pink or Blue.
- `noise_decay`, `noise_level`.

Routing mixer:

- `mix_vco`, `mix_click`, `mix_noise`.
- Negative values route to the VCF bus.
- Zero mutes the source.
- Positive values route directly to the VCA bus.

Output:

- `vca_decay`, `drive`, `gain`, `vel_amount`.

FX:

- `comp`: SSL-style single-knob bus compressor (4:1, auto attack/release).
- `vco_5th`: adds a perfect-fifth sine sub-oscillator (3/2 × VCO frequency).

## Starting Recipes

All recipes list the full 28-parameter state in port order.

Kick:

- `vco_wave`: `0.25`
- `vco_pitch`: `55`
- `vco_range`: `Low`
- `vco_pbend`: `36`
- `vco_penv`: `45`
- `vco_decay`: `700`
- `fm_intensity`: `0.0`
- `fm_frequency`: `100`
- `fm_phase_reset`: `On`
- `vcf_type`: `0.0`
- `vcf_cutoff`: `12000`
- `vcf_resonance`: `0.1`
- `vcf_bend`: `0`
- `vcf_env_time`: `100`
- `click_style`: `0.4`
- `click_level`: `0.6`
- `noise_color`: `Pink`
- `noise_decay`: `80`
- `noise_level`: `0.0`
- `mix_vco`: `0.9`
- `mix_click`: `0.25`
- `mix_noise`: `0.0`
- `vca_decay`: `700`
- `drive`: `0.3`
- `gain`: `-3`
- `vel_amount`: `0.7`
- `comp`: `0.0`
- `vco_5th`: `Off`

Punchy Kick:

- `vco_wave`: `0.2`
- `vco_pitch`: `50`
- `vco_range`: `Low`
- `vco_pbend`: `40`
- `vco_penv`: `30`
- `vco_decay`: `500`
- `fm_intensity`: `0.0`
- `fm_frequency`: `100`
- `fm_phase_reset`: `On`
- `vcf_type`: `0.0`
- `vcf_cutoff`: `10000`
- `vcf_resonance`: `0.0`
- `vcf_bend`: `-12`
- `vcf_env_time`: `60`
- `click_style`: `0.3`
- `click_level`: `0.8`
- `noise_color`: `Pink`
- `noise_decay`: `60`
- `noise_level`: `0.05`
- `mix_vco`: `0.95`
- `mix_click`: `0.4`
- `mix_noise`: `-0.1`
- `vca_decay`: `500`
- `drive`: `0.45`
- `gain`: `-3`
- `vel_amount`: `0.8`
- `comp`: `0.3`
- `vco_5th`: `Off`

Dusty Kick:

- `vco_wave`: `0.2`
- `vco_pitch`: `52`
- `vco_range`: `Low`
- `vco_pbend`: `30`
- `vco_penv`: `40`
- `vco_decay`: `600`
- `fm_intensity`: `0.0`
- `fm_frequency`: `100`
- `fm_phase_reset`: `On`
- `vcf_type`: `0.0`
- `vcf_cutoff`: `2500`
- `vcf_resonance`: `0.1`
- `vcf_bend`: `-8`
- `vcf_env_time`: `120`
- `click_style`: `0.35`
- `click_level`: `0.5`
- `noise_color`: `Pink`
- `noise_decay`: `120`
- `noise_level`: `0.12`
- `mix_vco`: `0.75`
- `mix_click`: `0.25`
- `mix_noise`: `-0.35`
- `vca_decay`: `650`
- `drive`: `0.35`
- `gain`: `-3`
- `vel_amount`: `0.7`
- `comp`: `0.0`
- `vco_5th`: `Off`

Snare:

- `vco_wave`: `0.3`
- `vco_pitch`: `180`
- `vco_range`: `Low`
- `vco_pbend`: `-12`
- `vco_penv`: `25`
- `vco_decay`: `200`
- `fm_intensity`: `0.0`
- `fm_frequency`: `100`
- `fm_phase_reset`: `On`
- `vcf_type`: `0.45`
- `vcf_cutoff`: `4000`
- `vcf_resonance`: `0.2`
- `vcf_bend`: `-6`
- `vcf_env_time`: `80`
- `click_style`: `0.5`
- `click_level`: `0.7`
- `noise_color`: `Pink`
- `noise_decay`: `220`
- `noise_level`: `0.75`
- `mix_vco`: `0.2`
- `mix_click`: `0.35`
- `mix_noise`: `-0.8`
- `vca_decay`: `350`
- `drive`: `0.25`
- `gain`: `-3`
- `vel_amount`: `0.8`
- `comp`: `0.0`
- `vco_5th`: `Off`

Rimshot:

- `vco_wave`: `0.5`
- `vco_pitch`: `350`
- `vco_range`: `Low`
- `vco_pbend`: `-6`
- `vco_penv`: `8`
- `vco_decay`: `80`
- `fm_intensity`: `0.15`
- `fm_frequency`: `700`
- `fm_phase_reset`: `On`
- `vcf_type`: `0.5`
- `vcf_cutoff`: `5000`
- `vcf_resonance`: `0.35`
- `vcf_bend`: `0`
- `vcf_env_time`: `50`
- `click_style`: `0.7`
- `click_level`: `0.9`
- `noise_color`: `Blue`
- `noise_decay`: `40`
- `noise_level`: `0.3`
- `mix_vco`: `-0.6`
- `mix_click`: `0.7`
- `mix_noise`: `-0.5`
- `vca_decay`: `90`
- `drive`: `0.2`
- `gain`: `-3`
- `vel_amount`: `0.9`
- `comp`: `0.0`
- `vco_5th`: `Off`

Closed Hat:

- `vco_wave`: `0.75`
- `vco_pitch`: `400`
- `vco_range`: `High`
- `vco_pbend`: `0`
- `vco_penv`: `5`
- `vco_decay`: `80`
- `fm_intensity`: `0.0`
- `fm_frequency`: `100`
- `fm_phase_reset`: `On`
- `vcf_type`: `1.0`
- `vcf_cutoff`: `7000`
- `vcf_resonance`: `0.15`
- `vcf_bend`: `0`
- `vcf_env_time`: `50`
- `click_style`: `0.6`
- `click_level`: `0.4`
- `noise_color`: `Blue`
- `noise_decay`: `60`
- `noise_level`: `0.85`
- `mix_vco`: `0.3`
- `mix_click`: `0.2`
- `mix_noise`: `-0.9`
- `vca_decay`: `65`
- `drive`: `0.15`
- `gain`: `-3`
- `vel_amount`: `0.7`
- `comp`: `0.0`
- `vco_5th`: `Off`

Open Hat:

- `vco_wave`: `0.75`
- `vco_pitch`: `400`
- `vco_range`: `High`
- `vco_pbend`: `0`
- `vco_penv`: `5`
- `vco_decay`: `500`
- `fm_intensity`: `0.0`
- `fm_frequency`: `100`
- `fm_phase_reset`: `On`
- `vcf_type`: `1.0`
- `vcf_cutoff`: `5000`
- `vcf_resonance`: `0.2`
- `vcf_bend`: `0`
- `vcf_env_time`: `100`
- `click_style`: `0.6`
- `click_level`: `0.3`
- `noise_color`: `Blue`
- `noise_decay`: `700`
- `noise_level`: `0.85`
- `mix_vco`: `0.25`
- `mix_click`: `0.15`
- `mix_noise`: `-0.85`
- `vca_decay`: `700`
- `drive`: `0.15`
- `gain`: `-3`
- `vel_amount`: `0.7`
- `comp`: `0.0`
- `vco_5th`: `Off`

Tom:

- `vco_wave`: `0.2`
- `vco_pitch`: `95`
- `vco_range`: `Low`
- `vco_pbend`: `18`
- `vco_penv`: `90`
- `vco_decay`: `950`
- `fm_intensity`: `0.0`
- `fm_frequency`: `100`
- `fm_phase_reset`: `On`
- `vcf_type`: `0.0`
- `vcf_cutoff`: `8000`
- `vcf_resonance`: `0.1`
- `vcf_bend`: `0`
- `vcf_env_time`: `100`
- `click_style`: `0.3`
- `click_level`: `0.25`
- `noise_color`: `Pink`
- `noise_decay`: `80`
- `noise_level`: `0.0`
- `mix_vco`: `0.9`
- `mix_click`: `0.3`
- `mix_noise`: `0.0`
- `vca_decay`: `900`
- `drive`: `0.2`
- `gain`: `-3`
- `vel_amount`: `0.7`
- `comp`: `0.0`
- `vco_5th`: `Off`

Floor Tom:

- `vco_wave`: `0.15`
- `vco_pitch`: `65`
- `vco_range`: `Low`
- `vco_pbend`: `24`
- `vco_penv`: `120`
- `vco_decay`: `1200`
- `fm_intensity`: `0.0`
- `fm_frequency`: `100`
- `fm_phase_reset`: `On`
- `vcf_type`: `0.0`
- `vcf_cutoff`: `6000`
- `vcf_resonance`: `0.0`
- `vcf_bend`: `0`
- `vcf_env_time`: `150`
- `click_style`: `0.25`
- `click_level`: `0.3`
- `noise_color`: `Pink`
- `noise_decay`: `80`
- `noise_level`: `0.0`
- `mix_vco`: `0.9`
- `mix_click`: `0.3`
- `mix_noise`: `0.0`
- `vca_decay`: `1100`
- `drive`: `0.2`
- `gain`: `-3`
- `vel_amount`: `0.6`
- `comp`: `0.0`
- `vco_5th`: `On`

Metallic Perc:

- `vco_wave`: `0.55`
- `vco_pitch`: `200`
- `vco_range`: `High`
- `vco_pbend`: `0`
- `vco_penv`: `10`
- `vco_decay`: `350`
- `fm_intensity`: `0.7`
- `fm_frequency`: `1700`
- `fm_phase_reset`: `On`
- `vcf_type`: `0.5`
- `vcf_cutoff`: `6000`
- `vcf_resonance`: `0.45`
- `vcf_bend`: `0`
- `vcf_env_time`: `100`
- `click_style`: `0.5`
- `click_level`: `0.3`
- `noise_color`: `Blue`
- `noise_decay`: `80`
- `noise_level`: `0.0`
- `mix_vco`: `-0.8`
- `mix_click`: `0.4`
- `mix_noise`: `0.0`
- `vca_decay`: `280`
- `drive`: `0.2`
- `gain`: `-3`
- `vel_amount`: `0.7`
- `comp`: `0.0`
- `vco_5th`: `On`

Cowbell:

- `vco_wave`: `0.6`
- `vco_pitch`: `562`
- `vco_range`: `Low`
- `vco_pbend`: `0`
- `vco_penv`: `5`
- `vco_decay`: `400`
- `fm_intensity`: `0.5`
- `fm_frequency`: `845`
- `fm_phase_reset`: `On`
- `vcf_type`: `0.5`
- `vcf_cutoff`: `3500`
- `vcf_resonance`: `0.5`
- `vcf_bend`: `0`
- `vcf_env_time`: `200`
- `click_style`: `0.6`
- `click_level`: `0.4`
- `noise_color`: `Blue`
- `noise_decay`: `80`
- `noise_level`: `0.0`
- `mix_vco`: `-0.85`
- `mix_click`: `0.5`
- `mix_noise`: `0.0`
- `vca_decay`: `500`
- `drive`: `0.15`
- `gain`: `-3`
- `vel_amount`: `0.7`
- `comp`: `0.0`
- `vco_5th`: `On`

Clap:

- `vco_wave`: `0.0`
- `vco_pitch`: `200`
- `vco_range`: `Low`
- `vco_pbend`: `0`
- `vco_penv`: `5`
- `vco_decay`: `100`
- `fm_intensity`: `0.0`
- `fm_frequency`: `100`
- `fm_phase_reset`: `On`
- `vcf_type`: `0.5`
- `vcf_cutoff`: `1800`
- `vcf_resonance`: `0.35`
- `vcf_bend`: `0`
- `vcf_env_time`: `60`
- `click_style`: `0.55`
- `click_level`: `0.5`
- `noise_color`: `Pink`
- `noise_decay`: `150`
- `noise_level`: `0.9`
- `mix_vco`: `0.0`
- `mix_click`: `0.6`
- `mix_noise`: `-0.9`
- `vca_decay`: `160`
- `drive`: `0.3`
- `gain`: `-3`
- `vel_amount`: `0.85`
- `comp`: `0.0`
- `vco_5th`: `Off`
