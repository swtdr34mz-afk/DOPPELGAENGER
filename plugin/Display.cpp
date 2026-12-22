/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (DOPPELGÄNGER) */
/* Two heads, face to face, and the sound between them. DOUBLE adds more of them behind, the wave wobbles as the ensemble does. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    float lev = 0, dbl = 0, dep = 0, rate = 0, ph = 0, t = 0, spread = 0, shown = -1; int still = 0;
    bool advance(const fx::View &v) override
    {
        const float x = juce::jlimit(0.0f, 1.0f, (fx::lin2db(v.meter(2)) + 48) / 42); lev += (x - lev) * (x > lev ? 0.6f : 0.12f); const auto to = [](float &a, float b) { a += (b - a) * 0.25f; }; to(dbl, v.value(0)); to(dep, v.value(2)); to(spread, v.value(4)); rate = v.value(1); if (lev > 0.01f) { ph += v.dt * rate; t += v.dt; }
        const float s = lev * 30 + dbl * 20 + dep * 14 + spread * 11 + t + rate; still = std::abs(s - shown) < 0.004f ? still + 1 : 0; shown = s; return still < 3;
    }
    static juce::Path face(float x, float s)
    {
        static const float q[][6] = {{9, -36, 16, -30, 17, -21}, {17.3f, -18.5f, 16.2f, -17, 16.6f, -15}, {18, -11.5f, 22.5f, -7, 23.2f, -4.6f}, {23.4f, -3, 20.5f, -2.6f, 18.6f, -2.2f}, {18.2f, -1, 20.6f, 0, 20.2f, 1.6f}, {19.9f, 2.6f, 18.6f, 2.7f, 18.4f, 3.1f}, {19.4f, 3.6f, 20.2f, 4.6f, 19.3f, 6}, {18.6f, 7, 17.6f, 7.2f, 17.8f, 8.4f}, {18.8f, 11, 18, 14.5f, 13.5f, 15}, {9.5f, 15.4f, 6, 14.5f, 3.6f, 17.5f}, {2, 22, 3, 28, 5, 32}, {9, 37, 19, 38, 23, 56}};
        juce::Path p; p.startNewSubPath(x - s * 27, 103); p.cubicTo(x - s * 24, 86, x - s * 13, 85, x - s * 13.5f, 72); p.cubicTo(x - s * 14, 64, x - s * 21, 58, x - s * 21, 38); p.cubicTo(x - s * 21, 20, x - s * 12, 9, x, 9); for (auto &c : q) p.cubicTo(x + s * c[0], 46 + c[1], x + s * c[2], 46 + c[3], x + s * c[4], 46 + c[5]); return p;
    }
    void draw(const fx::View &v, const fx::Layer &layer) override
    {
        layer([](fx::Canvas &c) { c.g.setGradientFill({c.a.withMultipliedBrightness(0.17f), c.A / 2, 50, Colour(0xff050206), c.A, 50, true}); c.g.fillAll(); }, 0);
        const float gap = 0.13f + 0.045f * spread;
        const auto X = [&](fx::Canvas &c, int e) { const float q = e ? -1.0f : 1.0f; return c.A * (0.5f - q * gap) + q * 0.8f * dep * std::sin(6.2831853f * ph + (float)e * 1.6f); };
        const auto each = [](auto f) { f(0, 1.0f); f(1, -1.0f); };
        layer([&](fx::Canvas &c) { each([&](int e, float q) { const float x = X(c, e); auto p = face(x, q); p.closeSubPath(); c.g.setGradientFill({c.a.withAlpha(0.02f), x - q * 20, 0, c.a.withAlpha(0.30f), x + q * 24, 0, false}); c.g.fillPath(p); }); }, 0);
        layer([&](fx::Canvas &c) { each([&](int e, float q) { for (int k = 4; k >= 1; k--) { const float on = juce::jlimit(0.0f, 1.0f, dbl * 4 - (float)k + 1); if (on > 0.02f) c.stroke(face(X(c, e) - q * (float)k * (3.4f + dep * 1.6f * std::sin(6.2831853f * ph + (float)k)), q), 0.6f, c.a.withAlpha(0.55f * on / (0.6f + 0.55f * (float)k))); } }); }, 0.25f);
        layer([&](fx::Canvas &c) { each([&](int e, float q) { c.stroke(face(X(c, e), q), 1.0f, c.hi.withAlpha(e ? 0.88f : 1.0f)); }); }, 0.95f);
        const int many = 1 + juce::roundToInt(dbl * 4);
        const auto wave = [&](fx::Canvas &c, int k) { juce::Path p; for (int i = 0; i <= 160; i++) { const float q = (float)i / 160, e = 0.25f + 0.75f * std::exp(-std::pow((q - 0.5f) / 0.23f, 2.0f)), y = 50 + (1 + (17 - 2 * (float)k) * lev) * e * std::sin(q * fx::PI * 7 - t * 2.4f + (float)k * (0.25f + 0.5f * dep) + dep * 0.8f * std::sin(6.2831853f * ph + (float)k)); i ? p.lineTo(c.A * q, y) : p.startNewSubPath(0, y); } c.stroke(p, k ? 0.6f : 1.1f, k ? c.a.withAlpha(0.55f - 0.08f * (float)k) : c.hi); };
        layer([&](fx::Canvas &c) { for (int k = many - 1; k >= 1; k--) wave(c, k); }, 0.25f);
        layer([&](fx::Canvas &c) { wave(c, 0); }, 0.85f);
        layer([&](fx::Canvas &c) { c.text("VOICES  " + juce::String(1 + juce::roundToInt(v.meter(1) > 0 ? v.meter(1) : 1 + 3 * dbl)), 7, 12.5f, 7.6f, c.hi); c.text(juce::String(rate, 2) + " Hz", c.A - 17, 12.5f, 7.6f, c.hi, 1); }, 0.45f);
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }
