<p align="center">
  <img src="docs/images/banner.jpg" alt="Flying Cars for GTA VI" width="100%">
</p>

<h1 align="center">Flying Cars for GTA VI</h1>

<p align="center">
  <a href="https://github.com/iMex6K/FlyingCarsGTAVI/releases/latest"><img src="https://img.shields.io/github/v/release/iMex6K/FlyingCarsGTAVI?style=for-the-badge&label=release&color=ff5c96" alt="Neuestes Release"></a>
  <a href="https://github.com/iMex6K/FlyingCarsGTAVI/releases"><img src="https://img.shields.io/github/downloads/iMex6K/FlyingCarsGTAVI/total?style=for-the-badge&label=downloads&color=ffb347" alt="Downloads"></a>
  <a href="https://github.com/iMex6K/FlyingCarsGTAVI/actions/workflows/build.yml"><img src="https://img.shields.io/github/actions/workflow/status/iMex6K/FlyingCarsGTAVI/build.yml?branch=main&style=for-the-badge&label=build" alt="Build status"></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/iMex6K/FlyingCarsGTAVI?style=for-the-badge&color=8a5cff" alt="Lizenz"></a>
  <br>
  <img src="https://img.shields.io/badge/GTA%20VI-1.0.2.1-1f1f2e?style=for-the-badge" alt="GTA VI 1.0.2.1">
  <a href="https://github.com/letilav0/VISE"><img src="https://img.shields.io/badge/VISE-0.3.1%2B-1f1f2e?style=for-the-badge" alt="VISE 0.3.1+"></a>
  <a href="https://github.com/iMex6K/FlyingCarsGTAVI/stargazers"><img src="https://img.shields.io/github/stars/iMex6K/FlyingCarsGTAVI?style=for-the-badge&color=ffd678" alt="Stars"></a>
</p>

<p align="center"><a href="README.md">English</a> | <b>Deutsch</b></p>

<p align="center"><b>Ruf CJ an und die Autos fliegen.</b> Der Flying-Cars-Cheat aus GTA San Andreas, jetzt in GTA VI.</p>

Ruf im Handy "Carl Johnson" an (oder tippe `RIPAZHA`), spiel deinen eigenen Aktivierungssound ab, zieh bei Tempo
die Nase hoch und dein Auto hebt ab. Es fliegt wie in San Andreas: Es fliegt dahin, wohin die Nase zeigt,
behält seinen Schwung, rutscht durch Kurven und verliert Auftrieb, wenn es zu langsam wird. Ein paar
Sekunden nach dem Abheben verstummt das Radio und dein eigenes Fluglied wird eingeblendet. Bei
Höchstgeschwindigkeit bekommt das Bild den Nitro-Look des Spiels.

