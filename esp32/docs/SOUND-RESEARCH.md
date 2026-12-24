# Sound: how fast it can go, and how to make it reliable one way

Research note for puck v1.0.285 (Dec 24, 2026), answering Ofir's questions from the same day. Nothing in
it is built yet; the last section says what I'd build first.

## What we have now, and why it is slow

- **Today:** ggwave v0.4.2, protocol "Fast", audible (about 1.9 to 6.4 kHz). The phone plays at 48 kHz,
  the puck listens at 24 kHz. A Bitcoin payment of about 300 bytes takes 22 s with Fast and 13 s with
  Fastest (`tests/host/sound_loop`, sound and noise simulated, not yet through a real speaker and mic).
  That is about **14 bytes a second (110 bit/s)** with Fast and **23 bytes a second (180 bit/s)** with
  Fastest. ggwave's own README says "between 8-16 bytes/sec depending on the protocol parameters".
- **Why so far below the sound card:** the sample rate (16, 24 or 48 kHz) only sets the highest tone
  that can be made (half the sample rate). How many bits go through depends on how many separate tones or
  phases the receiver can tell apart in a noisy, echoing room, through a phone speaker and a cheap mic.
  ggwave is built for robustness, not speed: it sends 3 bytes at a time as 6 tones out of 96 (4 bits per
  tone, 46.875 Hz apart), holds each set of tones for several audio frames so echoes die down, adds
  Reed-Solomon check bytes to every message (roughly doubling it) and plays start and end markers around
  each message.
- **The ceiling:** Shannon's limit for a channel is bandwidth × log2(1 + signal-to-noise). With about
  4 kHz of usable band and a good 30 dB signal that is around 40 kbit/s in theory. In practice, air-gap
  modems through speakers reach a few kbit/s: the Quiet project describes about 7 kbit/s "nearly
  inaudible to adults, across air-gapped devices" with its OFDM profiles (built on liquid-dsp). So 16 kbit/s
  through the air is unlikely; 1 to 5 kbit/s is a realistic target, which is 10 to 40 times today.

## Other ways people already do this

| Project | How it sends | Speed | Licence |
|---|---|---|---|
| ggwave (now) | multi-tone FSK, Reed-Solomon per message | 8 to 16 B/s | MIT |
| Quiet / quiet-js | OFDM or GMSK on liquid-dsp, inner and outer error codes (convolutional, Reed-Solomon...) | up to about 7 kbit/s in its own description | BSD-3, liquid-dsp MIT |
| minimodem | Bell 103 / 202 FSK, like old phone modems | 300 / 1200 bit/s | GPL-3 (not usable in our MIT code) |
| amodem | OFDM, for an audio cable more than air | much higher over a cable | MIT |

Quiet is the strongest candidate: open source, configurable profiles, a JavaScript build for the app and a
C library. The open question is whether its receiver runs fast enough on the ESP32-S3; that needs a test
on the board before we switch.

## Ofir's overlapping windows

His scheme: send bytes 1 to 16 with a checksum, then 9 to 24 with a checksum, then 17 to 32, and so on.
Every 8-byte piece goes out twice, so a single lost window costs nothing.

- **Good:** simple, no talk back needed, and each piece has two chances.
- **Cost:** it doubles everything sent (100% overhead plus the checksums), and two lost windows in a row
  still lose a piece; then the whole thing has to be played again.

What the established codes do better for one-way sending:

- **Reed-Solomon** (already inside ggwave, and in CDs, QR codes and DVB): a fixed number of check bytes
  fixes that many damaged bytes inside a message. Good for scattered damage, but it can't bring back a
  message that was not heard at all.
- **Fountain codes** (LT codes, Luby 2002; RaptorQ, RFC 6330, used for broadcast video and satellite):
  the sender makes an endless stream of pieces, each a mix of original pieces chosen by a counter. The
  receiver can rebuild everything from **any** set of pieces only slightly larger than the original,
  whichever ones it missed. That fits our case exactly: the phone plays until the puck shows its "got it"
  QR, and every piece heard helps, instead of waiting a whole round for one missing part.

Today's puck already does a simple version: parts with their own check, played in a loop, keeping the good
ones (a "data carousel", as in broadcast TV). Its weakness is the same as above: one missed part means
waiting for its next turn.

## What I'd build first

1. **Fountain parts on top of today's parts:** after the first round, the phone plays mixed parts (each a
   few original parts XORed together, chosen by a seeded counter), each with its 2-byte check. The puck
   rebuilds missing parts from them. Small code on both sides, no new libraries, and the time to finish
   drops most when the room is noisy.
2. **Smaller parts** (about 32 bytes), so a lost part costs less.
3. **Try Fastest as the default**, measured through a real speaker and the puck's mic.
4. **Then test Quiet's OFDM on the board.** If the S3 keeps up, it is the 10x step.

Live typing (the app sending the whole text again on each letter) belongs to the app: it should send only
the new letters with the last one before them, as Ofir said; the puck already joins parts by index.

## Sources

- ggwave README: https://github.com/ggerganov/ggwave
- Quiet modem docs: https://quiet.github.io/docs/quiet and its Android library https://github.com/quiet/org.quietmodem.Quiet
- RaptorQ: IETF RFC 6330. LT codes: M. Luby, "LT Codes", FOCS 2002.
