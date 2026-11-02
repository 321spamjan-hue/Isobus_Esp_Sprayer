#pragma once
// A VT object pool átméretezése a terminál valódi méreteire, feltöltés előtt.
//  * maszk-tartalom (pozíció, méret): × (VT maszk szélesség / 480),
//  * fontok: a méretezett betűmérethez legközelebbi (nem nagyobb), a VT által támogatott font,
//  * softkey-k és a working set jelölője: a kép mérete min(gomb szél., gomb mag.) / 80 arányban,
//    a gomb közepére igazítva – így nem négyzetes vagy más arányú gombnál sem lóg ki.
// A méretezendő mezők listáját a pool generátor adja (include/sprayer/vt_scale.hpp).
#include <cstdint>
#include <functional>
#include <vector>

namespace app {

struct ScaleTarget {
    unsigned mask_px = 480;      ///< a VT data mask szélessége (px)
    unsigned key_w = 80;         ///< softkey jelölő szélessége (px)
    unsigned key_h = 80;         ///< softkey jelölő magassága (px)
    /// a VT támogatja-e az adott ISO fontméret-kódot (0..14); üres = mind támogatott
    std::function<bool(std::uint8_t)> font_supported;
    /// a VT ismeri az AUX-N funkció objektumot (VT3+); VT2-nél String Variable-re cseréljük
    bool aux_objects = true;
};

/// A pool méretezett másolata. Ha a méretezés nem lehetséges (sérült tábla), az eredeti másolatát adja.
std::vector<std::uint8_t> scale_pool(const std::uint8_t *pool, std::uint32_t size, const ScaleTarget &t);

/// Ugyanaz darabonként, másolat nélkül (PSRAM nélküli panelen a teljes pool másolata nem fér el):
/// a pool [offset, offset+n) részét a méretezett értékekkel buf-ba írja.
bool scale_chunk(const std::uint8_t *pool, std::uint32_t size, const ScaleTarget &t, std::uint32_t offset,
                 std::uint32_t n, std::uint8_t *buf);

/// A méretezett fontkód (0..14) a tervezési kódból és a maszk-arányból.
std::uint8_t scale_font(std::uint8_t design_code, float factor, const std::function<bool(std::uint8_t)> &supported);

} // namespace app
