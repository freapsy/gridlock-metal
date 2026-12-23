# Makes one fine picture (see surfaces.py) out of four CC0 panoramas from Poly Haven: what paint, glass and steel mirror.   panorama.py FOLDER OUT NUMBER DAY OVERCAST SUNSET NIGHT
# Upper half: the four, 1024 x 512 each, two in a row. Lower half: the same again, blurred wide, for rough surfaces.
# Light is stored as (c / 6) ^ (1 / 2.2), c = 1 is the mean of the sky; the sun itself is taken out, the game has its own.
import sys
import numpy as np
from PIL import Image
from scipy import ndimage
from surfaces import write
def hdr(p):  # Radiance RGBE, run-length coded
    b = open(p, 'rb').read(); i = b.index(b'\n\n') + 2; j = b.index(b'\n', i); _, h, _, w = b[i:j].split(); h, w = int(h), int(w); i = j + 1; o = np.zeros((h, 4, w), np.uint8)
    for y in range(h):
        assert b[i] == 2 and b[i + 1] == 2; i += 4
        for c in range(4):
            x = 0
            while x < w:
                n = b[i]; i += 1
                if n > 128: o[y, c, x:x + n - 128] = b[i]; i += 1; x += n - 128
                else: o[y, c, x:x + n] = np.frombuffer(b, np.uint8, n, i); i += n; x += n
    o = o.transpose(0, 2, 1).astype(np.float32); return o[..., :3] * np.exp2(o[..., 3:] - 136)
out = np.zeros((2048, 2048, 3), np.float32)
for k, n in enumerate(sys.argv[4:]):
    c = hdr(f'{sys.argv[1]}/{n}.hdr'); f = c.shape[1] // 1024; c = c.reshape(512, f, 1024, f, 3).mean((1, 3)); l = c.mean(2); w = np.cos((np.arange(512) + .5) / 512 * np.pi - np.pi / 2)[:, None]
    lid = np.percentile(l[:256], 97) * 1.6 if k < 3 else np.percentile(l, 99.8); c = c * np.minimum(1, lid / np.maximum(l, 1e-6))[..., None]; l = c.mean(2); c /= (l * w)[:256].sum() / (np.broadcast_to(w, l.shape)[:256].sum())
    soft = np.stack([ndimage.gaussian_filter(ndimage.gaussian_filter1d(c[..., q], 46, axis=1, mode='wrap'), (30, 0), mode='nearest') for q in range(3)], 2); print(n, c.shape, 'mean', c.mean((0, 1)).round(2), 'top', c.max().round(1), 'lower half', c[256:].mean().round(2))
    y, x = k // 2 * 512, k % 2 * 1024
    for d, s in ((0, c), (1024, soft)): out[y + d:y + d + 512, x:x + 1024] = np.clip(s / 6, 0, 1) ** (1 / 2.2)
write(sys.argv[2], int(sys.argv[3]), out, np.ones((2048, 2048), np.float32))
