# drumTTing · R1 for S2400

Percussion synthesis with retrigger crossfades (XFade) and optional oversampling (OS2x). All 30 earlier controls remain in place.

[Build and installation](../README.md) · [Measurements R1](drumTTing-resultados.txt)

## Listening test

1. Try Punchy Kick, Metallic Perc or Cowbell from the tables below. Play two quick hits and vary XFade on page 8. At 0 ms the attack is hard. At 0.50 ms the old tail retains its filter as it fades into the new attack. Try 0 ms on both hats. The 1.50 ms maximum matches the shortest click decay by design.
2. Toggle OS2x on Metallic Perc between hits, as switching resets the oversampling filter. OS2x doubles the processing rate for the oscillator, FM, fifth, filter and Drive. Noise and click stay at the original rate. A 33-tap downsampling filter before Comp and Clip adds about eight samples of delay. OS2x defaults to off.
3. Isolate MixOsc, MixClk and MixN. Negative values route the source through the filter, zero mutes it and positive values feed the amp directly. Set MixClk and ClkLvl to 1 and the other mixes to zero. Compare Click at 0, 0.5 and 1 for a low thump, wood tap and noisy attack.
4. Trigger different MIDI pitches at equal velocity. Pitch, Range, Oct and modulation determine tuning. FMrst controls FM phase reset.

## Panel

| Page | A | B | C | D |
|---|---|---|---|---|
| 1 | Wave | Oct | Pitch | Range |
| 2 | PBend | PEnv | OscDec | Fifth |
| 3 | FMamt | FMfreq | FMrst | FType |
| 4 | Cutoff | Reso | FBend | FTime |
| 5 | Click | ClkLvl | NColor | NDec |
| 6 | NLevel | MixOsc | MixClk | MixN |
| 7 | VcaDec | Drive | Gain | Vel |
| 8 | Comp | Clip | XFade | OS2x |

## Starting patches

The first 30 controls keep their positions and values. For binary options, 0 means Low, Off or Pink and 1 means High, On or Blue. XFade defaults to 0.50 ms and OS2x to 0.

| Control | Kick | Punchy Kick | Dusty Kick |
|---|---|---|---|
| Wave | 0.25 | 0.2 | 0.2 |
| Oct | 0 | 0 | 0 |
| Pitch | 55 | 50 | 52 |
| Range | 0 | 0 | 0 |
| PBend | 36 | 40 | 30 |
| PEnv | 45 | 30 | 40 |
| OscDec | 700 | 500 | 600 |
| Fifth | 0 | 0 | 0 |
| FMamt | 0 | 0 | 0 |
| FMfreq | 100 | 100 | 100 |
| FMrst | 1 | 1 | 1 |
| FType | 0 | 0 | 0 |
| Cutoff | 12000 | 10000 | 2500 |
| Reso | 0.1 | 0 | 0.1 |
| FBend | 0 | -12 | -8 |
| FTime | 100 | 60 | 120 |
| Click | 0.4 | 0.3 | 0.35 |
| ClkLvl | 0.6 | 0.8 | 0.5 |
| NColor | 0 | 0 | 0 |
| NDec | 80 | 60 | 120 |
| NLevel | 0 | 0.05 | 0.12 |
| MixOsc | 0.9 | 0.95 | 0.75 |
| MixClk | 0.25 | 0.4 | 0.25 |
| MixN | 0 | -0.1 | -0.35 |
| VcaDec | 700 | 500 | 650 |
| Drive | 0.3 | 0.45 | 0.35 |
| Gain | -3 | -3 | -3 |
| Vel | 0.7 | 0.8 | 0.7 |
| Comp | 0 | 0.3 | 0 |
| Clip | 0 | 0.1 | 0.08 |

| Control | Snare | Rimshot | Closed Hat |
|---|---|---|---|
| Wave | 0.3 | 0.5 | 0.75 |
| Oct | 0 | 0 | 0 |
| Pitch | 180 | 350 | 400 |
| Range | 0 | 0 | 1 |
| PBend | -12 | -6 | 0 |
| PEnv | 25 | 8 | 5 |
| OscDec | 200 | 80 | 80 |
| Fifth | 0 | 0 | 0 |
| FMamt | 0 | 0.15 | 0 |
| FMfreq | 100 | 700 | 100 |
| FMrst | 1 | 1 | 1 |
| FType | 0.45 | 0.5 | 1 |
| Cutoff | 4000 | 5000 | 7000 |
| Reso | 0.2 | 0.35 | 0.15 |
| FBend | -6 | 0 | 0 |
| FTime | 80 | 50 | 50 |
| Click | 0.5 | 0.7 | 0.6 |
| ClkLvl | 0.7 | 0.9 | 0.4 |
| NColor | 0 | 1 | 1 |
| NDec | 220 | 40 | 60 |
| NLevel | 0.75 | 0.3 | 0.85 |
| MixOsc | 0.2 | -0.6 | 0.3 |
| MixClk | 0.35 | 0.7 | 0.2 |
| MixN | -0.8 | -0.5 | -0.9 |
| VcaDec | 350 | 90 | 65 |
| Drive | 0.25 | 0.2 | 0.15 |
| Gain | -3 | -3 | -3 |
| Vel | 0.8 | 0.9 | 0.7 |
| Comp | 0 | 0 | 0 |
| Clip | 0.05 | 0.1 | 0 |

