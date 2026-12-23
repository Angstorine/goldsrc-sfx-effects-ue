# GoldSrc Audio Effects for Unreal Engine 4.27

An Unreal Engine 4.27 plugin that brings the distinctive audio processing of the GoldSrc engine to Unreal projects. It includes the original 29 `env_sound` room presets, engine-style resampling, and a configurable **GoldSrc Audio Trigger** that enables the effect while the local player is inside a volume.

## Inspiration and Project Foundation

This project is inspired by and based on **[GoldSrc DSP by chelovek-jpeg](https://github.com/chelovek-jpeg/goldsrc-dsp)**, a VST3/FL Studio effect that recreates the GoldSrc room DSP and resampler.

The Unreal port keeps the original DSP algorithms and coefficient tables, while replacing the VST3 host integration and editor interface with native Unreal Engine submix effects, Blueprint-accessible settings, and trigger-volume support.

**[Showcase](https://youtu.be/tD37AmTa638)**

## Features

- All **29 GoldSrc room presets**, from `Off` and `Generic` to `Water`, `Cavern`, and `Weirdo`.
- GoldSrc reverb, mono delay, stereo delay, amplitude modulation, and low-pass filtering.
- GoldSrc Release and **Half-Life Alpha 0.52** processing paths.
- Source-rate emulation: native, 44100 Hz, 22050 Hz, and 11025 Hz.
- Native, 16-bit, and 8-bit sample-depth modes.
- Optional game-style mono conversion and TPDF dithering.
- Wet/dry mix and smoothed effect intensity.
- A Blueprintable **GoldSrc Audio Trigger** based on `ATriggerBox`.
- Configurable fade-in and fade-out times.
- Runtime Blueprint functions for activation, deactivation, routing, and settings updates.
- Standalone submix effect assets for use without a trigger.

## Room Presets

| Category | Presets |
| --- | --- |
| General | Off, Generic |
| Metal | Small, Medium, Large |
| Tunnel | Small, Medium, Large |
| Chamber | Small, Medium, Large |
| Bright | Small, Medium, Large |
| Water | Water 1, Water 2, Water 3 |
| Concrete | Small, Medium, Large |
| Big | Big 1, Big 2, Big 3 |
| Cavern | Small, Medium, Large |
| Weirdo | Weirdo 1, Weirdo 2, Weirdo 3 |

Every preset can also be overridden with nine manual room parameters: low-pass, amplitude modulation, reverb size, reverb reflections, reverb low-pass, delay, delay feedback, delay low-pass, and stereo delay.

## Requirements

- **Unreal Engine 4.27**
- **Windows x64**
- **Visual Studio 2019** with the *Desktop development with C++* workload
- An Unreal project using the Audio Mixer

## Installation in an Existing Project

1. Close the Unreal Editor.
2. Copy `Plugins/GoldSrcAudio` into the `Plugins` directory of your UE 4.27 project.
3. Generate the project files from your `.uproject` file.
4. Build the project with Visual Studio 2019.
5. Open the project and make sure **GoldSrc Audio Effects** is enabled under **Edit > Plugins > Audio**.

## Quick Start: GoldSrc Audio Trigger

### 1. Create a Sound Submix

In the Content Browser, create **Sounds > Mix > Sound Submix**.

The submix is the audio route processed by the plugin. You do not need to add an effect to its effect chain manually when using `GoldSrc Audio Trigger`; the trigger creates and removes its runtime effect automatically.

### 2. Route Sounds to the Submix

Open each Sound Wave or Sound Cue that you want to process and assign the new submix to its **Sound Submix** property. Save the sound assets.

Sounds that are not routed to this submix will not pass through the effect.

### 3. Place the Trigger

In the level editor, open **Place Actors**, search for **Gold Src Audio Trigger**, and drag it into the level.

Select the trigger and configure:

- **Target Submix** — the Sound Submix created above.
- **Room Preset** — the desired GoldSrc environment.
- **Override Room Parameters** — enables manual DSP settings.
- **Fade In Time** and **Fade Out Time** — transition duration in seconds.
- **Only Player Pawns** — restricts activation to the locally controlled player pawn.
- **Brush Settings / Box Extent** — the size of the activation volume.

### 4. Test in PIE

Start Play-In-Editor and walk into the volume. The effect fades in when the player enters and fades out after the player leaves.

The trigger is **listener-based**: it processes sounds already routed to the selected submix while the listener is inside. It does not automatically reroute sound sources based on their world positions.

## Blueprint API

`GoldSrc Audio Trigger` exposes the following functions:

- `Activate Effect`
- `Deactivate Effect`
- `Apply Effect Settings`
- `Set Target Submix`
- `Is Listener Inside`

`Gold Src Submix Effect Preset` exposes:

- `Set Settings`
- `Set Amount`

## Using the Effect Without a Trigger

1. Create **Sounds > Effects > Submix Effect Preset**.
2. Select **Gold Src Submix Effect Preset**.
3. Add the preset to the **Submix Effect Chain** of a Sound Submix.
4. Configure the preset directly or control it through Blueprint.

Stereo channels are processed by the GoldSrc DSP. Additional channels in a multichannel submix are passed through unchanged. If several triggers use the same submix simultaneously, their runtime effects form a sequential processing chain.

## Repository Layout

```text
GitSource/
├── GoldSrcAudioValidation.uproject  # Local UE build-validation project
├── Plugins/
│   └── GoldSrcAudio/
│       ├── GoldSrcAudio.uplugin
│       ├── LICENSE
│       ├── LICENSE-MIT
│       └── Source/GoldSrcAudio/
│           ├── Public/              # Unreal API, settings, and trigger actor
│           └── Private/
│               ├── DSP/             # GoldSrc DSP and resampling core
│               └── ...              # Submix and trigger implementation
├── Source/                          # Minimal validation game module
└── Tests/                           # DSP smoke test and build scripts
```

## Validation

The plugin has been compiled with Unreal Engine 4.27 and Visual Studio 2019 in both configurations:

- **UE4Editor Development Win64**
- **Development Game Win64**

The standalone DSP smoke test covers **696 configurations**, runtime preset changes, mono input, and bit-transparent bypass for the native `Off` preset.

## License

This project is distributed under **GPL-3.0-or-later**, preserving the licensing of the original DSP project.

See [LICENSE](Plugins/GoldSrcAudio/LICENSE) and [LICENSE-MIT](Plugins/GoldSrcAudio/LICENSE-MIT) for the included license notices.

## Acknowledgments

- **[chelovek-jpeg/goldsrc-dsp](https://github.com/chelovek-jpeg/goldsrc-dsp)** — the inspiration and foundation of this Unreal Engine port, including its GoldSrc DSP implementation, preset tables, and resampling behavior.
- The original GoldSrc audio system and its distinctive `env_sound` environments.

## RoadMap

- More engine version support 
- New Showcase 
- Project template Update 
- Video Tutorial 
- PDF Manual 
- Bug Fixes 
