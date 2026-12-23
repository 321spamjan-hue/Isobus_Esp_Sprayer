# ISOBUS-Demostick – Entwicklungsstand

Eigenständiges ISOBUS-Projekt, getrennt vom INUMA-Wiederaufbau. Basis: Balogh Dávid, GPLv3, v0.8.4, Commit `3eb69f1bf3a7947f1ddac3fff5684344a8cd65d2`.

## Erster eigener Schritt
Nur für das ausgangslose AgIsoAuxInputs-Profil: beim erstmaligen Start Fahrgeschwindigkeit und Durchfluss simulieren, Druck berechnen und den virtuellen Tank füllen. Gespeicherte Einstellungen und Tankfüllung bleiben bei Neustarts erhalten. Die Hauptschaltung beginnt ausgeschaltet; echte Ausgänge sind hardwareprofilseitig nicht verfügbar. RCv1.7 bleibt unverändert. Gestängeautomatik ist ein späteres separates Thema.

## Validierung
- Original-Host-Kerntests lokal: 506 Prüfungen / 0 Fehler.
- Original-Hydrauliktests lokal: 143 Prüfungen / 0 Fehler.
- Erweiterter Host-Kerntest lokal: 516 Prüfungen / 0 Fehler (10 neue Demo-Prüfungen).
- Original-CI: 11/11 Tests erfolgreich, einschließlich vier VT-Konfigurationen (Basiscommit).
- ESP32-Firmware-Build, ISOBUS-Integrationstest des geänderten Stands und realer Terminaltest stehen noch aus; keine Freigabe zur Verwendung im Feld.
