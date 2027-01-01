# Raw Audio Driver

A minimal C program that generates raw PCM audio samples (16-bit signed, little-endian, 44100 Hz) without external audio libraries and streams them directly to `stdout`.

## Features
* **V1 (`play_square_wave`)**: Simple square wave using modulo arithmetic (`i % period`).
* **V2 (`play_sinusoidal_wave`)**: Sinusoidal wave using floating-point phase accumulation and `sin()`.
* **V3 (`play_standard_audio_output`)**: Square wave using a 32-bit fixed-point phase accumulator (zero floats/divisions in the audio loop).

## Build & Run
Compile with `make` (or `gcc`) and pipe the output directly to ALSA's `aplay`:

```bash
gcc -Wall -Wextra -std=gnu11 -Iinclude src/*.c -o build/main -lm
./build/main | aplay -q -f S16_LE -r 44100
```

> **Note:** The interactive menu and errors are printed to `stderr`, keeping `stdout` strictly for raw audio bytes.

## Usage
Once running, enter commands in the following format:

```text
V[1|2|3] <duration> <note1> [note2] ... [note10]
```

* **Duration**: between `0.1` and `5.0` seconds per note
* **Supported notes**: `DO`, `RE`, `MI`, `FA`, `SOL`, `LA`, `SI`
* **Quit**: type `exit`

### Example
```text
> V2 0.5 DO RE MI FA SOL LA SI
```