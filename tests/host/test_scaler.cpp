// A pool saját méretezésének unit tesztjei (src/app/pool_scaler.cpp).
// A softkey-ikonoknak minden softkey-méretnél a gombon belül, középen kell lenniük.
#include "pool_scaler.hpp"
#include "sprayer/vt_scale.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

namespace {
int failures = 0, checks = 0;
#define CHECK(c)                                                         \
    do {                                                                 \
        ++checks;                                                        \
        if (!(c)) {                                                      \
            ++failures;                                                  \
            std::printf("  HIBA %s:%d: %s\n", __FILE__, __LINE__, #c);   \
        }                                                                \
    } while (0)

std::vector<std::uint8_t> load_pool() {
    std::ifstream f(SPRAYER_POOL_FILE, std::ios::binary);
    return std::vector<std::uint8_t>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}
std::uint16_t rd16(const std::vector<std::uint8_t> &v, std::uint32_t o) {
    return static_cast<std::uint16_t>(v[o] | (v[o + 1] << 8));
}
// a softkey gyerekek: a kép (w×h × kf) a gomb közepén, és a gombon belül
bool keys_fit(const std::vector<std::uint8_t> &p, unsigned kw, unsigned kh, int &n) {
    const float kf = static_cast<float>(std::min(kw, kh)) / static_cast<float>(vt::SCALE_DESIGN_KEY_PX);
    bool ok = true;
    n = 0;
    for (std::uint32_t i = 0; i < vt::SCALE_ENTRY_COUNT; ++i) {
        const auto &e = vt::SCALE_MAP[i];
        if (e.kind != vt::SC_KEY_CHILD || !e.w) continue;
        ++n;
        const int x = rd16(p, e.offset), y = rd16(p, e.offset + 2);
        const float w = e.w * kf, h = e.h * kf;
        if (x + w > kw + 0.5f || y + h > kh + 0.5f) ok = false;
        if (std::fabs(x - (kw - w) / 2.0f) > 1.0f || std::fabs(y - (kh - h) / 2.0f) > 1.0f) ok = false;
    }
    return ok;
}

void design_size_keeps_mask_content(const std::vector<std::uint8_t> &pool) {
    app::ScaleTarget t;
    t.mask_px = 480;
    t.key_w = 80;
    t.key_h = 80;
    const auto out = app::scale_pool(pool.data(), static_cast<std::uint32_t>(pool.size()), t);
    CHECK(out.size() == pool.size());
    int n = 0;
    CHECK(keys_fit(out, 80, 80, n));
    CHECK(n > 20);
    for (std::uint32_t i = 0; i < vt::SCALE_ENTRY_COUNT; ++i) {
        const auto &e = vt::SCALE_MAP[i];
        if (e.kind == vt::SC_MASK_U16 || e.kind == vt::SC_MASK_I16) CHECK(rd16(out, e.offset) == rd16(pool, e.offset));
        if (e.kind == vt::SC_FONT) CHECK(out[e.offset] == pool[e.offset]);
        if (e.kind == vt::SC_KEY_PIC_W) CHECK(rd16(out, e.offset) == e.w);
    }
}

void muller_basic_400_120x80(const std::vector<std::uint8_t> &pool) {
    app::ScaleTarget t;
    t.mask_px = 400;
    t.key_w = 120;
    t.key_h = 80;
    const auto out = app::scale_pool(pool.data(), static_cast<std::uint32_t>(pool.size()), t);
    int n = 0;
    CHECK(keys_fit(out, 120, 80, n));
    bool any = false;
    for (std::uint32_t i = 0; i < vt::SCALE_ENTRY_COUNT; ++i) {
        const auto &e = vt::SCALE_MAP[i];
        if (e.kind == vt::SC_MASK_U16 && rd16(pool, e.offset) == 480) {
            CHECK(rd16(out, e.offset) == 400);   // ×400/480
            any = true;
        }
    }
    CHECK(any);
}

void hd12_like_terminals(const std::vector<std::uint8_t> &pool) {
    app::ScaleTarget t;
    t.mask_px = 576;
    t.key_w = 80;
    t.key_h = 80;
    const auto out = app::scale_pool(pool.data(), static_cast<std::uint32_t>(pool.size()), t);
    int n = 0;
    CHECK(keys_fit(out, 80, 80, n));
    bool any = false;
    for (std::uint32_t i = 0; i < vt::SCALE_ENTRY_COUNT; ++i) {
        const auto &e = vt::SCALE_MAP[i];
        if (e.kind == vt::SC_KEY_PIC_W) CHECK(rd16(out, e.offset) == e.w);   // 80/80 → a softkey kép nem nő
        if (e.kind == vt::SC_MASK_U16 && rd16(pool, e.offset) == 480) {
            CHECK(rd16(out, e.offset) == 576);                                 // a maszk tartalma ×1,2
            any = true;
        }
    }
    CHECK(any);
}

void small_and_wide_keys(const std::vector<std::uint8_t> &pool) {
    for (auto kw : {60u, 64u, 100u, 140u}) {
        for (auto kh : {48u, 60u, 64u, 100u}) {
            app::ScaleTarget t;
            t.mask_px = 600;
            t.key_w = kw;
            t.key_h = kh;
            const auto out = app::scale_pool(pool.data(), static_cast<std::uint32_t>(pool.size()), t);
            int n = 0;
            CHECK(keys_fit(out, kw, kh, n));
            for (std::uint32_t i = 0; i < vt::SCALE_ENTRY_COUNT; ++i) {
                const auto &e = vt::SCALE_MAP[i];
                if (e.kind == vt::SC_KEY_PIC_W)
                    CHECK(rd16(out, e.offset) == static_cast<std::uint16_t>(std::lround(e.w * std::min(kw, kh) / 80.0)));
            }
        }
    }
}

void invalid_sizes_fall_back(const std::vector<std::uint8_t> &pool) {
    app::ScaleTarget t;
    t.mask_px = 0;
    t.key_w = 0;
    t.key_h = 0;
    const auto out = app::scale_pool(pool.data(), static_cast<std::uint32_t>(pool.size()), t);
    int n = 0;
    CHECK(keys_fit(out, 80, 80, n));
    const auto shortp = app::scale_pool(pool.data(), 100, t);   // sérült / rövid pool: változatlan másolat
    CHECK(shortp.size() == 100 && std::memcmp(shortp.data(), pool.data(), 100) == 0);
}

// darabonkénti méretezés (feltöltés közben, másolat nélkül) = a teljes méretezés, bármilyen darabolásnál
void chunked_equals_full(const std::vector<std::uint8_t> &pool) {
    const std::uint32_t size = static_cast<std::uint32_t>(pool.size());
    for (unsigned px : {400u, 480u, 576u, 800u}) {
        app::ScaleTarget t;
        t.mask_px = px;
        t.key_w = px == 400 ? 120 : 80;
        t.key_h = 80;
        const auto full = app::scale_pool(pool.data(), size, t);
        for (std::uint32_t chunk : {1u, 3u, 7u, 1785u, 4096u}) {
            std::vector<std::uint8_t> out(size);
            bool ok = true;
            for (std::uint32_t off = 0; off < size && ok; off += chunk) {
                const std::uint32_t n = std::min(chunk, size - off);
                ok = app::scale_chunk(pool.data(), size, t, off, n, out.data() + off);
            }
            CHECK(ok);
            CHECK(out == full);
        }
    }
    // VT2: AUX objektumok cseréje darabonként is ugyanaz
    app::ScaleTarget v2;
    v2.mask_px = 480;
    v2.aux_objects = false;
    const auto full2 = app::scale_pool(pool.data(), size, v2);
    CHECK(vt::AUX_OBJECT_COUNT > 0 && full2[vt::AUX_OBJECTS[0].offset + 2] == 22);
    std::vector<std::uint8_t> out2(size);
    for (std::uint32_t off = 0; off < size; off += 997) {
        const std::uint32_t n = std::min(997u, size - off);
        app::scale_chunk(pool.data(), size, v2, off, n, out2.data() + off);
    }
    CHECK(out2 == full2);
    std::uint8_t b[8];
    CHECK(!app::scale_chunk(pool.data(), size, app::ScaleTarget{}, size - 4, 8, b));   // túlolvasás

    // sebesség: a feltöltés 7 bájtos darabjai (ESP32-n ez volt percekig tartó)
    app::ScaleTarget t7;
    t7.mask_px = 600;
    t7.key_w = 92;
    t7.key_h = 92;
    std::vector<std::uint8_t> out7(size);
    const auto start = std::chrono::steady_clock::now();
    for (std::uint32_t off = 0; off < size; off += 7)
        app::scale_chunk(pool.data(), size, t7, off, std::min(7u, size - off), out7.data() + off);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
    std::printf("7 bájtos darabolás (%u bájt): %lld ms\n", static_cast<unsigned>(size), static_cast<long long>(ms));
    CHECK(out7 == app::scale_pool(pool.data(), size, t7));
    CHECK(ms < 200);
}

void fonts() {
    using app::scale_font;
    CHECK(scale_font(3, 1.0f, nullptr) == 3);     // 12×16 marad
    CHECK(scale_font(3, 2.0f, nullptr) == 6);     // 24×32
    CHECK(scale_font(5, 1.2f, nullptr) == 5);     // 16×24
    CHECK(scale_font(6, 0.5f, nullptr) == 3);     // 24×32 fele: 12×16
    CHECK(scale_font(2, 0.5f, nullptr) == 0);     // semmi sem fér: legkisebb
    auto only_small = [](std::uint8_t c) { return c <= 3; };
    CHECK(scale_font(6, 1.0f, only_small) == 3);  // nem támogatott: a legnagyobb támogatott, ami belefér
}
} // namespace

int main() {
    const auto pool = load_pool();
    CHECK(pool.size() > 1000);
    if (pool.size() > 1000) {
        design_size_keeps_mask_content(pool);
        muller_basic_400_120x80(pool);
        hd12_like_terminals(pool);
        small_and_wide_keys(pool);
        invalid_sizes_fall_back(pool);
        chunked_equals_full(pool);
    }
    fonts();
    std::printf("%d ellenőrzés, %d hiba\n", checks, failures);
    return failures ? 1 : 0;
}
