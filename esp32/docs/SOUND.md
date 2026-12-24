# Payments by sound

The online phone plays the payment; the puck hears it through its microphone.

## The sound

ggwave (github.com/ggerganov/ggwave, tag ggwave-v0.4.2), protocol "Fast" (audible, about 1.9 to 6.4 kHz),
variable length, no spread spectrum (`GGWAVE_OPERATING_MODE_USE_DSS` off on both sides). The phone plays
at 48 kHz with 1024-sample frames; the puck listens at 24 kHz with 512-sample frames, which gives the
same 46.875 Hz tone spacing. The puck also hears "Normal" and "Fastest".

## The frames

A ggwave message holds at most 140 bytes, so the payment travels as several frames:

```
frame   = 0xC4 | message id | index (from 0) | count | up to 124 bytes
message = prefix | 0x00 | payload | first 4 bytes of SHA-256(prefix | 0x00 | payload)
```

`prefix` is the start of the app's text up to its last colon, for example `CARDS:SIGN1:BTC`, and
`payload` is the base32 part of the text decoded to bytes (so the sound carries 40% fewer bytes than the
text). The puck rebuilds exactly the app's text, `CARDS:SIGN1:BTC:<base32>`, and reads it as the app does.

The phone plays the frames in a loop until the puck has them all; the puck keeps frames by index, so a
missed frame is simply caught on the next round. A frame from a new message id starts over.

### A check on every part (puck v0.0.16)

```
frame   = 0xC5 | message id | index (from 0) | count | up to 122 bytes | first 2 bytes of SHA-256(the frame up to here)
```

The message and its 4-byte SHA-256 are the same as above, cut into 122-byte pieces. The puck drops a part
whose 2-byte check fails and keeps the others, so the next play only has to fill that part in. When it has
every part and the whole message's check passes, it stops listening by itself, whatever the phone is still
playing, and goes on to show the payment. The phone keeps the same message id for every play of one payment.
The puck still hears `0xC4` frames.

## How long it takes

Measured with `tests/host/sound_loop` (phone-style sound out, puck-style sound in, with noise added):

| Payment | Frames | Fast | Fastest |
|---|---|---|---|
| Bitcoin, 1 coin, 2 outputs (463 characters) | 3 | 22 s | 13 s |

Litecoin, Dogecoin and Dash payments carry the whole earlier transaction of each coin they spend, so
they are longer (often 4 to 10 frames). Not yet tried through a real speaker and the real microphone.

## A seed by sound (optional)

`CARDS:SEED1:BIP39:<base32 of the words, then optionally a newline and the passphrase>`, same frames.
Only on a puck with no seed yet, and the puck shows the seed's fingerprint to compare before saving.
The sound carries the seed through the air, so do this only in a quiet room with nobody else around,
or make the seed on the puck instead.

## The sound test

The phone's sound test sends `CARDS:TEST1:` followed by the base32 (RFC 4648, no padding) of the typed text's
UTF-8 bytes, in the same frames as a payment: prefix `CARDS:TEST1`, payload the text's bytes. The puck's
Sound test screen shows the text, its size, the number of parts, the seconds from the first part to the
last, and how many parts came through damaged. Keep the text under about 2,000 bytes.

## Locked sound (from puck v0.0.7, app v1.0.260)

So that someone nearby can't read what is played, the puck shows a new key each time it listens, as a QR code:

    CARDS:KEY1:<base32 of 32 random bytes>

The phone scans it, makes the usual message M (above), and sends in its place

    E = 0xE1 | key id (first 4 bytes of SHA-256(key)) | nonce (12 random bytes) | AES-256-GCM ciphertext of M | tag (16)

with the extra checked data 0xE1 | key id. E travels in the same frames; the first byte of the joined bytes tells
them apart (0xE1 locked, `C` plain). The puck opens E, checks the tag and then M's own SHA-256 as usual, and forgets
the key, so each listen needs the new lock scanned. The test is tests/host/seal-against-app.mjs (the app's own
test vector, and Node's Web Crypto sealing the way js/sound.js does).


## Live typing (puck v0.0.11)

`CARDS:TYPE1:<base32 of UTF-8 text>` is read like `CARDS:TEST1:`. In the Sound test the puck keeps listening
and adds each message's text to the screen, so the app can send a few letters per short message. A message
repeated with the same message id and the same text is added only once.
