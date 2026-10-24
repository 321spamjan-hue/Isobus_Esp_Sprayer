#pragma once
// Task Controller kapcsolat: eszközleíró (DDOP) a beállításokból, TC-BAS dokumentáció,
// TC-SEC automatikus szakaszvezérlés, TC-GEO előírt érték (kijuttatási térkép).
#include "sprayer_app.hpp"

#include <cstdint>
#include <memory>

namespace app {

/// DDOP felépítése a beállításokból. Külön függvény, hogy PC-n tesztelhető legyen.
bool build_ddop(isobus::DeviceDescriptorObjectPool &pool, const sprayer::Settings &s, std::uint64_t client_name);

class TcLink {
public:
    TcLink(Shared &shared, std::shared_ptr<isobus::PartneredControlFunction> tc,
           std::shared_ptr<isobus::InternalControlFunction> ecu);
    ~TcLink();

    /// Ciklikus hívás a vezérlő szálból (zár nélkül; a pillanatképből dolgozik).
    void update(const Snapshot &snap);
    bool connected() const;
    unsigned uploads() const { return uploads_; }

private:
    static bool on_request_value(std::uint16_t element, std::uint16_t ddi, std::int32_t &value, void *self);
    static bool on_value_command(std::uint16_t element, std::uint16_t ddi, std::int32_t value, void *self);

    Shared &shared_;
    std::shared_ptr<isobus::InternalControlFunction> ecu_;
    std::shared_ptr<isobus::TaskControllerClient> client_;
    std::shared_ptr<isobus::DeviceDescriptorObjectPool> ddop_;
    std::uint32_t ddop_hash_ = 0;
    bool pending_reupload_ = false;
    bool started_ = false;
    unsigned uploads_ = 0;
    std::uint16_t last_sections_ = 0xFFFF;
    bool last_work_ = false;
    std::int32_t last_tank_ml_ = -1;
    std::int32_t last_rate_ = -1;
};

} // namespace app
