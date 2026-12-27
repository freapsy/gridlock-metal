# Bandit 427 · Blood, Mechanik und Metal

Die Testszene verwendet den echten Modellgenerator, Metallflächen, die Räder, die beweglichen Karosserieteile und den Spielrenderer. In der Fahrzeugauswahl entspricht der Bandit dem Typ `VK_MUSCLE`.

## Spiel und Vergleich

Mit den Build-Voraussetzungen aus dem Hauptprojekt im Projektverzeichnis ausführen.

```sh
make -j2 build/bandit
mkdir -p build/bandit-shots
build/bandit metal "$PWD/build/bandit-shots" 2560 180
```

Mit der zusätzlichen Höhe `2560 180 1600` prüft der Test das 16∶10-Format. Die Ausgabe nennt interne und externe Auflösung. Der Test verlangt bei vergrößerter Ausgabe aktives MetalFX. Für einen direkten Vergleich bei voller interner Auflösung gibt es `BANDIT_NATIVE=1`.

Der Test benutzt die Spielwelt ohne Fenster und deaktiviert Spielstände über `look.cpp`. Nach 45 Bildern zum Aufwärmen misst er den Durchsatz inklusive Abschluss der GPU-Arbeit. Der erste Lauf zeigt den stehenden Bandit in der Stadt, der zweite simuliert eine kurze Fahrt mit Verkehr und HUD. Ein Simulationsschritt dauert 1/60 s. Die Aufnahme ist reproduzierbar, im Hintergrund können sich Passanten und Fahrzeuge leicht unterscheiden. Die Ausgaben `cover`, `hood`, `flank`, `rear`, `sunset`, `night` und `drive` sind direkt aus dem Spiel ausgelesene PNGs.

Für Vergleiche beide Stände mit derselben Bildzahl und denselben Optionen ausführen. `NO_STILLS=1` spart die Einzelaufnahmen und deren zusätzliche Renderdurchläufe. `submit p95` misst den Abstand zwischen zwei Einreichungen. Metal kann zwei Bilder gleichzeitig in Arbeit haben. Die gemeldete GPU-Zeit eines einzelnen Kommandopuffers kann sich daher mit der des nächsten Bildes überlappen. Für FPS zählen Bilder geteilt durch die verstrichene Gesamtzeit.

## Bloodshot

```sh
build/bandit mesh build/bandit.raw
python3 -B tools/bandit/pack.py build/bandit.raw build/bandit.glb
```

`pack.py` benötigt NumPy. Es gruppiert die Dreiecke anhand der Materialkennung und ergänzt eine Hohlkehle. Die Datei `bandit_studio.blood` in einer separaten Bloodshot-Arbeitskopie unter `src/examples/flagship/` ablegen. Mit Blood 0.0.23 in dieser Kopie ausführen. `CAR` steht für den absoluten Pfad zum eben erzeugten GLB.

```sh
./scripts/bloodshot build bandit_studio
mkdir -p target/booth
target/bandit_studio --stills "$PWD/target/booth" --at f0,f1 --size 1920x1080 --set "car=$CAR" --set spp=256
```

Die beiden Kameras entsprechen Gesamtansicht und Motorhaube. Die Lichtstreifen machen Unregelmäßigkeiten im Lack sichtbar. Die Studiomaterialien sind eine eigenständige Annäherung. Das Spiel ergänzt unter anderem Zierlinien, Wabengitter, Abnutzung, die durchgehende Schulterlinie und die Spiegelung der Umgebung. Es benötigt zur Laufzeit weder den Offline-Renderer noch die GLB-Datei.

## Welche Änderung wohin gehört

Das Spiel baut den Bandit aus `assets/bandit.bin` und dem Blood-Code in `engine/` auf. Zum Ändern der neuen Form sind weder das Studio-GLB noch eine C++-Kopie des Modells nötig. Der allgemeine CAR1-Leser, die Host-Speicherverwaltung und die Darstellung im Metal-Renderer gehören weiterhin zur nativen Spielschicht.

