<!-- Bloque compartido: es el mismo en cristowo/SwitchU y cristowo/Switify. -->
# SwitchU + Switify (fork de cristowo)

Un menú HOME estilo Wii U para Switch con **música de tres fuentes**: tus canciones,
**Spotify** y **YouTube Music**, que suenan mientras navegas, en la pantalla de bloqueo y dentro de los juegos.

| Repositorio | Fork de | Rama | Qué es |
| --- | --- | --- | --- |
| [cristowo/SwitchU](https://github.com/cristowo/SwitchU) | [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) | `master` | El menú HOME |
| [cristowo/Switify](https://github.com/cristowo/Switify) | [DomazinUS/Switify](https://github.com/DomazinUS/Switify) | `switchu` | El servicio que trae Spotify |

## 🎵 Música

| Canciones del menú | Spotify | YouTube Music |
| --- | --- | --- |
| ![Reproductor con las canciones del menú](https://raw.githubusercontent.com/cristowo/SwitchU/master/screenshots/fork/music-songs.jpg) | ![Reproductor con Spotify](https://raw.githubusercontent.com/cristowo/SwitchU/master/screenshots/fork/music-spotify.jpg) | ![Reproductor con YouTube Music](https://raw.githubusercontent.com/cristowo/SwitchU/master/screenshots/fork/music-youtube.jpg) |

- **L / R** cambia de fuente. Buscar, playlists, cola (**Y** mueve canciones) y barras de espectro reales.
- **YouTube Music sin cuenta**: guarda playlists públicas o pega tus enlaces en `config/SwitchU/ytmusic/links.txt`.
- Suena también en la pantalla de bloqueo. Spotify y YouTube siguen dentro de los juegos y retoman la canción al despertar.
- La canción está siempre a mano: el icono de arriba a la izquierda y los ajustes rápidos (**L**).

| La cola | Ajustes rápidos | Pantalla de bloqueo |
| --- | --- | --- |
| ![La cola de Spotify](https://raw.githubusercontent.com/cristowo/SwitchU/master/screenshots/fork/music-queue.jpg) | ![Ajustes rápidos con la música](https://raw.githubusercontent.com/cristowo/SwitchU/master/screenshots/fork/quick-settings.jpg) | ![Pantalla de bloqueo con la carátula](https://raw.githubusercontent.com/cristowo/SwitchU/master/screenshots/fork/lock-album.jpg) |

## ⚡ Más rápido

Medido en la consola, antes y después de este fork:

| | Antes | Ahora |
| --- | --- | --- |
| Congelón al cerrar un juego | 0,25–0,6 s (hasta 1,2 s) | ninguno |
| Congelón al abrir un juego | 0,24–0,55 s | ninguno |
| Volver a HOME desde un juego | 1,9–2,2 s | 1,7–2,0 s |
| La música al volver a HOME | ~1,5 s | ~0,75 s |
| Iconos de la barra lateral | 90–470 ms | 5–7 ms |

Lo lento (la SD, la red, los avisos al sistema) ya no frena la pantalla, y la música se lee por adelantado.

## Y además

| HOME | Carpetas | Bloqueo |
| --- | --- | --- |
| ![Una página con iconos de varios tamaños](https://raw.githubusercontent.com/cristowo/SwitchU/master/screenshots/fork/home-page.jpg) | ![Carpeta de Metal Slug en HOME](https://raw.githubusercontent.com/cristowo/SwitchU/master/screenshots/fork/home-folder.jpg) | ![Pantalla de bloqueo](https://raw.githubusercontent.com/cristowo/SwitchU/master/screenshots/fork/lock.jpg) |

| | |
| --- | --- |
| **Iconos** | De 1x1 a 5x2 en la misma página. Cuadrícula a tu medida, y con **+** mantenido mueves y rellenas páginas. |
| **Carpetas** | Con su color, el logo como portada y su propia cuadrícula. |
| **Animaciones** | Elige cómo vuelven los iconos al desbloquear y al cambiar de página: cascada, aparición, fundido o ninguna. |
| **Bloqueo** | Contraseña opcional, y la música se controla desde ahí (**L / R** y **ZR**). |
| **Temas** | Cinco propios, con lluvia y nieve animadas, y rotación al azar o por hora. |
| **Sistema** | Los menús del sistema se abren con un fundido, cerrar un juego pide confirmación, y los botones de energía incluyen Hekate. |

## Créditos

| Proyecto | Autor | Qué viene de ahí |
| --- | --- | --- |
| [SwitchU](https://github.com/PoloNX/SwitchU) | [PoloNX](https://github.com/PoloNX) y colaboradores, entre ellos [bshurikan](https://github.com/bshurikan) | El menú en sí (GPL-3.0). Inspirado en [uLaunch](https://github.com/Xortroll/uLaunch), de Xortroll. |
| [HomeNX](https://github.com/ad3333m/homenx) | [ad3333m](https://github.com/ad3333m) | Pantalla de bloqueo (de PowerCmptr) y su contraseña, zoom al salir de un juego, nombres personalizados, temperatura. |
| [CardsNX](https://github.com/ad3333m/CardsNX) | [ad3333m](https://github.com/ad3333m) | Diseño del reproductor, botones de energía con Hekate, fundido a los menús del sistema, certificados HTTPS. |
| [Switube](https://github.com/dl3g0/Switube) | [dl3g0](https://github.com/dl3g0) | El módulo de YouTube Music (GPL-3.0), en la versión adaptada por HomeNX y CardsNX. |
| [Switify](https://github.com/DomazinUS/Switify) | HiroshiYamauchi | Spotify (GPL-3.0 / GPL-2.0), sobre [cspot](https://github.com/feelfreelinux/cspot) de feelfreelinux. |
| [hekate](https://github.com/CTCaer/hekate) | [CTCaer](https://github.com/CTCaer) | El botón Hekate reinicia en su menú. |

Cambios de estos forks: cristowo, con Claude Code (Anthropic). Todo el trabajo original
pertenece a sus autores y estos forks mantienen sus licencias.

## Instalar

Necesitas una Switch con **Atmosphère**.

**1. SwitchU** (incluye YouTube Music, que no pide cuenta)

Copia en la raíz de la SD las carpetas `atmosphere`, `switch` y `config` de `sd_out`
(o de la release) y reinicia. SwitchU reemplaza el HOME (`0100000000001000`).

**2. Spotify** (opcional, necesita Spotify Premium)

1. Extrae en la raíz de la SD `Switify-0.7.0.zip` y `Switify-Overlay-0.5.0.zip`, de la
   [release de Switify](https://github.com/DomazinUS/Switify/releases/latest).
2. Abre la app **Switify** y, con el móvil en la misma Wi-Fi, elige **Switify** en
   *Conectar a un dispositivo* de Spotify. Solo se hace una vez.
3. Copia el servicio de este fork encima de
   `atmosphere/contents/4200000000535754/exefs.nsp` (ver *Compilar*). Con el oficial
   también suena, pero sin barras reales y con cortes al despertar.
4. Reinicia.

**Dentro de un juego**

| | Sigue sonando | Cambiar canción |
| --- | --- | --- |
| Spotify | Sí | Botón HOME, o el overlay **Switify** en [Ultrahand](https://github.com/ppkantorski/Ultrahand-Overlay) |
| YouTube Music | Sí | Botón HOME (todavía sin overlay) |

<details>
<summary><b>Detalles técnicos</b> (Switify, protocolo, compilar)</summary>

### Cambios en el servicio de Switify

El detalle está en `SWITCHU-CHANGES.md` de Switify.

- **Barras reales** (`GetAudioLevels`, comando 38): 32 bandas del audio, solo si alguien las pide.
- **Retomar tras suspender** (`ReloadCurrent`, comando 39): espera la sesión y sigue la misma canción donde iba.
- **Playlists fijadas en HOME** (comandos 40 a 43): URI e imagen de una playlist, y reproducirla por su URI.
- **Sin cortes al reconectar**: guarda unos segundos de canción por adelantado y sigue el mismo stream.
- **Más estable**: el CDN y los saltos rápidos de canción ya no lo cierran ni cambian de canción.
- **Menos memoria**: el heap crece en pasos de 2 MiB y cuenta como applet, así abrir HOME sobre un juego no agota la memoria del sistema.

Con el servicio **oficial** de Switify, Spotify también funciona, pero sin barras reales y
con saltos o silencio al despertar. El overlay y la app oficiales sirven tal cual.

### Protocolo

`phase2/common/include/switify/ipc_protocol.h` (Switify) y
`projects/menu/src/core/SwitifyProtocol.hpp` (SwitchU) deben coincidir: un comando nuevo va en los dos.

### Compilar

- **SwitchU**: xmake y devkitPro (ver "How to build" más abajo).
- **Servicio de Switify**: devkitA64 r30 (GCC 16). Desde la raíz de Switify:

  ```
  cmake -S phase2/sysmodule -B phase2/build_engine -G Ninja -DCMAKE_TOOLCHAIN_FILE=/opt/devkitpro/cmake/Switch.cmake -DCMAKE_BUILD_TYPE=Release
  ninja -C phase2/build_engine switify-background-package
  ```

  Copia `phase2/build_engine/switify-background.nsp` como `sdmc:/atmosphere/contents/4200000000535754/exefs.nsp`.

</details>

---

<!-- Fin del bloque compartido. Abajo sigue el README original del proyecto. -->

<p align="center">
  <img src="images/Switify_banner.png" alt="Switify" width="760">
</p>

<h1 align="center">Switify</h1>

<p align="center">
  A native, controller-first Spotify client and background playback overlay for Nintendo Switch homebrew.
</p>

<p align="center">
  <a href="https://github.com/DomazinUS/Switify/releases/latest"><img src="https://img.shields.io/github/v/release/DomazinUS/Switify?label=release" alt="Latest release"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/app%20license-GPL--3.0--or--later-1DB954" alt="App license: GPL-3.0-or-later"></a>
  <a href="LICENSES/GPL-2.0.txt"><img src="https://img.shields.io/badge/overlay%20license-GPL--2.0--only-1DB954" alt="Overlay license: GPL-2.0-only"></a>
</p>

Created by **HiroshiYamauchi**.

Switify plays Spotify directly on the Switch. It provides two complementary,
independently installed experiences:

| Component | Current version | Purpose |
| --- | ---: | --- |
| **Switify NRO** | **0.7.0** | Full-screen Home, Search, Library, collection browsing, first-time login, lyrics, and native playback. |
| **Switify Overlay** | **0.5.0** | Lightweight Ultrahand player and browser backed by an on-demand Atmosphere background service that can keep playing over games. |

The two products do not share a process or live playback engine. They share
only persistent authentication, settings, session metadata, and selected cache
files under `sdmc:/config/Switify/`. They can run independently at the same
time, although doing so deliberately produces two overlapping audio streams.

## Features

### Full-screen NRO

- Spotify Home with **All**, **Music**, and **Podcasts** filters
- Search filters for songs, artists, albums, playlists, and podcasts
- Liked Songs, playlists, saved albums, shows, episodes, and collection pages
- Paginated large libraries and responsive playlist rendering
- Persistent mini-player plus full Now Playing and theater modes
- Full lyrics view with live Musixmatch line synchronization when available
- Optional line-synced full-player lyrics, enabled by default
- Black, animated RGB Gradient, and animated RGB Solid full-player backgrounds
- Native shuffle, Previous, Play/Pause, Next, Repeat All, and Repeat One
- Stateful liked-track heart, queue, seeking, and persistent volume
- Optional global `Y`, `L`, `R`, `ZL`, and `ZR` playback shortcuts
- Persistent Bass/Mid/Treble equalizer
- Normal 160 kbps and High 320 kbps Spotify Vorbis quality modes
- Persistent artwork, encoded-image, and texture caches
- Last session restored **paused**; opening Switify never resumes audio by itself

### Ultrahand overlay

- Streamfin-inspired Now Playing card with artwork and progress
- Shuffle, transport, Off/All/One repeat, queue, playlist, and seeking
- Visible, focusable volume slider with persistent percentage
- Lightweight Home, Search, Library, and paginated 25-track collection views
- Shared Normal/High streaming-quality preference
- Background audio that can continue while another title is running
- A dormant service that starts only when the overlay requests it; Switify does
  not reserve its background resources at console boot
- Followed podcasts in Your Library with playable paginated episodes
- Resilient service supervision, explicit/coalesced playback controls, and
  safe resource teardown when Ultrahand closes
- Last session restored paused and silent until an explicit Play command

## Requirements

- A Nintendo Switch capable of running Atmosphere homebrew
- Recent Atmosphere and Homebrew Menu installations
- A Spotify **Premium** account (required by native Spotify playback)
- Network access; a phone or other Spotify client on the same local network is
  needed for the first pairing
- Ultrahand Overlay for the optional overlay package

The standalone NRO should be launched through title override for full memory:
hold `R` while opening a game, continue holding it until Homebrew Menu appears,
then launch Switify.

## Downloads

The [latest release](https://github.com/DomazinUS/Switify/releases/latest)
contains:

- `Switify-0.7.0.zip` — standalone full-screen application
- `Switify-Overlay-0.5.0.zip` — Ultrahand overlay and dormant background service
- `Switify-source-0.7.0.zip` — corresponding buildable source snapshot
- `SHA256SUMS.txt` — SHA-256 checksums for all three archives

## Install the standalone app

1. Download `Switify-0.7.0.zip` and extract it to the root of the SD card.
2. Confirm that the resulting file is
   `sdmc:/switch/Switify/Switify.nro`.
3. Return the SD card to the console and launch Switify through title override.
4. Complete the first login below.

### First login

Switify does **not** require a Spotify developer Client ID or client secret.
The first login uses Spotify Connect discovery:

1. Connect the Switch and a phone to the same local network.
2. Leave Switify open on the Switch while it waits for authentication.
3. Open Spotify on the phone and open **Connect to a device**.
4. Select **Switify**.
5. Wait for the Switch to confirm the connection.

Switify stores the reusable session at
`sdmc:/config/Switify/credentials.json`. Later launches use it automatically,
although playback remains paused until you press Play. The credentials file is
private account data: never attach it to an issue or include it in an SD-card
backup intended for someone else.

If Switify does not appear in the device picker, verify that both devices are
on the same non-guest Wi-Fi network, grant the phone app local-network access,
and retry with Switify still open.

## Install the overlay

Authenticate successfully in the NRO **before** installing or opening the
overlay. The overlay intentionally has no separate login flow.

1. Close the standalone NRO.
2. Download `Switify-Overlay-0.5.0.zip` and extract it to the SD-card root.
3. Confirm these installed files:

       sdmc:/switch/.overlays/Switify.ovl
       sdmc:/atmosphere/contents/4200000000535754/exefs.nsp
       sdmc:/atmosphere/contents/4200000000535754/toolbox.json

4. Reboot once so Atmosphere discovers the replaced service content.
5. Open Ultrahand and select **Switify**. The overlay launches the dormant
   service automatically and then connects to it.

There is deliberately no `boot2.flag`; the service does not start with the
console. The standalone NRO and background service are independent playback
engines. They can coexist, but normally close one before using the other to
avoid two overlapping Spotify streams.

## Updating

Extract the newer package over the existing files. For an overlay/service
update, stop the old Switify service first and reboot once after replacing the
Atmosphere content. Authentication, volume, quality, equalizer, caches, and
session state live under `sdmc:/config/Switify/` and are not part of the
release archive.

## Known limitations

- Spotify Premium is required.
- The standalone NRO and background service are separate native Spotify/audio
  engines. Running both deliberately can produce two slightly offset audio
  streams.
- Switify streams audio and does not download Spotify music for offline use.
- Switify depends on undocumented Spotify protocols that Spotify may change.

## Diagnostics

Before reporting a problem, preserve the log generated by the affected build:

    sdmc:/config/Switify/app.log
    sdmc:/config/Switify/app.log.previous
    sdmc:/config/Switify/background.log
    sdmc:/config/Switify/background.log.previous
    sdmc:/atmosphere/crash_reports/

Review logs before posting them because account identifiers may be present.
Never publish `credentials.json`. Hardware crash reports can be symbolicated
with `symbolicate-crash.ps1` and the matching private build ELF.

## Build from source

See [BUILDING.md](BUILDING.md) for the devkitPro requirements, standalone and
overlay build commands, outputs, NetLoader loop, and release packaging.

## Repository layout

    app/                 Full-screen UI, catalog, state, and resources
    targets/switch/      Shared libnx audio, player, logging, and discovery
    vendor/cspot/        Modified cspot/bell Spotify and playback stack
    vendor/borealis/     Controller-first UI framework
    phase2/              Background service, IPC, tests, and Ultrahand overlay
    images/              Public repository artwork
    LICENSES/            Consolidated primary license texts and index

## Project history

Switify began as a hardware feasibility proof and grew into the standalone
native application plus an independent background product. The complete public
development history is in [CHANGELOG.md](CHANGELOG.md). Release-specific notes
are in [RELEASE_NOTES.md](RELEASE_NOTES.md).

## Credits

- **HiroshiYamauchi** — creator and maintainer
- [cspot](https://github.com/feelfreelinux/cspot) — Spotify protocol and native playback foundation
- [Borealis](https://github.com/natinusala/borealis) — standalone controller-first UI framework
- [libultrahand](https://github.com/ppkantorski/libultrahand) / libtesla — overlay framework
- [Streamfin Switch](https://github.com/dammitjeff/streamfin-switch) — background-player and overlay UX reference
- [sys-tune](https://github.com/ppkantorski/sys-tune) and sys-clk — sysmodule/IPC architectural references
- [librespot](https://github.com/librespot-org/librespot), [psst](https://github.com/jpochyla/psst), [Spotix](https://github.com/wrexik/Spotix), and [Spotube](https://github.com/KRTirtho/spotube) — protocol, platform, and UX research references

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and
[phase2/THIRD_PARTY_NOTICES.md](phase2/THIRD_PARTY_NOTICES.md) for the exact
attribution boundary.

## License

- The standalone application and background engine are distributed under
  **GPL-3.0-or-later**. See [LICENSE](LICENSE).
- The separately built Ultrahand overlay is **GPL-2.0-only**. Its license is
  retained with the overlay source and consolidated under
  [LICENSES/GPL-2.0.txt](LICENSES/GPL-2.0.txt).
- Borealis is Apache-2.0. Every bundled dependency retains its license beside
  its source; [LICENSES/README.md](LICENSES/README.md) is the public license
  index.

Switify is independent, unofficial, and not affiliated with or endorsed by
Spotify, Nintendo, or their subsidiaries. Spotify and Nintendo names and marks
belong to their respective owners.
