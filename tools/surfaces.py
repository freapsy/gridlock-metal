# Makes pairs of fine pictures (assets/fine_NN, 2048 x 2048) from Poly Haven's CC0 photo textures:   surfaces.py FOLDER OUT FIRST NAME...
# FOLDER/NAME/ holds Diffuse.jpg, nor_gl.jpg and arm.jpg of 2k. FIRST: the number of the first picture; every name takes two:
#   colour (gamma 2.2, mean .2 in linear light for ground and walls, so that the game can paint them), alpha = metal
#   R, G = slope of the surface to the right and down (.5 is flat), B = roughness, alpha = shade in the hollows
# Nothing is smoothed out any more: the shader lays the pictures without visible repeats.
import sys, os
import numpy as np
from PIL import Image
S = 2048
def pic(p, size=S): return np.asarray(Image.open(p).convert('RGB').resize((size, size), Image.LANCZOS)).astype(np.float32) / 255
def write(out, i, rgb, a):
    b = lambda q: (np.clip(q, 0, 1) * 255 + .5).astype(np.uint8)
    Image.fromarray(b(rgb)).save(f'{out}/fine_{i:02d}.jpg', quality=90, subsampling=0); Image.fromarray(b(a)).save(f'{out}/fine_{i:02d}a.jpg', quality=85)
def fine(nor, arm):  # a normal map with green up -> ours, with green down
    n = nor * 2 - 1; n[..., 1] *= -1; n /= np.maximum(np.linalg.norm(n, axis=2, keepdims=True), 1e-6)
    return np.dstack([n[..., :2] * .5 + .5, arm[..., 1]]), arm[..., 0]
def even(x, waves=9):  # EVEN=1, for loose ground: takes out patches wider than a ninth of the picture, whose repeats show from afar. The pictures tile, so does this
    f = np.fft.fftfreq(S) * S; g = np.exp(-(f[:, None] ** 2 + f[None] ** 2) / (2 * (waves / 2) ** 2))
    return np.dstack([np.fft.ifft2(np.fft.fft2(x[..., k]) * g).real for k in range(x.shape[2])]).astype(np.float32)
def surface(folder, out, i, name):
    f = f'{folder}/{name}/'; c = pic(f + 'Diffuse.jpg') ** 2.2; m = c.mean((0, 1)); arm = pic(f + 'arm.jpg') if os.path.exists(f + 'arm.jpg') else np.full((S, S, 3), (1, .85, 0), np.float32)
    n = pic(f + 'nor_gl.jpg')
    if os.getenv('EVEN'): c = c / np.maximum(even(c), .02) * m; n[..., :2] -= even(n[..., :2]) - .5
    write(out, i, np.clip(c / m * .2, 0, 1) ** (1 / 2.2), arm[..., 2]); write(out, i + 1, *fine(n, arm)); print('fine', i, name, 'mean', m.round(3), 'rough %.2f' % arm[..., 1].mean(), 'shade %.2f' % arm[..., 0].mean(), flush=True)
if __name__ == '__main__':
    for k, name in enumerate(sys.argv[4:]): surface(sys.argv[1], sys.argv[2], int(sys.argv[3]) + 2 * k, name)
