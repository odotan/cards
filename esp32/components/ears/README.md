# ears

Writes down English speech on the ESP32-S3, while it is being spoken, beside Jonemo's screens. It is Jonemo's own code. main/hear.c feeds it with the microphone; main/keyboard.c shows the words.

## What it reads

Two files that others have made, both in release/speech with their NOTICE.txt:

- `oido_v2a.tnm`: a Conformer with CTC output, 16 blocks 176 wide, in 4-bit numbers, 7,705,504 bytes. By Lokutor, CC-BY-SA-4.0, trained further from NVIDIA's stt_en_conformer_ctc_small (CC-BY-4.0).
- `oido_v2.tlm`: a small language model that chooses between words that sound alike, 1,288,852 bytes. By Lokutor, CC-BY-4.0.

They lie in the puck's flash in a place of their own (main/speech_place.h) and are read from there, never copied to memory.

## Where the code comes from

The makers of the two files have an engine for them, under the GPL-3.0. Nothing of it is here. This one was written from:

- FILES.md: how the two files are laid out and which sums turn sound into words, as facts;
- the papers those sums come from: Conformer (arXiv 2005.08100), relative positions in attention (arXiv 1901.02860), CTC (Graves and others, 2006) and its search with prefixes and a language model (arXiv 1408.2873), and the makers' own about their model (arXiv 2610.13447);
- the documentation of NVIDIA NeMo, whose model it began as.

FILES.md was written first, by itself. Whoever wrote the code had only that and the papers, and not the other engine's source.

## How it goes about it

- **ears_math.c** has the only parts that know the chip: 16 sums at a time with its vector instructions, and the same in plain C for a computer, bit for bit alike.
- **Weights stay in 4 bits**, what goes in is brought to 8 bits, each frame by itself.
- **Asked again with more of the same sound**, it keeps what it worked out of the part it has had (the sound's bands and the first layers) and reads the rest anew with all of what came before and after. So the words that were last can still change, and those further back settle.
- **It asks for no memory**: 1.31 MB of ordinary and 11 KB of quick memory are handed to it, and 3.4 KB of stack are enough.
- **Told that only the words of a list can have been said** (ears_words.c), it follows the likeliest rows of whole words from that list, without the language model. So a mnemonic is never anything but its own 2,048 words. That takes another 0.36 MB.
- 12 seconds are the most for one piece. hear.c cuts speech at its pauses, and after 10 seconds without one where it is quietest.

Chip instructions for 6.2 seconds of speech: about 510 million, on one core.

## Tests

- tests/host/hear: main/hear.c with recordings in place of the microphone, as they would come in.
- tests/host/speech: the way of the two files onto the puck.
