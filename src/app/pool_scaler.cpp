#include "pool_scaler.hpp"

#include "sprayer/vt_scale.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace app {
namespace {
// ISO 11783-6 fontméretek (szélesség × magasság, px), a kód sorrendjében
constexpr std::uint8_t FONT_W[15] = {6, 8, 8, 12, 16, 16, 24, 32, 32, 48, 64, 64, 96, 128, 128};
constexpr std::uint8_t FONT_H[15] = {8, 8, 12, 16, 16, 24, 32, 32, 48, 64, 64, 96, 128, 128, 192};

std::uint16_t rd16(const std::uint8_t *p) { return static_cast<std::uint16_t>(p[0] | (p[1] << 8)); }
void wr16(std::uint8_t *p, std::uint16_t v) {
    p[0] = static_cast<std::uint8_t>(v & 0xFF);
    p[1] = static_cast<std::uint8_t>(v >> 8);
}
std::uint16_t clamp16(long v, long lo, long hi) { return static_cast<std::uint16_t>(std::max(lo, std::min(hi, v))); }
} // namespace

std::uint8_t scale_font(std::uint8_t code, float f, const std::function<bool(std::uint8_t)> &supported) {
    if (code > 14) return code;
    auto ok = [&](int c) { return !supported || supported(static_cast<std::uint8_t>(c)); };
    if (std::fabs(f - 1.0f) < 0.05f && ok(code)) return code;
    const float tw = FONT_W[code] * f * 1.05f, th = FONT_H[code] * f * 1.05f;
    int best = -1;
    for (int c = 0; c < 15; ++c) {
        if (FONT_W[c] > tw || FONT_H[c] > th || !ok(c)) continue;
        if (best < 0 || FONT_H[c] > FONT_H[best] || (FONT_H[c] == FONT_H[best] && FONT_W[c] > FONT_W[best])) best = c;
    }
    if (best >= 0) return static_cast<std::uint8_t>(best);
    for (int c = 0; c < 15; ++c)   // semmi sem fér: a legkisebb támogatott
        if (ok(c)) return static_cast<std::uint8_t>(c);
    return 0;
}

namespace {
struct Factors {
    float mf, kf;
    unsigned kw, kh;
};
Factors factors(const ScaleTarget &t) {
    Factors f;
    f.mf = static_cast<float>(t.mask_px > 0 ? t.mask_px : vt::SCALE_DESIGN_MASK_PX) /
           static_cast<float>(vt::SCALE_DESIGN_MASK_PX);
    f.kw = t.key_w > 0 ? t.key_w : vt::SCALE_DESIGN_KEY_PX;
    f.kh = t.key_h > 0 ? t.key_h : vt::SCALE_DESIGN_KEY_PX;
    f.kf = static_cast<float>(std::min(f.kw, f.kh)) / static_cast<float>(vt::SCALE_DESIGN_KEY_PX);
    return f;
}

/// Egy bejegyzés átírása helyben (p: a mező első bájtja, legalább 4 bájt).
void patch(std::uint8_t *p, const vt::ScaleEntry &e, const Factors &f, const ScaleTarget &t) {
    switch (e.kind) {
    case vt::SC_MASK_U16:
        wr16(p, clamp16(std::lround(rd16(p) * f.mf), 1, 65535));
        break;
    case vt::SC_MASK_I16: {
        const auto v = static_cast<std::int16_t>(rd16(p));
        wr16(p, static_cast<std::uint16_t>(static_cast<std::int16_t>(std::lround(v * f.mf))));
        break;
    }
    case vt::SC_FONT:
        *p = scale_font(*p, f.mf, t.font_supported);
        break;
    case vt::SC_KEY_PIC_W:
        wr16(p, clamp16(std::lround(e.w * f.kf), 1, 65535));
        break;
    case vt::SC_KEY_CHILD: {
        // a gyerek (kép) a gomb közepére; ismeretlen méretű gyerek: arányos pozíció
        long x, y;
        if (e.w && e.h) {
            x = std::lround((static_cast<float>(f.kw) - e.w * f.kf) / 2.0f);
            y = std::lround((static_cast<float>(f.kh) - e.h * f.kf) / 2.0f);
        } else {
            x = std::lround(static_cast<std::int16_t>(rd16(p)) * f.kf);
            y = std::lround(static_cast<std::int16_t>(rd16(p + 2)) * f.kf);
        }
        wr16(p, static_cast<std::uint16_t>(std::max(0L, x)));
        wr16(p + 2, static_cast<std::uint16_t>(std::max(0L, y)));
        break;
    }
    default: break;
    }
}

/// VT2: az AUX-N funkció (31) helyett azonos hosszú String Variable (22) szóközökkel – az azonosító marad.
/// A span i. bájtjának új értéke, vagy -1, ha az eredeti marad.
int aux_replacement(const vt::AuxObjectSpan &a, std::uint32_t i) {
    if (i == 2) return 22;
    if (i == 3) return static_cast<int>((a.len - 5) & 0xFF);
    if (i == 4) return static_cast<int>((a.len - 5) >> 8);
    if (i >= 5) return ' ';
    return -1;
}

bool table_fits(std::uint32_t size) {
    for (std::uint32_t i = 0; i < vt::SCALE_ENTRY_COUNT; ++i)
        if (vt::SCALE_MAP[i].offset + 4 > size) return false;
    return true;
}

// A darabonkénti méretezést a VT kliens feltöltés közben ~7 bájtonként hívja (217 kB-os poolnál
// ~31 000-szer). Ha minden hívás a teljes, ~5000 elemes táblán megy végig (a flash-ből olvasva),
// a feltöltés percekig tart. Ezért: a tábla ellenőrzése egyszer (poolméretenként), és a táblában
// – ami offset szerint növekvő – bináris kereséssel csak a darabba eső elemek.
struct TableInfo {
    std::uint32_t size = 0;
    bool known = false;
    bool fits = false;
    bool sorted = false;
};

const TableInfo &table_info(std::uint32_t size) {
    static TableInfo info;
    if (!info.known || info.size != size) {
        info.size = size;
        info.fits = table_fits(size);
        info.sorted = true;
        for (std::uint32_t i = 1; i < vt::SCALE_ENTRY_COUNT; ++i)
            if (vt::SCALE_MAP[i].offset < vt::SCALE_MAP[i - 1].offset) {
                info.sorted = false;
                break;
            }
        info.known = true;
    }
    return info;
}
} // namespace

