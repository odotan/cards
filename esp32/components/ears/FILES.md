# Functional specification: `.tnm` acoustic model and `.tlm` language model, full-context recognition

This document states the file format and the mathematics needed to obtain equivalent transcripts. All tensor names are
labels invented for this document. Notation: `T` = frames, `d` = 176, `A[i, j]` = row i, column j, all indices from 0,
`⌊ ⌋` floor, `⌈ ⌉` ceiling, `log` natural, `σ(x) = 1/(1+e^(−x))`, `swish(x) = x·σ(x)`, `relu(x) = max(x, 0)`.

Everything here was checked by an independent parser that ends exactly at the last byte of both files, and by a float
evaluation compared stage by stage with the makers' engine.

---

## 1. `.tnm` header

All numbers are little-endian. Bytes 0–3 are the ASCII characters `TNM1`. Then fifteen unsigned 32-bit integers. The
header is 64 bytes long; tensors start at byte 64.

| offset | meaning | value in `oido_v2a.tnm` |
|---|---|---|
| 0 | magic, 4 ASCII bytes | `TNM1` |
| 4 | format version | 1 |
| 8 | model width d | 176 |
| 12 | attention heads H | 4 (so 44 values per head) |
| 16 | feed-forward inner width F | 704 |
| 20 | depthwise kernel length k | 31 |
| 24 | number of Conformer blocks | 16 |
| 28 | channels C of the two front-end convolutions | 64 |
| 32 | vocabulary size V, blank not counted | 1024 |
| 36 | weight bits of the block matrices (4 or 8) | 4 |
| 40 | output type: 0 = CTC, 1 = transducer | 0 |
| 44 | flag bits: bit 0 = fixed feature statistics are stored at the end; bit 1 = the model was also trained for chunked use | 3 (both) |
| 48 | default chunk for chunked use, in encoder frames (80 ms) | 8 |
| 52 | default left context for chunked use, in encoder frames | 64 |
| 56 | frame stacking factor: 0 or 1 = none, 2 = pairs | 2 |
| 60 | reserved | 0 |

Only the CTC layout (offset 40 = 0) is described here.

**Alignment.** Every tensor starts at a file offset that is a multiple of 16. If the previous tensor ends elsewhere,
zero bytes fill the gap. The weights, the scales and the biases of one matrix are three separate tensors for this
purpose. The vocabulary section also starts on a multiple of 16; inside it there is no padding; the first statistics
vector after it is again aligned. Nothing follows the last tensor. In this file gaps occur in three places only: 12
bytes after `head.scale`, 12 after `head.bias`, 3 after the vocabulary.

## 2. Tensors of `.tnm`

### 2.1 Storage types

**f32**: IEEE single precision, row-major (last index moves fastest).

**Quantised matrix** with N outputs (rows) and K inputs (columns): three consecutive tensors

1. integer weights `Q[N, K]`,
2. `scale[N]`, f32, one per output row,
3. `bias[N]`, f32, always present (all zeros where the layer has no bias).

The row length is padded with zeros to `K' = 16·⌈K/16⌉`. For all matrices of this `.tnm`, `K' = K`.

