# The speech test

Settings > Extras > Advanced > Speech test, on the big puck only. You speak for up to 20 seconds, Jonemo writes down what he heard, and a word that is wrong is tapped and typed again, or held to erase it.
It is there to try out how well speech recognition works on this chip. Nothing that is said or typed there is kept or sent, and no wallet is made of it.

## Two programs

The recognizer needs nearly all of the memory, and its licence (GPL-3.0) covers the whole program it is built into. Jonemo's own program holds Espressif's closed Wi-Fi libraries, which don't go together with that. So the speech test is a program of its own, with no Wi-Fi in it:

- `main/speech_get.c`, in Jonemo's program, gets three files over Wi-Fi from `release/speech` (about 10 MB), checks the SHA-256 of each against `main/speech_files.h`, which is built in, and restarts into the speech test. A file with one wrong bit is never started.
- `main/start.c` here starts the screen, the touch and the recognizer. Leaving, a crash or a power cut all lead back to Jonemo: the program never tells the bootloader that it runs well, so the bootloader goes back by itself.

Where the files lie (`main/place.h`): the program in the app slot that isn't running, the model behind it and on in the 3.9 MB after the settings that nothing uses. The settings and a kept seed aren't touched. A new version of Jonemo writes over a part of it; the page then gets that part again.

## What is in it

| Part | From | Licence |
|---|---|---|
| components/tinyasr, the recognizer | github.com/lokutor-ai/oido, tag v2.0.0, commit bb53245b1376af080497c6270a62afc68a738640, folder esp32/components/tinyasr, copied unchanged, with the LICENSE and NOTICE of the repository beside it (HASHES.sha256) | GPL-3.0 |
| oido_v2a.tnm, the model | the same commit, models/ | CC-BY-SA-4.0, from NVIDIA's stt_en_conformer_ctc_small (CC-BY-4.0), see NOTICE |
| oido_v2.tlm, the language model | the same commit, models/ | CC-BY-4.0 |
| main/ | written for this | GPL-3.0 as a part of this program |

Later commits of that repository put the model files under a licence for non-commercial use only, and say that copies from before keep theirs. So the tag matters: don't move to a later one without reading its licences.

`main/words.c` is ours: for Mnemonic and Story it lets only words of a list be heard (the 2,048 of BIP-39, or those that a story can hold, `tools/speech_words.mjs`) and finds the most likely row of them.

## How well it hears

Measured on a computer with the same code, on 36 recordings made by three computer voices (American, British, and one that copies a foreign accent), half of them with an echo and noise laid over them. Words wrong:

| | clean | with noise |
|---|---|---|
| everyday sentences, Any words | 10 % | 14 % |
| 12 words of a mnemonic, Any words | 33 % | 46 % |
| the same, Mnemonic | 19 % | 28 % |
| a story, Any words | 35 % | 51 % |
| the same, Story | 26 % | 29 % |

It hangs on the voice: with Mnemonic the British one had none of 48 words wrong, the foreign one 22. Few recordings and no real voices, so take it as a first idea.

How long it takes is an estimate: about 0.7 to 0.8 of the time that was spoken. The recognizer's makers measured 0.72 on a board with this chip, with speech coming in pieces; here it reads all of it at the end, and the instructions counted on an emulated chip come to the same.

## Build and check

    . $IDF_PATH/export.sh                                    # ESP-IDF v5.4.2
    idf.py -B build -D SDKCONFIG=build/sdkconfig -D SDKCONFIG_DEFAULTS="../sdkconfig.defaults;sdkconfig.defaults" -D IDF_TARGET=esp32s3 build
    cp build/jonemo-speech.bin ../release/speech/jonemo-speech-1.bin      # a new number for each new program
    cd .. && node tools/speech_files.mjs > main/speech_files.h           # and then Jonemo's own program

- `test/host`: `make get`, the files' way into the flash.
- `test/emu/run.sh`: the recognizer on an emulated chip, with recordings in place of the microphone (qemu-system-xtensa of Espressif, 9.2.2 of 2026-11-09; older ones crash).
- `test/way`: into the program and back, with the real bootloader, on the emulated chip.
