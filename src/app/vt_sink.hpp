#pragma once
// A VT kezelőfelület (VtUi) kimenete: hová mennek a "VT parancsok".
//  * RealVtSink    – az ISOBUS terminál (AgIsoStack VirtualTerminalClient)
//  * VirtualScreen – a vezérlőben tárolt virtuális képernyő: a Windows-program (vagy bármely más kliens)
//                    a weben át olvassa (/api/vt), és ugyanazt a poolt rajzolja ki (/api/pool).
// Így a terminál és a Windows-program ugyanazt a felületet, ugyanazzal a logikával mutatja.
#include <cstdint>
#include <atomic>
#include <map>
#include <mutex>
#include <string>

namespace app {

class VtSink {
public:
    virtual ~VtSink() = default;
    virtual bool connected() const = 0;
    virtual bool numeric(std::uint16_t id, std::uint32_t value) = 0;
    virtual bool hide_show(std::uint16_t id, bool show) = 0;
    virtual bool fill_colour(std::uint16_t fill_id, std::uint8_t colour) = 0;
    virtual bool string_value(std::uint16_t id, const std::string &latin1) = 0;
    virtual bool active_mask(std::uint16_t mask) = 0;
    virtual bool softkey_mask(std::uint16_t data_mask, std::uint16_t softkey_mask) = 0;
    /// méret- és pozícióváltás (a szórókeret szakaszai); a koordináták a VT saját pixelében
    virtual bool size(std::uint16_t id, std::uint16_t w, std::uint16_t h) = 0;
    virtual bool position(std::uint16_t parent, std::uint16_t child, std::int16_t x, std::int16_t y) = 0;
    /// a tervezési (480 px) koordináták szorzója erre a kimenetre
    virtual float scale() const { return 1.0f; }
    /// a kezelő által a terminálon beírt érték (a valódi VT már mutatja; a virtuálisnak tárolnia kell)
    virtual void input_echo(std::uint16_t, std::uint32_t) {}
    /// ciklusonként legfeljebb ennyi parancs (CAN terhelés); a virtuálisnál nincs korlát
    virtual int budget() const { return 30; }
};

/// A vezérlőben tárolt virtuális VT képernyő (szálbiztos).
class VirtualScreen final : public VtSink {
public:
    explicit VirtualScreen(std::uint16_t initial_mask) : initial_mask_(initial_mask), mask_(initial_mask) {}

    /// Csak akkor „kapcsolódott”, ha az utóbbi IDLE_MS-ben kérte valaki (Windows-program / web): különben
    /// az állapot törlődik és a hozzá tartozó VtUi sem frissít – így nem foglal RAM-ot, ha senki nem nézi.
    bool connected() const override;
    void touch();   ///< kérés érkezett (json / esemény)
    static constexpr std::int64_t IDLE_MS = 15000;
    bool numeric(std::uint16_t id, std::uint32_t value) override;
    bool hide_show(std::uint16_t id, bool show) override;
    bool fill_colour(std::uint16_t fill_id, std::uint8_t colour) override;
    bool string_value(std::uint16_t id, const std::string &latin1) override;
    bool active_mask(std::uint16_t mask) override;
    bool softkey_mask(std::uint16_t data_mask, std::uint16_t softkey_mask) override;
    bool size(std::uint16_t id, std::uint16_t w, std::uint16_t h) override;
    bool position(std::uint16_t parent, std::uint16_t child, std::int16_t x, std::int16_t y) override;
    void input_echo(std::uint16_t id, std::uint32_t value) override { numeric(id, value); }
    int budget() const override { return 100000; }

    /// {"ver":N,"pool":"...","mask":id,"sk":{..},"num":{..},"hid":{..},"fill":{..},"str":{..},
    ///  "size":{"id":[w,h]},"pos":{"szülő.gyerek":[x,y]}}
    std::string json(const char *pool_version) const;
    std::uint32_t version() const;

private:
    void clear_locked();
    mutable std::mutex mx_;
    std::atomic<std::int64_t> last_touch_ms_{-1000000};
    mutable bool was_active_ = false;
    std::uint32_t ver_ = 1;
    std::uint16_t initial_mask_;
    std::uint16_t mask_;
    std::map<std::uint16_t, std::uint32_t> num_;
    std::map<std::uint16_t, bool> shown_;
    std::map<std::uint16_t, std::uint8_t> fill_;
    std::map<std::uint16_t, std::string> str_;
    std::map<std::uint16_t, std::uint16_t> sk_;
    std::map<std::uint16_t, std::uint32_t> size_;
    std::map<std::uint32_t, std::uint32_t> pos_;   ///< (szülő << 16 | gyerek) → (x << 16 | y)
};

} // namespace app