* **8 bit**: N·K' signed bytes, row-major. Values lie in −127…127.
* **4 bit** (only the block matrices marked "i4"; N is always a multiple of 16): N·K'/2 bytes. Rows are taken in groups
  of 16, columns in pairs. The bytes form an array `B[g, p, r]` with g = 0…N/16−1, p = 0…K'/2−1, r = 0…15 (r fastest):

  ```
  Q[16g + r, 2p]     = (low  4 bits of B[g, p, r]) − 8
  Q[16g + r, 2p + 1] = (high 4 bits of B[g, p, r]) − 8
  ```

  A nibble is therefore an unsigned number with an offset of 8 (not two's complement). Values lie in −7…7.
  Byte position inside the tensor: `g·(K'/2)·16 + 16·p + r`.

  Check: the first bytes of `block0.ffA_in` (file offset 415296) are 137, 154, 150, 153. Hence Q[0,0] = 1, Q[0,1] = 0,
  Q[1,0] = 2, Q[1,1] = 1, Q[2,0] = −2, Q[2,1] = 1, Q[3,0] = 1, Q[3,1] = 1.

**Reconstruction**: `W[n, k] = scale[n] · Q[n, k]` and `output[n] = Σ_k W[n, k]·input[k] + bias[n]`. There is no zero
point.

### 2.2 Order and offsets in `oido_v2a.tnm`

"(N×K)" = outputs × inputs.

| label | file offset | bytes | shape | type |
|---|---|---|---|---|
| window | 64 | 1600 | 400 | f32 |
| mel | 1664 | 82240 | 257×80 (frequency bin × mel band) | f32 |
| fconv1.w | 83904 | 2304 | 64×3×3 (channel, time, frequency) | f32 |
| fconv1.bias | 86208 | 256 | 64 | f32 |
| fconv2.w | 86464 | 36864 | 64×576 | i8 |
| fconv2.scale | 123328 | 256 | 64 | f32 |
| fconv2.bias | 123584 | 256 | 64 | f32 |
| front_proj.w | 123840 | 225280 | 176×1280 | i8 |
| front_proj.scale | 349120 | 704 | 176 | f32 |
| front_proj.bias | 349824 | 704 | 176 | f32 |
| pair_proj.w | 350528 | 61952 | 176×352 | i8 |
| pair_proj.scale | 412480 | 704 | 176 | f32 |
| pair_proj.bias | 413184 | 704 | 176 | f32 |
| blocks 0…15 | 413888 + 443520·i | 443520 each | table below | |
| head.w | 7510208 | 180400 | 1025×176 | i8 |
| head.scale | 7690608 | 4100 | 1025 | f32 |
| head.bias | 7694720 | 4100 | 1025 | f32 |
| vocabulary | 7698832 | 6029 | 1024 strings | section 3 |
| feat_mean | 7704864 | 320 | 80 | f32 |
| feat_std | 7705184 | 320 | 80 | f32 |
| end of file | 7705504 | | | |

If the header says that no stacking is used, `pair_proj` is absent. If flag bit 0 is clear, the two statistics vectors
are absent.

Each block has the same layout. Offsets relative to the start of the block:

| label | offset | bytes | shape | type |
|---|---|---|---|---|
| norm_ffA gain, bias | 0, 704 | 704 each | 176 | f32 |
| ffA_in w, scale, bias | 1408, 63360, 66176 | 61952, 2816, 2816 | 704×176 | i4 |
| ffA_out w, scale, bias | 68992, 130944, 131648 | 61952, 704, 704 | 176×704 | i4 |
| norm_att gain, bias | 132352, 133056 | 704 each | 176 | f32 |
| att_qkv w, scale, bias | 133760, 180224, 182336 | 46464, 2112, 2112 | 528×176 | i4 |
| att_merge w, scale, bias | 184448, 199936, 200640 | 15488, 704, 704 | 176×176 | i4 |
| att_pos w, scale, bias | 201344, 232320, 233024 | 30976, 704, 704 | 176×176 | **i8**, bias all zero |
| att_bias_u | 233728 | 704 | 4×44 (head, component) | f32 |
| att_bias_v | 234432 | 704 | 4×44 | f32 |
| norm_cnv gain, bias | 235136, 235840 | 704 each | 176 | f32 |
| conv_in w, scale, bias | 236544, 267520, 268928 | 30976, 1408, 1408 | 352×176 | i4 |
| conv_dw w, bias | 270336, 292160 | 21824, 704 | 176×31 (channel, tap); 176 | f32 |
| conv_out w, scale, bias | 292864, 308352, 309056 | 15488, 704, 704 | 176×176 | i4 |
| norm_ffB gain, bias | 309760, 310464 | 704 each | 176 | f32 |
| ffB_in w, scale, bias | 311168, 373120, 375936 | 61952, 2816, 2816 | 704×176 | i4 |
| ffB_out w, scale, bias | 378752, 440704, 441408 | 61952, 704, 704 | 176×704 | i4 |
| norm_final gain, bias | 442112, 442816 | 704 each | 176 | f32 |

In a file whose header says 8 weight bits, the i4 entries are stored as i8 instead.

`att_qkv` is three square matrices on top of each other: output rows 0–175 are the query, 176–351 the key, 352–527 the
value projection.

## 3. Vocabulary

V entries in token order. Each entry is one unsigned length byte followed by that many bytes of UTF-8 text (no
terminator). In this file the text is pure ASCII: lower-case letters, apostrophe, hyphen and space. Longest entry: 14
bytes.

* A token that begins a word starts with an ordinary space (0x20); 778 tokens do. There is no other
  word-boundary symbol to translate.
* Token 0 has length zero (unknown symbol); it prints nothing.
* The blank is class V = 1024, the last output of `head`. It has no vocabulary entry.
* Text = concatenation of the token strings; remove one leading space if there is one.

Check: entries 0–6 are "", "s", " the", " a", "t", " to", " and"; entry 1023 is "q".

## 4. Audio features

Input: 16 kHz mono, signed 16-bit; N samples.

1. Scale: `s[i] = pcm[i] / 32768`.
2. Pre-emphasis over the whole signal, before framing: `y[0] = s[0]`, `y[i] = s[i] − 0.97·s[i−1]`. Outside 0…N−1, `y` is
   zero. No dither, no removal of the mean.
3. Frames every 160 samples; there are `T0 = ⌊N/160⌋ + 1`. Frame t covers the 400 samples `y[160t − 200 + i]`,
   i = 0…399, i.e. it is centred on sample 160t; samples beyond either end count as zero (no reflection).
4. Multiply by `window[i]` (stored; it equals the symmetric Hann window `0.5 − 0.5·cos(2πi/399)` to 2e−7).
5. Extend with zeros to 512 values, take the discrete Fourier transform, `P[b] = |X[b]|²` for b = 0…256. (Where the 400
   values sit inside the 512 does not matter, since only the magnitude is used.) No further scaling.
6. `M[t, m] = Σ_b P[b]·mel[b, m]`, m = 0…79. The stored matrix equals, to 2e−9, the area-normalised filterbank on the
   Slaney scale: 82 points equally spaced on the mel scale from 0 to 8000 Hz (`mel = f·3/200` below 1000 Hz,
   `15 + 27·ln(f/1000)/ln 6.4` above); triangles over neighbouring points; each triangle multiplied by
   2/(upper edge − lower edge in Hz). For each band the non-zero bins are contiguous. Bins 0 and 256 have weight zero.
7. `L[t, m] = log(M[t, m] + 2^(−24))`.
8. Normalisation with the stored global statistics: `x[t, m] = (L[t, m] − feat_mean[m]) / feat_std[m]`. No epsilon.
   Nothing is computed per utterance.
9. The last frame, t = ⌊N/160⌋, is then set to all zeros but is still passed on. So the network receives T0 frames of
   which T0 − 1 carry signal.

(If flag bit 0 is clear, step 8 uses instead the mean and the standard deviation of each band over the first ⌊N/160⌋
frames of this utterance, with divisor count − 1, and 1e−5 added to the standard deviation. Not applicable to this file.)

Input with fewer than 320 samples yields an empty transcript.

## 5. Convolutional front end

Image: height = time (T0), width = frequency (80), one channel.

**fconv1**: 3×3, stride 2 in both directions, one row or column of zeros on all four sides, 64 output channels, bias,
then relu. With x taken as zero outside its range:

```
c1[c, t, f] = relu( fconv1.bias[c] + Σ_{i,j∈0..2} fconv1.w[c, i, j] · x[2t − 1 + i, 2f − 1 + j] )
t = 0 … T1−1,  T1 = ⌊(T0 − 1)/2⌋ + 1;   f = 0 … 39
```

i runs over time, j over frequency; the kernel is not flipped.

**fconv2**: same geometry, 64 → 64 channels, then relu. Column index of the matrix: `9·a + 3·i + j` for input channel a,
time tap i, frequency tap j.

```
c2[c, t, f] = relu( fconv2.bias[c] + Σ_{a,i,j} W[c, 9a + 3i + j] · c1[a, 2t − 1 + i, 2f − 1 + j] )
t = 0 … T2−1,  T2 = ⌊(T1 − 1)/2⌋ + 1;   f = 0 … 19
```

**front_proj**: for each t, a vector of 1280 values with index `20·c + f` (channel outer, frequency inner), the linear
layer with bias, then **multiplication of the result, bias included, by √176**. No activation.

**pair_proj**: the T2 frames (40 ms each) are taken in pairs without overlap. If T2 is odd, append one all-zero frame.
`T = ⌈T2/2⌉`. For i = 0…T−1 the input is the 352-vector with frame 2i first (columns 0–175) and frame 2i+1 second
(columns 176–351); linear layer with bias, no activation, no additional scaling. The result has one frame per 80 ms and is
the input of block 0. No absolute position is added to it and no dropout or normalisation is applied.

Frame counts of the test clips: N = 99648 → 623 → 312 → 156 → 78; N = 122688 → 767 → 384 → 192 → 96.

## 6. Conformer block

Layer normalisation over the 176 values of one frame:
`LN(x)[j] = gain[j]·(x[j] − μ)/√(v + 1e−5) + bias[j]`, μ = mean, v = mean of squared deviations (divisor 176).

For a frame sequence x, in this order (LN names refer to section 2.2, matrices include their bias):

```
x ← x + ½ · ffA_out( swish( ffA_in( LN_ffA(x) ) ) )
x ← x + ATT( LN_att(x) )
x ← x + CONV( LN_cnv(x) )
x ← x + ½ · ffB_out( swish( ffB_in( LN_ffB(x) ) ) )
x ← LN_final(x)
```

### 6.1 Relative-position attention

Position vector for a signed offset r, of length 176, with n = 0…87:

```
E(r)[2n]   = sin( r · 10000^(−2n/176) )
E(r)[2n+1] = cos( r · 10000^(−2n/176) )
```

`e(r) = att_pos · E(r)` (no bias). Needed for r = −(T−1) … T−1. E is the same for all blocks; att_pos is not.

Split query, key, value and e(r) into H = 4 consecutive pieces of 44 values. For head h, with u = att_bias_u[h] and
v = att_bias_v[h]:

```
score[i, j] = ( (q_i + u)·k_j + (q_i + v)·e(i − j) ) / √44
a[i, ·]     = softmax over j = 0 … T−1 of score[i, ·]
o_i         = Σ_j a[i, j] · value_j
```

i is the query frame, j the key frame. The offset is **query minus key**: positive when the key lies in the past. The
position term also uses the unmodified query plus its own bias v. (If the 2T−1 position vectors are tabulated from
offset T−1 down to −(T−1), the entry for query i and key j is number T−1−i+j.)

ATT = att_merge applied to the four heads' o_i concatenated in head order. All frames attend to all frames.

### 6.2 Convolution module

```
g = conv_in · z                       (352 values per frame)
h[t, c] = g[t, c] · σ( g[t, 176 + c] )       first half = signal, second half = gate
w[t, c] = conv_dw.bias[c] + Σ_{m=0..30} conv_dw.w[c, m] · h[t − 15 + m, c]     h = 0 outside 0…T−1
CONV(z)[t] = conv_out · swish( w[t] )
```

The depthwise kernel is centred and not flipped (tap 0 touches the oldest frame). The batch normalisation of the original
network is already contained in the stored kernel and bias; do not apply another one.

### 6.3 Output

After block 15: `logits[t, ·] = head · x[t]` (with bias, 1025 values), `lp[t, ·] = log softmax`. There is no
additional normalisation layer between the last block and the head.

**Greedy text**: per frame the class with the highest logit; drop a class equal to that of the previous frame, then drop
blanks (a blank between two equal tokens separates them).

## 7. Precision

Weights: section 2.1. Biases, normalisation parameters, fconv1 and conv_dw are float.

A plain float evaluation of sections 4–6 is correct. Integer arithmetic on activations is an optional approximation.
Where the reference engine uses it, the rule is always the same and purely dynamic; the file holds no activation scales:
for one input vector x, `s = max|x|/127` (guard 1e−30), `x̂ = round(x/s)` as int8, and the product is
`s·scale[n]·Σ_k x̂[k]·Q[n, k] + bias[n]`. The vectors that get one scale each are:

* fconv2: the 576 inputs of one output position; front_proj: 1280 values of a frame; pair_proj: 352 values of a pair;
* each frame at the input of ffA_in, ffA_out, att_qkv, att_merge, conv_in, conv_out, ffB_in, ffB_out, head; each E(r) at the
  input of att_pos;
* within attention, separately per head and frame (44 values): q+u, q+v, k, e(r), value. For the weighted sum the row
  over j of (softmax weight × scale of value_j) is itself rounded to 127 steps of its maximum.

Rounding is to nearest. Features, fconv1, layer normalisation, the depthwise convolution, all activation functions and
the softmax are float. Approximating σ, exp and tanh with relative/absolute errors up to about 1e−3 (the softmax even to
0.8 %) did not harm the reference results.

Effect of 8-bit activations against pure float on the two test clips (relative RMS): 1–2 % after the front end and
the first blocks, 5–8 % after block 15.

## 8. Full-context use

The model was trained both with full context and in chunks. Full-context use
needs nothing special: no mask, symmetric zero padding of the depthwise convolution, the same stored feature
statistics. The two default chunk numbers of the header are ignored. The header flag does not alter any formula except
that the statistics exist (bit 0).

For information only, chunked use changes just two things: with chunk size c (8) and left context l (64), frame i attends
to frame j only if ⌊j/c⌋ ≤ ⌊i/c⌋ and ⌊j/c⌋ ≥ ⌊i/c⌋ − ⌈l/c⌉; and in the depthwise convolution inputs after the end
of the chunk of the output frame count as zero (past frames remain visible).

Cost of attention grows with T²; for long recordings an implementer may cut at pauses. That is a policy, not part of the
model.

## 9. `.tlm` language model

A one-layer GRU over the same tokens. 32-byte header, little-endian: ASCII `TLM1`, then seven unsigned 32-bit integers.

| offset | meaning | value in `oido_v2.tlm` |
|---|---|---|
| 0 | magic | `TLM1` |
| 4 | number of tokens (vocabulary + 1) | 1025 |
| 8 | embedding width E | 192 |
| 12 | hidden width G | 384 |
| 16 | recommended LM weight × 100 (0 = not given) | 30 → α = 0.30 |
| 20 | recommended token bonus × 100 (0 = not given) | 100 → β = 1.00 |
| 24, 28 | reserved | 0, 0 |

If a value is not given, the reference defaults are α = 0.3 and β = 0.5.

Tensors from byte 32, alignment and 8-bit matrix storage as in sections 1 and 2:

| label | w offset | scale offset | bias offset | N×K |
|---|---|---|---|---|
| embedding | 32 | 196832 | 200944 | 1025×192 (bias all zero, ignore) |
| gru_input | 205056 | 426240 | 430848 | 1152×192 |
| gru_recur | 435456 | 877824 | 882432 | 1152×384 |
| output | 887040 | 1280640 | 1284752 | 1025×384 |

The file ends at 1288852.

Tokens 0–1023 are the tokens of the acoustic model; **1024 is the sentence start** (it was also the sentence separator in
training, thus the LM gives it a probability as well, which stays in the softmax denominator).

`embedding` is a lookup: the vector of token t is `scale[t]·Q[t, 0…191]`.

One step from hidden state h (384) with token t, x = embedding of t, where `a = gru_input·x + its bias` and
`b = gru_recur·h + its bias`, both of length 1152 and split into three parts of 384, in the order reset, update, candidate:

```
r  = σ(a_reset  + b_reset)
z  = σ(a_update + b_update)
n  = tanh(a_cand + r ⊙ b_cand)
h' = (1 − z) ⊙ n + z ⊙ h
```

The reset gate multiplies the recurrent term **after** the matrix product, its bias included. Both biases count. z close
to 1 keeps the old state.

Next-token distribution: `log softmax(output·h' + bias)` over all 1025 entries.

Start: h = 0, one step with token 1024. The distribution then obtained scores the first token.

## 10. Beam search with language model

CTC prefix search over token sequences. For every live prefix p keep natural-log values
`B(p)` (probability mass of alignments ending in blank) and `N(p)` (ending in the last token of p); `⊕` is
log(e^a + e^b). Start: the empty prefix with B = 0, N = −∞.

Prefix values that do not change with time:
`Λ(p)` = Σ of the LM log-probabilities of the tokens of p, each given its predecessors (Λ(empty) = 0), and |p| = number of
tokens.

**Ranking score**: `S(p) = (B(p) ⊕ N(p)) + α·Λ(p) + β·|p|`. The LM part is used for ranking only; it is not mixed into B
and N. It counts from the frame in which the token is first proposed, so already before that frame's pruning. All tokens
count, word starts or not. There is no term for the end of the sentence.

**Each frame** with log-probabilities lp:

1. Candidate tokens: the 6 non-blank classes with the largest lp. No probability threshold.
2. All new B and N start at −∞. For every live prefix p, with `P = B(p) ⊕ N(p)`:
   * same prefix by blank: `B'(p) ⊕= P + lp[blank]`;
   * for every candidate c that differs from the last token of p: `N'(p·c) ⊕= P + lp[c]`;
   * for a candidate c equal to the last token of p: `N'(p) ⊕= N(p) + lp[c]` and `N'(p·c) ⊕= B(p) + lp[c]`.
   Contributions that reach the same token sequence are added, also when p·c is itself a live prefix.
3. Keep the 4 prefixes with the highest S. Nothing else is pruned.

**End**: the prefix with the highest S (same formula) is the result.

Defaults: beam 4, 6 candidates, α and β from the `.tlm` header. Without an LM the reference uses greedy decoding; the
search with α = β = 0 gave the same text on the test clips. A cheaper setting, beam 2 with 3 candidates, is reported
to lose about 0.2 points of word error rate for a quarter of the LM steps.

The LM distribution of a prefix is only needed once it survives step 3, since it is used for its extensions in later
frames.

**Optional shortcut on blank frames.** If the blank's probability exceeds 0.999, only do
`B(p) ← (B(p) ⊕ N(p)) + lp[blank]`, `N(p) ← −∞` for all live prefixes. The order and the set of prefixes stay. If the
blank's logit exceeds every other logit by at least 14, the condition is met for certain (1024·e^(−14) < 0.001), and
lp[blank] may be taken as 0 without computing the softmax. The reference applies both; the texts of the test clips are the
same without.
