/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (DOPPELGAENGER) */
/* DOPPELGAENGER: an ensemble. Up to four more players on each side, every one a little late and a little out of tune in
 * his own way: a slow wave in turned phases, a quicker, smaller one (as in the string machines), and a human wandering. */
#include "FxCore.h"
using namespace fx;

enum { DOUBLE, RATE, DEPTH, DRIFT, SPREAD, TONE, LOWCUT, MIX };
const Spec &fxSpec()
{
    static const Spec s{
        "DOPPELG\xC3\x84NGER", "DOPPELGAENGER", "doppelgaenger", "ENSEMBLE CHORUS", 0xffff3fb4u, 1, Lay::L2,
        {{"double", "Double", 0, 1, 0.5f}, {"rate", "Rate", 0.05f, 6, 0.45f, Unit::Hz, 0.7f}, {"depth", "Depth", 0, 1, 0.45f}, {"drift", "Drift", 0, 1, 0.3f},
         {"spread", "Spread", 0, 1, 0.8f}, {"tone", "Tone", -1, 1, 0}, {"lowcut", "Low Cut", 20, 600, 140, Unit::Hz, 150, nullptr, "OFF"}, {"mix", "Mix", 0, 1, 1}},
        DOUBLE, "DOUBLE", {RATE, DEPTH, SPREAD, MIX}, {RATE, DEPTH, DRIFT, SPREAD, TONE, LOWCUT, MIX},
        {{"INIT", {}},
         {"STRING MACHINE", {{DOUBLE, 0.85f}, {RATE, 0.6f}, {DEPTH, 0.55f}, {DRIFT, 0.15f}, {TONE, 0.15f}, {LOWCUT, 180}}},
         {"SECOND SINGER", {{DOUBLE, 0.3f}, {RATE, 0.2f}, {DEPTH, 0.35f}, {DRIFT, 0.8f}, {LOWCUT, 120}}},
         {"FUNHOUSE MIRROR", {{DOUBLE, 1}, {RATE, 3.2f}, {DEPTH, 0.75f}, {DRIFT, 0.5f}, {SPREAD, 1}, {TONE, 0.3f}}}}};
    return s;
}
namespace
{
struct Twins : Engine {
    double sr = 48000; std::vector<float> b[2]; int w = 0, mask = 0; Smooth sD, sRate, sDep, sDr, sSp, sMix; Biquad hp[2], tl[2], th[2], lp[2]; double ph = 0, ph2 = 0; float cut = -1, tone = -9, dr[8] = {}, to[8] = {}; int cnt[8] = {}; unsigned rng = 77;
    float rnd() { rng = rng * 1664525u + 1013904223u; return (float)(rng >> 8) / 16777216.0f; }
    void prepare(double r, int) override { sr = r; int n = 1; while (n < sr * 0.06) n <<= 1; mask = n - 1; for (auto &q : b) q.assign((size_t)n, 0); for (auto *s : {&sD, &sRate, &sDep, &sDr, &sSp, &sMix}) s->prepare(sr, 50); for (auto &q : lp) q.lp(std::min(13000.0, sr * 0.45), 0.7, sr); reset(); }
    void reset() override { for (int c = 0; c < 2; c++) { std::fill(b[c].begin(), b[c].end(), 0.0f); hp[c].reset(); tl[c].reset(); th[c].reset(); lp[c].reset(); } w = 0; ph = ph2 = 0; cut = -1; tone = -9; rng = 77; for (int k = 0; k < 8; k++) dr[k] = to[k] = 0, cnt[k] = 0; for (auto *s : {&sD, &sRate, &sDep, &sDr, &sSp, &sMix}) s->first = true; }
    void process(float *L, float *R, int n, const float *p, const Host &) override
    {
        if (p[LOWCUT] != cut) { cut = p[LOWCUT]; for (auto &q : hp) q.hp(cut, 0.7071, sr); }
        if (p[TONE] != tone) { tone = p[TONE]; for (int c = 0; c < 2; c++) { tl[c].shelf(false, 400, -4 * tone, sr); th[c].shelf(true, 2800, 7 * tone, sr); } }
        const float kd = coef(260, sr); static const float base[] = {9.3f, 13.1f, 17.7f, 22.9f}, off[] = {0, 0.37f, 0.71f, 0.13f};
        for (int i = 0; i < n; i++) {
            const float d = sD(p[DOUBLE]), rate = sRate(p[RATE]), dep = sDep(p[DEPTH]), dri = sDr(p[DRIFT]), sp = sSp(p[SPREAD]), mx = sMix(p[MIX]);
            ph += rate / sr; if (ph >= 1) ph -= 1; ph2 += (rate * 7.7 + 1.1) / sr; ph2 -= std::floor(ph2);
            float *io[2] = {L, R}, v[2] = {}; for (int c = 0; c < 2; c++) { const float x = cut > 21 ? hp[c](io[c][i]) : io[c][i]; b[c][(size_t)w] = x; }
            /* the players come in one after the other */
            const float many = 1 + 3 * d; float pow_ = 0;
            for (int k = 0; k < 4; k++) {
                const float a = clamp(many - (float)k, 0, 1) * std::min(1.0f, d * 5); if (a <= 0) continue; pow_ += a * a;
                for (int c = 0; c < 2; c++) {
                    const int id = 2 * k + c; if (--cnt[id] <= 0) { cnt[id] = (int)(sr * (0.2 + 0.6 * rnd())); to[id] = 2 * rnd() - 1; } dr[id] = to[id] + kd * (dr[id] - to[id]);
                    const double f = ph + off[k] + 0.25 * c, f2 = ph2 + off[k] * 1.7 + 0.31 * c;
                    /* slower waves may be deeper: the detune stays musical at every RATE */
                    const float deep = dep * std::min(4.2f, 2.6f / (0.35f + rate)), ms = base[k] + 0.9f * (float)c + deep * (float)std::sin(6.283185307179586 * f) + dep * 0.09f * (float)std::sin(6.283185307179586 * f2) + dri * 1.6f * dr[id];
                    const float pos = (float)(w + mask + 1) - std::max(1.0f, ms) * 0.001f * (float)sr; const int j = (int)pos; const float t = pos - (float)j; const auto at = [&](int q) { return b[c][(size_t)((j + q) & mask)]; };
                    const float y0 = at(-1), y1 = at(0), y2 = at(1), y3 = at(2), y = (((0.5f * (y3 - y0) + 1.5f * (y1 - y2)) * t + (y0 - 2.5f * y1 + 2 * y2 - 0.5f * y3)) * t + 0.5f * (y2 - y0)) * t + y1;
                    /* neighbours to the left and right in turn */
                    const float side = ((k & 1) == c ? 1.0f : -1.0f) * sp, near = std::sqrt(0.5f * (1 + side)), far = std::sqrt(0.5f * (1 - side)); v[c] += y * a * near; v[1 - c] += y * a * far;
                }
            }
            const float nrm = 0.80f / std::sqrt(1 + pow_ * 0.55f) * std::min(1.0f, 0.5f + d);
            for (int c = 0; c < 2; c++) { const float y = th[c](tl[c](lp[c](v[c] * nrm))), x = io[c][i], wet = x * (1 - 0.30f * d) + y; io[c][i] = x + mx * (wet - x); }
            w = (w + 1) & mask;
        }
        m[0] = (float)ph; m[1] = 1 + 3 * p[DOUBLE]; float pk = 0; for (int i = 0; i < n; i++) pk = std::max(pk, std::fabs(L[i])); m[2] = pk; m[3] = dr[0];
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Twins>(); }
