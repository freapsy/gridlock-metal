# voices.py DIR OUT: cuts the recordings of the voice model (roh_VOICE_KINDn.wav, 44.1 kHz) at their pauses and packs the single cries into assets/voices.bin.
# File: "VOX1", number of clips; then per clip: kind, voice (one byte each), samples (4 bytes), IMA ADPCM at 22.05 kHz, two samples a byte.
import wave, array, math, os, sys, struct
SRC, OUT = sys.argv[1], sys.argv[2]
WHO = ['m1', 'm2', 'm3', 'o1', 'f1', 'f2']
KIND = [('hit', .20, 1.25, 7, .85), ('scream', 1.0, 3.3, 4, .9), ('moan', .45, 2.3, 6, .6), ('talk', .7, 3.6, 5, .8), ('die', .7, 4.5, 4, .5)]
STEP = [int(7 * 1.1 ** i) for i in range(89)]
STEP = [min(32767, s) for s in STEP]
IDX = [-1, -1, -1, -1, 2, 4, 6, 8]
def adpcm(x):
    p = i = 0; out = bytearray(); lo = None
    for s in x:
        d = s - p; c = 0
        if d < 0: c = 8; d = -d
        st = STEP[i]; e = st >> 3
        if d >= st: c |= 4; d -= st; e += st
        st >>= 1
        if d >= st: c |= 2; d -= st; e += st
        st >>= 1
        if d >= st: c |= 1; e += st
        p = max(-32768, min(32767, p - e if c & 8 else p + e))
        i = max(0, min(88, i + IDX[c & 7]))
        if lo is None: lo = c
        else: out.append(lo | c << 4); lo = None
    if lo is not None: out.append(lo)
    return bytes(out)
clips = []
for k, (name, a0, a1, most, gain) in enumerate(KIND):
    for w, who in enumerate(WHO):
        got = []
        for n in range(4):
            f = f'{SRC}/roh_{who}_{name}{n}.wav'
            if not os.path.exists(f): continue
            r = wave.open(f); a = array.array('h', r.readframes(r.getnframes()))[::r.getnchannels()]
            H = 441; e = [math.sqrt(sum(x * x for x in a[i:i + H:4]) / (H / 4)) for i in range(0, len(a) - H, H)]
            th = max(e) * .05; s = None; q = 0; seg = []
            for i, x in enumerate(e + [0] * 40):
                if x > th: s = i if s is None else s; q = 0
                elif s is not None:
                    q += 1
                    if q > 28: seg.append((s, i - q)); s = None; q = 0
            for p, z in seg:
                if a0 <= (z - p) / 100 <= a1:
                    x = a[max(0, p - 2) * H:(z + 8) * H]; top = max(abs(v) for v in x)
                    if top > 900: got.append((x, top))
        got.sort(key=lambda g: -g[1])  # the clearest ones
        for x, top in got[:most]:
            y = [(x[i] + x[i + 1]) * .5 for i in range(0, len(x) - 1, 2)]; m = len(y); g = gain * 32000 / top
            y = [int(max(-32000, min(32000, v * g * min(1, i / 60, (m - 1 - i) / 900)))) for i, v in enumerate(y)]
            clips.append(struct.pack('<BBI', k, w, m) + adpcm(y))
        print(name, who, len(got), 'found', min(len(got), most), 'taken')
open(OUT, 'wb').write(b'VOX1' + struct.pack('<I', len(clips)) + b''.join(clips))
print(len(clips), 'clips', os.path.getsize(OUT) >> 10, 'KB')