| Control | Open Hat | Tom | Floor Tom |
|---|---|---|---|
| Wave | 0.75 | 0.2 | 0.15 |
| Oct | 0 | 0 | -1 |
| Pitch | 400 | 95 | 65 |
| Range | 1 | 0 | 0 |
| PBend | 0 | 18 | 24 |
| PEnv | 5 | 90 | 120 |
| OscDec | 500 | 950 | 1200 |
| Fifth | 0 | 0 | 1 |
| FMamt | 0 | 0 | 0 |
| FMfreq | 100 | 100 | 100 |
| FMrst | 1 | 1 | 1 |
| FType | 1 | 0 | 0 |
| Cutoff | 5000 | 8000 | 6000 |
| Reso | 0.2 | 0.1 | 0 |
| FBend | 0 | 0 | 0 |
| FTime | 100 | 100 | 150 |
| Click | 0.6 | 0.3 | 0.25 |
| ClkLvl | 0.3 | 0.25 | 0.3 |
| NColor | 1 | 0 | 0 |
| NDec | 700 | 80 | 80 |
| NLevel | 0.85 | 0 | 0 |
| MixOsc | 0.25 | 0.9 | 0.9 |
| MixClk | 0.15 | 0.3 | 0.3 |
| MixN | -0.85 | 0 | 0 |
| VcaDec | 700 | 900 | 1100 |
| Drive | 0.15 | 0.2 | 0.2 |
| Gain | -3 | -3 | -3 |
| Vel | 0.7 | 0.7 | 0.6 |
| Comp | 0 | 0 | 0 |
| Clip | 0 | 0 | 0 |

| Control | Metallic Perc | Cowbell | Clap |
|---|---|---|---|
| Wave | 0.55 | 0.6 | 0 |
| Oct | 0 | 0 | 0 |
| Pitch | 200 | 562 | 200 |
| Range | 1 | 0 | 0 |
| PBend | 0 | 0 | 0 |
| PEnv | 10 | 5 | 5 |
| OscDec | 350 | 400 | 100 |
| Fifth | 1 | 1 | 0 |
| FMamt | 0.7 | 0.5 | 0 |
| FMfreq | 1700 | 845 | 100 |
| FMrst | 1 | 1 | 1 |
| FType | 0.5 | 0.5 | 0.5 |
| Cutoff | 6000 | 3500 | 1800 |
| Reso | 0.45 | 0.5 | 0.35 |
| FBend | 0 | 0 | 0 |
| FTime | 100 | 200 | 60 |
| Click | 0.5 | 0.6 | 0.55 |
| ClkLvl | 0.3 | 0.4 | 0.5 |
| NColor | 1 | 1 | 0 |
| NDec | 80 | 80 | 150 |
| NLevel | 0 | 0 | 0.9 |
| MixOsc | -0.8 | -0.85 | 0 |
| MixClk | 0.4 | 0.5 | 0.6 |
| MixN | 0 | 0 | -0.9 |
| VcaDec | 280 | 500 | 160 |
| Drive | 0.2 | 0.15 | 0.3 |
| Gain | -3 | -3 | -3 |
| Vel | 0.7 | 0.7 | 0.85 |
| Comp | 0 | 0 | 0 |
| Clip | 0.05 | 0.08 | 0.12 |

## Design and verification

Two Linux ARM64 builds were identical. QEMU checks at 44.1 and 48 kHz covered all twelve patches, sample-accurate triggering, MIDI pitch independence and equivalence between two hits in one block and the same events across two blocks. All three routing controls produced sound on either side of zero and silence in the middle. An instrumented copy covered allocation failure and retry.

The table shows the mean absolute jump from the previous sample to the trigger sample over twelve retriggers at 48 kHz. This includes the sound’s own noise and cannot measure perceived clicking in isolation.

| Preset | XFade 0 ms | XFade 0.50 ms |
|---|---|---|
| Kick | 0.54266 | 0.02663 |
| Punchy Kick | 0.68859 | 0.05320 |
| Dusty Kick | 1.07561 | 0.00116 |
| Snare | 0.20585 | 0.02529 |
| Rimshot | 0.64155 | 0.12049 |
| Closed Hat | 0.51507 | 0.77652 |
| Open Hat | 0.45088 | 0.62249 |
| Tom | 0.60453 | 0.00450 |
| Floor Tom | 0.51833 | 0.00090 |
| Metallic Perc | 1.10288 | 0.11316 |
| Cowbell | 0.36544 | 0.01212 |
| Clap | 0.41690 | 0.04180 |

The fifth fades from 90% of Nyquist to silence at Nyquist. At 48 kHz with an 18 kHz fundamental, the 21 kHz alias fell from −22.61 dBFS previously to −106.64 dBFS in R1. At 10 kHz with Drive at 0.8, OS2x reduced the 18 kHz component from −24.43 to −71.53 dBFS. With 6 kHz FM at 0.5 depth, the 12 kHz component fell from −27.41 to −41.05 dBFS. These spot measurements can include musical FM sidebands.

In the [measurement log](drumTTing-resultados.txt), KIT follows table order starting at zero. jump and peak compare hard and crossfaded attacks. FOLD lists the previous version, normal R1 and R1 with OS2x. Reference ARM64 SHA-256 `5c232e3381f3487707f0b0c3cd6aea91d5d3ad0f6db8b7cdce662f7de3ea25b3`.

The panel, sound and OS2x processing cost still need checking on the card.

Base revision [TTplugs/drumTTing](https://github.com/TTplugs/drumTTing/tree/6edaf3051033efee23e68ac3b2e02498eb9e3a6d).