| Änderung | Zuständige Quelle |
|---|---|
| Materialpalette, 427-Embleme, Geometrieauswahl | [bandit_base.blood](../../engine/mesh/bandit_base.blood) |
| V8, Kühler, Batterie, Filter, Träger, Kofferraum | [bandit_engine.blood](../../engine/mesh/bandit_engine.blood) |
| Innenraum, Sitzpolster, Türverkleidungen, Lenkrad, Skalen | [bandit_cabin.blood](../../engine/mesh/bandit_cabin.blood) |
| Karosserieteile, Speichen, Frontlippe und Spoiler | [bandit_exterior.blood](../../engine/mesh/bandit_exterior.blood) |
| Sitzprofile, gedrehte Flächen an Scheinwerfern, Felgen und Auspuff | [bandit_surface.blood](../../engine/mesh/bandit_surface.blood) |
| Materialnamen, Normalen, UVs, Flächengruppen, Deckelinnenseiten, Straßenschmutz | [bandit_import.blood](../../engine/mesh/bandit_import.blood) |
| Haubenkamera, Zeigerausschlag, Sichtbarkeit und Teile für die Explosion | [bandit.blood](../../engine/bandit.blood), [car_hurt.blood](../../engine/car_hurt.blood), [car_break.blood](../../engine/car_break.blood) |
| Speicherübergabe und Zuordnung zu den bestehenden GPU- und Karosserieplätzen | [bandit.h](../../src/bandit.h), [vehicles.h](../../src/vehicles.h), [crash.h](../../src/crash.h), [camera.h](../../src/camera.h) |

### Schnittstelle und Tests

`grid_bandit_build` erhält die Bauteilnummer, die Detailstufe und den Radradius. Ein erster Durchgang ermittelt die nötigen Puffergrößen. Bei `-6` fehlt Platz für Befehle, bei `-3` für die gemeldeten Vertex- und Indexzahlen. Der Host stellt die Puffer bereit und übernimmt nur vollständige Ergebnisse. Die zusätzlichen Formen werden beim Laden erzeugt. Während der Fahrt liefert `grid_bandit_view` pro sichtbarem Bandit die Anzeige und die sichtbaren Baugruppen.

Die ersten acht Plätze sind die Bits für Fahrersitz, Beifahrersitz, Armaturenbrett, Motor, Kühler, Batterie, Frontträger und Luftfilter. Bei einer Erweiterung müssen die Platznummern im Blood-Modell, in `bandit_unit` und im Adapter übereinstimmen. Für mehr als acht Plätze muss zuerst die Maske in Simulation und Aufnahme wachsen. Die übrigen Fahrzeuge erhalten für gewöhnliche Trümmer den Wert `unit = -1`.

```sh
make blood-test
make -j2 build/bandit build/bandit_parts
build/bandit mesh build/bandit.raw
```

Der Export enthält Dreiecke mit jeweils drei Vertices in Modellkoordinaten, jeweils 40 Byte gemäß `mesh.Vertex`. Für Versionsvergleiche die drei Punkte jedes Dreiecks mit ihrer Reihenfolge vergleichen. Die Reihenfolge ganzer Dreiecke darf sich durch die getrennte Erzeugung von Profilen und Grundkörpern ändern.

### Renderer

* `src/renderer.h` berechnet Basislack, Glanz der Klarlackschicht, Metallicpartikel, matte Streifen, Zierlinien und Spritzschmutz. Die glatte Türfläche nutzt die lokale Hochachse nur im unverformten Zustand. Für beschleunigte Materialprogramme müssen `famOf`, die Materialauswahl in `FS_SCENE`, die Zeichenlisten und die Aufwärmphase in `src/game.h` zusammenpassen.
* Die Stadtspiegelung hat bei Ultra pro Seite 512 × 512 Texel. Die Tiefe im Alphakanal des HDR-Bilds korrigiert die Position naher Fassaden auf dem Lack. Beim Aktualisieren wird eine Seite pro Bild erneuert. In Bewegung sind daher zeitliche Abweichungen zwischen den Seiten möglich. Die Spiegelung bildet die statische Stadt ab.
* `src/gfx_metal.mm` übernimmt die Tiefenauflösung aus Sample 0 für die Nachbearbeitung und die Aktualisierung der geänderten Reflexionsseite einschließlich der kleineren Texturstufen. Die vier Farbsamples bleiben erhalten. Oberflächendetails nutzen einzelne R16-Kanäle. Die Benutzeroberfläche verwendet weiter die gepackte Textur.
* Bei Ultra auf Metal bleibt der Skalierungsfaktor auf 1. Die 3D-Szene nutzt bis zu 1920 Pixel Breite im Seitenverhältnis des Displays. Auf größeren Bildschirmen skaliert MetalFX vor dem Zeichnen des HUD hoch. Eine separate App lässt sich mit `make -j2 app APP="build/Ultra/GRIDLOCK Blood.app"` erzeugen. Ultra im Grafikmenü wählen.

## Grenzen der Messung

Eine Durchschnittsrate über 60 FPS garantiert keine Bildabstände unter 16,67 ms. Für die Abnahme sind auch Ausreißer, längere Fahrten, dichter Verkehr, Regen, Nacht und das echte Spielfenster zu prüfen. Konkurrierende Builds und Grafiktests auf demselben Rechner beeinflussen die Messung. Die Studioaufnahmen werden offline berechnet und zählen bei den FPS nicht mit.