> [!WARNING]
> ## 🔇 Keine Sounds, keine Musik, kein CJ-Bild enthalten
> **Das Lied, der Sprachsatz "here we go again" und das CJ-Kontaktbild aus dem Video und den Screenshots sind NICHT im Mod enthalten.**
> Sie sind urheberrechtlich geschützt, deshalb ist nichts davon im Download. Ohne eigene Dateien spielt der
> Mod selbst keinen Sound ab und der Kontakt behält das Bild aus dem Spiel. Leg deine eigenen MP3s und dein Bild dazu, siehe
> [Eigene Sounds und eigenes Bild](#eigene-sounds-und-eigenes-bild).

<p align="center"><b><a href="https://streamable.com/aare53">▶ Demo-Video ansehen</a></b></p>

<p align="center">
  <img src="docs/images/flying-city.jpg" alt="Flug zwischen den Hochhäusern in Downtown" width="49%">
  <img src="docs/images/flying-airport.jpg" alt="Flug über den Flughafen bei Sonnenuntergang" width="49%">
</p>
<p align="center">
  <img src="docs/images/phone-contact.jpg" alt="Der Kontakt Carl Johnson im Handy" width="40%">
  <br>
  <sub>Ruf in den Kontakten "Carl Johnson" an, um den Cheat ein- oder auszuschalten.</sub>
</p>

> Spaß-Mod für den Einzelspieler. Nicht mit Rockstar Games oder Take-Two verbunden oder von ihnen unterstützt.

## Funktionen

- Ein- und Ausschalten per **Anruf**: Der Kontakt "Joey" heißt jetzt "Carl Johnson", mit deinem eigenen Bild
- Ein- und Ausschalten per **Tastatur** (`RIPAZHA` oder `Strg` + `Umschalt` + `U`) oder **Controller** (Steuerkreuz-Kombo)
- Flugmodell wie in San Andreas: Schwung, Rutschen, Schräglage, Auftrieb abhängig vom Tempo
- Das Auto behält in der Luft seine normale Beschleunigung, Bremsen und Höchstgeschwindigkeit
- Der Motor klingt beim Fliegen wie auf der Straße (kein Heulen am Drehzahlbegrenzer)
- Kein Herumwirbeln mehr nach einem Stoß: In der Luft steuert das Script die Drehung des Autos
- Optionales Fluglied mit Ein- und Ausblenden, das Radio geht aus und danach wieder an
- Optionaler Aktivierungssound und eine kleine Meldung auf dem Bildschirm
- Nitro-Bildeffekt, der sich bei Höchstgeschwindigkeit aufbaut
- Der Cheat startet immer ausgeschaltet

## Voraussetzungen

- GTA VI, Xbox-Series-Build **1.0.2.1**, auf einem LarpCity-basierten Emulator (getestet mit CNF / LarpCity v1.2.6)
- [VISE](https://github.com/letilav0/VISE) **0.3.1** oder neuer mit `vise-luau.asi` (die Luau-Script-Laufzeit)

Das Script allein bringt dir fliegende Autos, die Tastatur- und Controller-Kombos und den Kontaktnamen im
Handy. Das Plugin ergänzt Sound, Musik, die Meldung, den Motorsound-Fix und das Kontaktbild. Auf einem
anderen Build als 1.0.2.1 schalten sich die Spielfunktionen des Plugins selbst ab, dann bleiben nur Sound
und Meldung.

## Installation

1. Das neueste Release herunterladen (oder selbst bauen, siehe unten).
2. Den Inhalt des `bin`-Ordners in den `bin`-Ordner deines Emulators kopieren (der Ordner mit `vise.ini`):

   ```
   bin\scripts\FlyingCars.luau
   bin\plugins\FlyingCars.asi
   bin\plugins\FlyingCars\FlyingCars.ini
   ```

3. Eigene Dateien nach `bin\plugins\FlyingCars\` legen (siehe nächster Abschnitt). Alles optional.
4. Spiel starten. In `bin\vise.log` sollte `FlyingCars: loaded, cheat is OFF` stehen.

**Update von 1.0 ("Here We Go Again")?** Der Mod wurde umbenannt. Lösch die alten Dateien
`bin\scripts\HereWeGoAgain.luau` und `bin\plugins\HereWeGoAgain.asi` und verschieb deine eigenen Dateien und
die ini von `bin\plugins\HereWeGoAgain\` nach `bin\plugins\FlyingCars\` (die ini in `FlyingCars.ini` umbenennen).

Das Script lädt sich beim Speichern von selbst neu, das Plugin wird nur beim Spielstart geladen.

### Eigene Sounds und eigenes Bild

Dieses Repository enthält **keine Musik, Sounds oder Bilder**, weil die, die den Mod lustig machen,
urheberrechtlich geschützt sind. Leg deine eigenen Dateien neben die ini:

| Datei | Wofür | Hinweise |
|---|---|---|
| `music.mp3` | Lied, das beim Fliegen läuft | Beliebige MP3. Läuft in Schleife bis zur Landung. Lautstärke in der ini. |
| `activate.mp3` | Sound beim Einschalten des Cheats | Beliebige MP3, zum Beispiel ein kurzer Sprachsatz. |
| `contact.png` oder `contact.jpg` | Bild des Kontakts "Carl Johnson" | Beliebige Größe. Wird mittig quadratisch zugeschnitten und rund ausgeschnitten. |

Fehlende Dateien werden einfach übersprungen.

## Steuerung

| Aktion | Tastatur | Controller |
|---|---|---|
| Cheat an / aus | `RIPAZHA` tippen oder `Strg` + `Umschalt` + `U` | zu Fuß: Steuerkreuz Links, Rechts, Links, Rechts, Unten; im Auto: dreimal schnell Steuerkreuz Rechts |
| Cheat an / aus per Handy | Kontakte, "Carl Johnson", Anrufen | genauso |
| Abheben | auf etwa 60 km/h kommen, dann `Num5` oder `Pfeil runter` | auf etwa 60 km/h kommen, dann linken Stick nach hinten ziehen |
| Nase runter | `Num8` oder `Pfeil hoch` | linken Stick nach vorne drücken |
| Lenken | `A` / `D` | linker Stick |
| Gas / Bremse | `W` / `S` | RT / LT |

Lande auf allen vier Rädern, dann übernimmt das Spiel das Auto wieder.

Die Meldung "Cheat aktiviert" erscheint auf Deutsch, wenn Windows auf Deutsch eingestellt ist.

## Einstellungen

- **Flugmodell, Kombos, Musik-Timing, Nitro-Effekt:** die Tabelle `CFG` oben in `FlyingCars.luau`.
  Jeder Wert hat einen Kommentar. Datei speichern, VISE lädt sie neu.
- **Lautstärken, Blenden, Dauer der Meldung, Motorsound-Fix, Kontaktbild:**
  `bin\plugins\FlyingCars\FlyingCars.ini`.

## So funktioniert es

```
FlyingCars.luau  --vise.storage-->  bin\scripts\.data\FlyingCars.json  --gelesen von-->  FlyingCars.asi
(Cheat, Flug, Handy)                (flying, music_on, sfx_seq, toast...)                 (Audio, Meldung, Motor, Bild)
```

**Das Script** ([`scripts/FlyingCars.luau`](scripts/FlyingCars.luau)) läuft über VISE in jedem Frame auf
dem Script-Thread des Spiels. Solange das Auto in der Luft ist, liest es Stick und Pedale, berechnet Nicken,
Gieren und Rollen selbst und schreibt Drehung und Geschwindigkeit mit `SET_ENTITY_ROTATION` und
`SET_ENTITY_VELOCITY` zurück. Die Schwerkraft kommt weiter vom Spiel. Der Auftrieb wächst mit dem Quadrat
des Tempos, der Luftwiderstand ist so eingestellt, dass Vollgas bei der eigenen Höchstgeschwindigkeit des
Autos endet (`GET_VEHICLE_ESTIMATED_MAX_SPEED`).

**Das Plugin** ([`plugin/src`](plugin/src)) ist ein natives VISE-Plugin. VISE hat keinen Kanal von Luau zu
Plugins, speichert `vise.storage` aber bei jedem Schreiben auf die Platte. Das Plugin liest diese
JSON-Datei deshalb einfach regelmäßig.

| Datei | Aufgabe |
|---|---|
| `main.cpp` | Einstieg des Plugins, Worker-Thread, der dem Zustand des Scripts folgt |
| `storage_link.cpp` | Liest die vise.storage-JSON |
| `audio.cpp` | MP3-Dekodierung (minimp3) und Wiedergabe mit Blenden (waveOut) |
| `message.cpp` | Kleines, durchklickbares Fenster über dem Spiel für "Cheat aktiviert" |
| `engine_sound.cpp` | Hält die Räder beim Fliegen auf Straßentempo |
| `contact_picture.cpp`, `image.cpp` | Ersetzt Joeys Handybild durch deins |
| `game.cpp`, `detour.cpp` | Spiel-Image finden, Natives aufrufen, ein minimaler Funktions-Hook |

## Hinweise für andere Modder

Alles, was wir unterwegs gelernt haben, mit den genauen Hashes und Offsets, steht (auf Englisch) in
[`docs/modding-notes.md`](docs/modding-notes.md). Die Kurzfassung:

- **Das Handy aus Luau lesen.** `UIEVENTS::EVENTS_UI_PEEK_MESSAGE("u32,buf->b")` auf der Queue
  `0xC44A10D7` (`joaat("cellphone")`) kopiert das neueste UI-Ereignis des Handys (sechs u32-Werte), ohne es
  zu verbrauchen. Fokus-Ereignisse enthalten die ID des fokussierten Eintrags, Auswahl-Ereignisse die
  gewählte Aktion oder den Eintrag. Kontakt- und Button-IDs sind `joaat` der einfachen Namen (`"joey"`, `"call"`).
- **Texte umbenennen.** `VISE::_SET_TEXT_LABEL(label, text)` ersetzt jeden Spieltext per Label-Hash. Die
  Label-Hashes der sichtbaren Texte findest du in `shyncf-source/gta6-runtime-hashes` (`data/texts.tsv`).
- **Handybilder.** UI-Bilder werden über einen 64-Bit-Asset-Key angefordert: die **erste Hälfte** (h1) von
  MurmurHash3 x64 128 mit Seed 0 über den kleingeschriebenen Bildnamen (`contact_joey`,
  `app_icon_settings`, ...). Ein Hook auf die Suche bei RVA `0x4037a10`, der der UI eine eigene Textur
  gibt, funktioniert.
- **Eine Textur erstellen.** Das Rezept des Spiels für seine 1x1-Standardtexturen klappt für jede Größe:
  eine Beschreibung von RVA `0x501f4a0`, dann RVA `0x5204e60` mit einem Zeiger auf RGBA8-Pixel.
- **Warum Autos in der Luft heulen.** Die Räder drehen in der Luft herunter, das Getriebe fällt in den
  ersten Gang zurück und der Motor dreht hoch. Gänge erzwingen hilft nicht, eine straßenähnliche
  Raddrehung pro Rad zu schreiben (`CWheel + 0x14`) schon.
- **Was nicht funktioniert** (damit du es nicht probieren musst): MCI-MP3-Wiedergabe im Emulator
  (Fehler 266), die Luau-Pad-API von VISE 0.3.1 (gibt es nicht), Steuerkreuz Links/Unten im Auto (kommen
  nie bei Scripts an), `_SET_VEHICLE_MAXIMUM_AND_MINIMUM_GEAR` gegen das Herunterschalten in der Luft.

## Selbst bauen

Das Plugin wird mit MinGW-w64 gebaut (Linux, WSL oder MSYS2):

```bash
sudo apt install g++-mingw-w64-x86-64
./plugin/build.sh          # -> plugin/build/FlyingCars.asi
```

GitHub Actions baut jeden Push und Pull Request und lädt einen fertigen `bin`-Ordner zum Kopieren als
Artifact hoch. Zum Prüfen des Scripts liefert das VISE-Repository einen Validator mit:
`python3 scripts/validate-luau-scripts.py FlyingCars.luau --strict`.

## Credits

Gemacht von iMex6K, gebaut mit Hilfe von Claude. Danke an die Autoren von VISE, minimp3, stb_image,
ragetools/vi-data und gta6-runtime-hashes. Siehe [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md).

Lizenziert unter der [MIT-Lizenz](LICENSE).
