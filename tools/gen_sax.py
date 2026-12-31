#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""The saxophone's waves (firmware/src/dsp/sax_data.h) from measured overtone strengths. No recording is kept.

  python3 tools/gen_sax.py ALTO_DIR TENOR_DIR > firmware/src/dsp/sax_data.h

ALTO_DIR: the University of Iowa Musical Instrument Samples, alto saxophone, NoVib, ff mf pp (free for any use).
TENOR_DIR: the UNSW tenor saxophone notes, written A#3 .. F#6 (Music Acoustics, Joe Wolfe and others).
Needs ffmpeg and numpy. docs/SAXOPHONE.md says what was measured."""
import subprocess
import sys
import numpy as np

SR, N, KMAX, TOP = 44100, 512, 60, 9500.0
ZONES = list(range(42, 83, 4))                     # MIDI notes: 92 Hz .. 932 Hz
NAMES = ("Asharp3 B3 C4 Csharp4 D4 Dsharp4 E4 F4 Fsharp4 G4 Gsharp4 A4 Asharp4 B4 C5 Csharp5 D5 Dsharp5 E5 F5 Fsharp5 "
         "G5 Gsharp5 A5 Asharp5 B5 C6 Csharp6 D6 Dsharp6 E6 F6 Fsharp6").split()


def load(path):
    raw = subprocess.run(["ffmpeg", "-v", "error", "-i", path, "-ac", "1", "-ar", str(SR), "-f", "f32le", "-"],
                         capture_output=True, check=True).stdout
    return np.frombuffer(raw, "<f4").astype(float)


def pitch(w, guess):
    X = np.fft.rfft(w * np.hanning(len(w)), 4 * len(w))
    ac = np.fft.irfft(abs(X) ** 2)
    a, b = int(SR / (guess * 1.2)), int(SR / (guess * 0.83))
    k = a + int(np.argmax(ac[a:b]))
    y0, y1, y2 = ac[k - 1:k + 2]
    return SR / (k + 0.5 * (y0 - y2) / (y0 - 2 * y1 + y2))


def partials(w, guess):
    """overtone powers 1..KMAX, the total 1; NaN where the recording has none"""
    f, n = pitch(w, guess), len(w)
    X = np.fft.rfft(w * np.hanning(n))
    P, fr, out = abs(X) ** 2, SR / n, np.full(KMAX, np.nan)
    for k in range(1, KMAX + 1):
        if k * f > 10400:
            break
        q = max(3, int(k * f * 0.012 / fr))
        out[k - 1] = P[int(k * f / fr - q):int(k * f / fr + q) + 2].sum()
    ph = np.zeros(KMAX)
    c = [np.sum(w * np.hanning(n) * np.exp(-2j * np.pi * k * f * np.arange(n) / SR)) for k in range(1, KMAX + 1)]
    for k in range(KMAX):
        ph[k] = np.angle(c[k]) - (k + 1) * np.angle(c[0])
    return out / np.nansum(out), f, ph


def notes(x, first):                               # one chromatic scale: (midi, the middle half second)
    h = 441
    e = np.sqrt(np.convolve(x ** 2, np.ones(882) / 882, "same")[::h])
    on = np.r_[False, e > 0.03 * e.max(), False]
    edge = np.flatnonzero(on[1:] != on[:-1]).reshape(-1, 2)
    for j, (s, t) in enumerate((s, t) for s, t in edge if t - s > 60):
        m = (s + t) // 2 * h
        yield first + j, x[m - 11025:m + 11025]


def main():
    alto_dir, tenor_dir = sys.argv[1:3]
    hz = lambda m: 440 * 2 ** ((m - 69) / 12)
    alto, phase = {}, None
    for d in ("pp", "mf", "ff"):
        for r, first in (("Db3B3", 49), ("C4B4", 60), ("C5Ab5", 72)):
            for m, w in notes(load(f"{alto_dir}/AltoSax.NoVib.{d}.{r}.aiff"), first):
                p, f, ph = partials(w, hz(m))
                alto[d, m] = (p, f)
                if d == "ff" and m == 50:
                    phase = ph
    tenor = {}
    for i, n in enumerate(NAMES):
        x = load(f"{tenor_dir}/{n}.wav")
        p, f, _ = partials(x[len(x) // 4:3 * len(x) // 4], hz(44 + i))
        tenor[44 + i] = (p, f)

    # what softer breath takes away, by frequency: the alto's level against ff, in third octaves
    bands = 100 * 2 ** (np.arange(0, 21) / 3)
    fall = {}
    for d in ("pp", "mf"):
        v = [[] for _ in bands]
        for m in range(49, 81):
            (a, f), (b, _) = alto[d, m], alto["ff", m]
            for k in range(KMAX):
                if a[k] > 0 and b[k] > 0:
                    v[int(np.argmin(abs(np.log(bands / ((k + 1) * f)))))].append(10 * np.log10(a[k] / b[k]))
        y = np.array([np.median(q) if q else 0.0 for q in v])
        y = np.minimum(np.convolve(np.r_[y[0], y, y[-1]], [0.25, 0.5, 0.25], "valid"), 0.0)
        fall[d] = lambda f, y=y: np.interp(np.log(f), np.log(bands), y)

    def near(src, z, width):                       # overtone powers, averaged over the notes about the zone
        s, w = np.zeros(KMAX), np.zeros(KMAX)
        for m, (p, _) in src.items():
            g = np.exp(-0.5 * ((m - z) / width) ** 2)
            ok = ~np.isnan(p)
            s[ok] += g * p[ok]
            w[ok] += g
        return s / np.maximum(w, 1e-30), w

    ff = {m: v for (d, m), v in alto.items() if d == "ff"}
    out = []
    for z in ZONES:
        T, _ = near(tenor, min(max(z, 45), 76), 1.6)
        A, _ = near(ff, max(z, 50), 1.6)
        T, A = 10 * np.log10(T + 1e-9), 10 * np.log10(A + 1e-9)
        part = 0.7 if z <= 70 else 0.7 - 0.05 * (z - 70)       # the tenor's share; above its range, the alto
        loud = part * T + (1 - part) * A
        f = hz(z) * np.arange(1, KMAX + 1)
        for d in ("pp", "mf", "ff"):
            db = loud + (fall[d](f) if d != "ff" else 0)
            a = np.where(f * 2 ** (2 / 12) < TOP, 10 ** (db / 20), 0)
            t = np.arange(N) / N
            y = sum(a[k] * np.cos(2 * np.pi * (k + 1) * t + phase[k]) for k in range(KMAX) if a[k] > 0)
            y *= 6200 / np.sqrt(np.mean(y ** 2))
            assert abs(y).max() < 32767, (z, d, abs(y).max())
            out.append(np.round(y).astype(int))
            print(f"zone {z} {d}: crest {abs(y).max() / 6200:.1f}, overtones dB "
                  + " ".join(f"{v:.0f}" for v in (db - 10 * np.log10(np.sum(a ** 2)))[:16]), file=sys.stderr)
    print("/* SPDX-License-Identifier: GPL-3.0-only */")
    print("/* Generated by tools/gen_sax.py: do not edit. One cycle of the saxophone at every fourth semitone from MIDI note")
    print(f" * {ZONES[0]}, blown softly, medium and hard, built from measured overtone strengths (docs/SAXOPHONE.md). */")
    print(f"enum {{ SAX_LOW = {ZONES[0]}, SAX_ZONES = {len(ZONES)}, SAX_N = {N} }};")
    print("static const int16_t SAX_WAVE[SAX_ZONES][3][SAX_N] = {")
    for i in range(len(ZONES)):
        print("{")
        for d in range(3):
            y = out[3 * i + d]
            print("{" + ",\n".join(",".join(map(str, y[j:j + 20])) for j in range(0, N, 20)) + "},")
        print("},")
    print("};")


main()