Zum Wiederholen im Terminal oder per Doppelklick auf `tools/bandit/M4-Test.command` wird das Messprogramm bei Bedarf neu gebaut. Es läuft mit derselben Host-Optimierung wie das Spiel (`-O2`). `wall budget` vergleicht den Durchschnitt mit 16,67 ms pro Bild. `submit > 16.67 ms` zählt separat die verspäteten Einreichungen. Durch die Arbeit an überlappenden Bildern kann ihre Anzahl von den tatsächlich verspätet angezeigten Bildern abweichen. Einreichungszeiten messen keine Bildschirmpräsentation.

## Innenraum, Mechanik und Schäden

Für den separaten Test das Spiel mit den vorhandenen Abhängigkeiten bauen. Das Programm nutzt die echte Stadt und Metal ohne Fenster. Es benötigt keine Spielstände.

```sh
make -j2 build/bandit_parts app APP='build/BanditBlood/GRIDLOCK Blood.app'
mkdir -p build/teile-test
GRIDLOCK_SAVES='' build/bandit_parts "$PWD/build/teile-test" 2560
```

- `engine/mesh/bandit_import.blood` trennt zusammenhängende Gruppen der importierten Geometrie beim Laden nach Befestigungspunkt. Das Modell hat die Fahrzeugnase in +X, Höhe in +Y und die Beifahrerseite in +Z. Bei einem neuen Spenderfahrzeug sind die Grenzen in `b_owner` sowie die Kameras zu prüfen.
- `CarArt::take` fasst Sitze und Armaturenbrett für das intakte Fahrzeug mit der Karosserie zusammen. Die Innenseiten der Deckel erscheinen erst bei der Einzelteildarstellung. Motorraum und Gepäckraum haben eigene Sichtbarkeitsprüfungen. Das Auslesen der beiden großen Instrumente erfolgt in der Nähe aus Motordrehzahl und Betrag der Geschwindigkeit in `VehS`. Die drei kleinen Skalen sind Dekoration.
- `engine/car_hurt.blood` entscheidet weiterhin über die Kombination der ausgestoßenen Teile, ihre Masse und den Impuls. `Garage::explode` verwendet dazu beim Bandit acht passende Baugruppen. Ihr jeweiliges Zentrum und ihre Halbausdehnungen kommen aus dem fertigen Modell. Jedes Teil hat eine orientierte Kollisionsbox. Der Motor trägt seine Riemen und Leitungen als gemeinsame Baugruppe.
- `Vehicle::ejected` und `VehS::ejected` merken sich die herausgelösten Baugruppen auch für die Wiedergabe. Ausgebrannte Teile bleiben nur dann im Wrack, wenn sie nicht ausgeworfen wurden. Die Scheinwerfer verwenden separat die vorhandenen Karosserieplätze. Getriebe, Achsen und weitere Standardteile behalten die allgemeinen Modelle. Die übrigen Fahrzeuge nutzen ihren bisherigen Weg.
- `tests/bandit_parts.cpp` stellt für die Detailkameras Türen und Verkleidungen über den Zeichenstand des Spiels ein. Die Explosion entsteht über `Garage::explode`. Die Bilder `blast` und `wreck` zeigen den simulierten Ablauf. Nur für `parts` und `block` werden die separat liegenden Teile im letzten Bild zur Inspektion geordnet.
- Der Test prüft Geometrie, Einbauposition, Maße und Eindeutigkeit. Danach durchläuft er 32 zusätzliche Kombinationen von Startwert und Ausrichtung und prüft das Ergebnis im aufgezeichneten Fahrzeugzustand. Ein fehlender Motor oder eine der optionalen Baugruppen, die in allen 32 Fällen immer fehlt oder immer abreißt, führt zu einem Fehler.

### Kameras im Fahrbetrieb

Das Diagnoseprogramm `play` lässt den Fahrer in den Bandit einsteigen und mit der normalen Kamerataste zwischen naher und weiter Verfolgung, Haubenansicht und Cockpit wechseln. Für die Haubenkamera wird beim Bandit die Oberkante des hochaufgelösten Deckels gemessen. Der Lufteinlass muss unter der Sichtlinie bleiben. Der Bezugspunkt bleibt auch bei abgerissener Haube erhalten.

```sh
make build/play
mkdir -p build/fahrersicht
printf '%s\n' 'hour 15' 'go -42 2.5 0' 'clear' 'drive 4' 'state' 'shot view0' \
  'tap camera' 'wait 55' 'shot view1' 'tap camera' 'wait 55' 'shot view2' \
  'tap camera' 'wait 55' 'shot view3' 'key up 93' 'state' 'shot drive' \
  | GRIDLOCK_SAVES='' QUALITY=3 build/play metal "$PWD/build/fahrersicht" 2560 1440
```
