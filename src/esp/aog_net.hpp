#pragma once
// Ethernet (W5500, az RCv1.7 panelen) + AgOpenGPS UDP gépmodul.
// A protokoll a hordozható sprayer::aog::Link-ben van; itt csak a hálózat és a szál.
#include "sprayer_app.hpp"
#include "sprayer/aog.hpp"

#include <string>

namespace aognet {

/// Ethernet indítása (ha a panelen van) és az AgOpenGPS szál. A web is elérhető lesz a kábelen.
bool start(app::Shared *shared, const sprayer::Settings &s);

/// A fő ciklus minden körben: aktuális beállítás + festési állapot be, AgOpenGPS adatok ki.
void exchange(const sprayer::Settings &s, const sprayer::aog::PaintState &paint, app::HwInputs &hw);

/// Diagnosztika (JSON objektum).
std::string diag_json();

} // namespace aognet
