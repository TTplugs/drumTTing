# drumTTing · LV2 for S2400

Percussion synth with oscillator, click and noise sources. XFade smooths retriggers and OS2x enables oversampling. The first 30 controls keep their positions.

[Panel and listening guide](docs/drumTTing.md) · [R1 measurements](docs/drumTTing-resultados.txt)

> Some Rimshot and Clap settings reached the output limit. Turn the level down before trying them.

## S2400 CPU1

**[Download drumTTing for ARM64](https://github.com/TTplugs/drumTTing/releases/download/s2400-cpu1/drumTTing-S2400-CPU1-ARM64.zip)**

The engine stops recalculating settled control values until a control changes.

The ARM64 builds matched the previous release bit for bit in the audio tests at 44.1 and 48 kHz under QEMU. Actual CPU savings depend on the project and have not been measured on the S2400 DSP card.

## Build and install

On ARM64 Linux, install GNU Make, GCC, G++, pkg-config and the LV2 development headers. Run the following command from a clean checkout.

```sh
make -j1 all
```

The `.lv2` folders are in the project root. Copy each complete plugin folder to the card’s plugin directory, including the `.so` library, `manifest.ttl` and the other `.ttl` file. Move previous versions outside the scan path to avoid duplicate URIs. Rescan the plugins and start at low volume.

## Verification

The R1 ARM64 builds were tested under QEMU at 44.1 and 48 kHz. See the listening guides for settings and measurements. The panel, sound and CPU load still need checking on a physical S2400.

[Previous README](https://github.com/TTplugs/drumTTing/blob/6edaf3051033efee23e68ac3b2e02498eb9e3a6d/README.md)
