# ears

Writes down English speech on the ESP32-S3, while it is being spoken, beside Jonemo's screens. It is Jonemo's own code. main/hear.c feeds it with the microphone; main/keyboard.c shows the words.

## What it reads

Two files that others have made, both in release/speech with their NOTICE.txt:

- `oido_v2a.tnm`: a Conformer with CTC output, 16 blocks 176 wide, in 4-bit numbers, 7,705,504 bytes. By Lokutor, CC-BY-SA-4.0, trained further from NVIDIA's stt_en_conformer_ctc_small (CC-BY-4.0).
- `oido_v2.tlm`: a small language model that chooses between words that sound alike, 1,288,852 bytes. By Lokutor, CC-BY-4.0.

They lie in the puck's flash in a place of their own (main/speech_place.h). While somebody speaks, as much of them as finds room is copied to the outside memory, what is read most often first (ears_near); the rest is read from the flash.

## Where the code comes from

The makers of the two files have an engine for them, under the GPL-3.0. Nothing of it is here. This one was written from:

- FILES.md: how the two files are laid out and which sums turn sound into words, as facts;
- the papers those sums come from: Conformer (arXiv 2005.08100), relative positions in attention (arXiv 1901.02860), CTC (Graves and others, 2006) and its search with prefixes and a language model (arXiv 1408.2873), and the makers' own about their model (arXiv 2610.13447);
- the documentation of NVIDIA NeMo, whose model it began as.

FILES.md was written first, by itself. Whoever wrote the code had only that and the papers, and not the other engine's source.

## How it goes about it

- **ears_math.c** has the only parts that know the chip: 16 sums at a time with its vector instructions, and the same in plain C for a computer, bit for bit alike.
- **Weights stay in 4 bits**, what goes in is brought to 8 bits, each frame by itself.
- **Only what is new is worked out.** A frame of 80 ms is worked out anew until six more have come behind it; then it stays, and each block keeps what later frames look at (kept in ears.c). So a look costs the same however long somebody has been speaking. When 6.4 seconds are full, the oldest 2.9 go (ears_slide), with the words that were in them.
- **Little goes through the chip's cache twice.** Fetching from the outside memory and the flash is what a look waits for most, more than for the sums. So a matrix passes once for all frames, a head of the attention goes over all new frames before the next head, and the taps take sixteen places of every frame at a time.
- **Two can share it.** Each block is done in steps, and in each step whoever is free takes the next few frames (ears_shared). hear.c has the first core help while the screen leaves it time.
- **It asks for no memory**: 2.08 MB of ordinary and 11 KB of quick memory are handed to it, 11 KB more for a second one who helps, and 3.4 KB of stack are enough.
- **Told that only the words of a list can have been said** (ears_words.c), it follows the likeliest rows of whole words from that list, without the language model. So a mnemonic is never anything but its own 2,048 words. That takes another 0.36 MB.
- **Words that sound alike** (ears_like.c): each frame keeps its fourteen likeliest pieces. Once a word is done with, its frames are gone through again, this time only along the words of an English list, and the three likeliest others go with it, for a tap on the word. What was heard as no word at all becomes the likeliest one of the list, if that is nearly as likely. The list is english.words, 50,791 words as a net of letters in 139 KB, made by tools/english_words.mjs; where it comes from and its terms: NOTICE.txt.
- At a pause of half a second hear.c takes the words as they are, but the piece goes on for up to two seconds of quiet: the next words are heard better behind the voice and the words before. The language model goes on from the last words in any case (ears_over).

Measured on the puck with 1.1.557: a look took 2.5 s, 4.6 at most, and the words came 5.9 s after they were said, 10.1 at most. The flash gave 10 MB a second, and 0.7 MB of the model lay in the outside memory. The model took 52 ms for 80 ms of sound, the preparing of the sound and the words another 30. So of each look about a second goes by however little is new, and that is what decides how late the words come: a look also has to cover what was said during the one before.

Chip instructions for one second of speech: about 82 million on one core, and once more for the half second that is worked out again with each look.

Twelve texts of 10 to 14 seconds, without pauses, three computer voices: 27 of 534 words wrong, as many as when each piece was read from its start every time. If a second of speech takes the chip half a second, half of the words stand there within 1.4 seconds and all within 2.8; before, it was 2.7 and 7.6.

## Tests

- tests/host/hear: main/hear.c with recordings in place of the microphone, as they would come in.
- tests/host/speech: the way of the two files onto the puck.

The same texts with four pauses in each: 42 wrong, 45 before pieces went on and words were looked up. Of 41 words heard wrong, the right one was the first other word for 17, and among the first three for 19.