std::vector<std::uint8_t> scale_pool(const std::uint8_t *pool, std::uint32_t size, const ScaleTarget &t) {
    std::vector<std::uint8_t> out(pool, pool + size);
    if (!table_fits(size)) return out;
    const Factors f = factors(t);
    for (std::uint32_t i = 0; i < vt::SCALE_ENTRY_COUNT; ++i) patch(out.data() + vt::SCALE_MAP[i].offset, vt::SCALE_MAP[i], f, t);
    if (!t.aux_objects) {
        for (std::uint32_t k = 0; k < vt::AUX_OBJECT_COUNT; ++k) {
            const auto &a = vt::AUX_OBJECTS[k];
            if (a.offset + a.len > size || a.len < 5 || pool[a.offset + 2] != 31) continue;
            for (std::uint32_t i = 0; i < a.len; ++i) {
                const int r = aux_replacement(a, i);
                if (r >= 0) out[a.offset + i] = static_cast<std::uint8_t>(r);
            }
        }
    }
    return out;
}

bool scale_chunk(const std::uint8_t *pool, std::uint32_t size, const ScaleTarget &t, std::uint32_t offset,
                 std::uint32_t n, std::uint8_t *buf) {
    if (static_cast<std::uint64_t>(offset) + n > size) return false;
    std::memcpy(buf, pool + offset, n);
    const TableInfo &info = table_info(size);
    if (!info.fits) return true;
    const Factors f = factors(t);
    const std::uint32_t end = offset + n;
    // az első elem, ami még belelóghat a darabba (a mezők legfeljebb 4 bájtosak)
    std::uint32_t first = 0;
    if (info.sorted) {
        const std::uint32_t from = offset >= 3 ? offset - 3 : 0;
        const auto *it = std::lower_bound(vt::SCALE_MAP, vt::SCALE_MAP + vt::SCALE_ENTRY_COUNT, from,
                                          [](const vt::ScaleEntry &e, std::uint32_t v) { return e.offset < v; });
        first = static_cast<std::uint32_t>(it - vt::SCALE_MAP);
    }
    for (std::uint32_t i = first; i < vt::SCALE_ENTRY_COUNT; ++i) {
        const auto &e = vt::SCALE_MAP[i];
        if (e.offset >= end) {
            if (info.sorted) break;
            continue;
        }
        if (e.offset + 4 <= offset) continue;
        std::uint8_t tmp[4];
        std::memcpy(tmp, pool + e.offset, 4);
        patch(tmp, e, f, t);
        for (std::uint32_t b = 0; b < 4; ++b) {
            const std::uint32_t at = e.offset + b;
            if (at >= offset && at < end) buf[at - offset] = tmp[b];
        }
    }
    if (!t.aux_objects) {
        for (std::uint32_t k = 0; k < vt::AUX_OBJECT_COUNT; ++k) {
            const auto &a = vt::AUX_OBJECTS[k];
            if (a.offset >= end || a.offset + a.len <= offset) continue;
            if (a.offset + a.len > size || a.len < 5 || pool[a.offset + 2] != 31) continue;
            for (std::uint32_t i = 0; i < a.len; ++i) {
                const std::uint32_t at = a.offset + i;
                const int r = aux_replacement(a, i);
                if (r >= 0 && at >= offset && at < end) buf[at - offset] = static_cast<std::uint8_t>(r);
            }
        }
    }
    return true;
}

} // namespace app
