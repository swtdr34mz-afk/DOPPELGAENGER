#include "fxtest.h"
static double clicks(const Buf &b, size_t from = 4800) { fx::Biquad h1, h2; h1.hp(6000, 0.7, 48000); h2.hp(6000, 0.7, 48000); double m = 0; for (size_t i = 0; i < b.size(); i++) { const float y = h2(h1(b[i])); if (i > from) m = std::max(m, (double)std::fabs(y)); } return m; }
enum { DOUBLE, RATE, DEPTH, DRIFT, SPREAD, TONE, LOWCUT, MIX };
void pluginTests()
{
    { auto v = values(); v[DOUBLE] = 0; auto in = drums(48000, 1), o = run(v, in, 48000); double d = 0; for (size_t i = 0; i < in.L.size(); i++) d = std::max(d, (double)std::fabs(o.L[i] - in.L[i])); CHECK(d < 1e-4, "DOUBLE 0 is not the original (%.4f)", d); }
    for (float r : {0.1f, 1.0f, 6.0f}) { auto v = values(); v[DOUBLE] = 1; v[DEPTH] = 1; v[RATE] = r; auto o = run(v, sine(48000, 8, 440, -12), 48000); double lo = 99, hi = -99; for (size_t i = 48000; i + 2400 < o.L.size(); i += 2400) { const double l = rms(o.L, i, i + 2400); lo = std::min(lo, l); hi = std::max(hi, l); } std::printf("  RATE %.1f: moves %.1f dB, level %+.1f dB, clicks %.4f\n", (double)r, hi - lo, rms(o.L, 48000) + 15, clicks(o.L)); CHECK(hi - lo > 1.5, "nothing moves"); CHECK(clicks(o.L) < 0.01, "clicks"); CHECK(std::fabs(rms(o.L, 48000) + 15) < 4, "level"); }
    { auto v = values(); v[DOUBLE] = 1; auto in = sine(48000, 3, 45, -12), o = run(v, in, 48000); CHECK(std::fabs(rms(o.L, 48000) - rms(in.L, 48000)) < 4, "the bass wobbles"); }
}
