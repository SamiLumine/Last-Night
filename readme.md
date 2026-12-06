<p align="center">
  <img src="assets/icon.png" alt="Last Night" width="64">
</p>

<h1 align="center">Last Night</h1>

<p align="center">
  <b>A 2D survivors-like in C++, built with an AI pair programmer.</b><br>
  Night falls on a cemetery, and it never ends. How long will you last?
</p>

<p align="center">
  <a href="https://github.com/SamiLumine/project-raylib/releases/latest"><b>Download for Windows</b></a> ·
  <a href="game.md">Player's guide</a> ·
  <a href="#build-from-source">Build from source</a> ·
  <a href="#credits">Credits</a>
</p>

![A wizard and his first three spells face the bats of the night](docs/screenshots/fight.png)

## About

**Last Night** is a side-view survivors-like: your hero fights on their own while you move, jump, dodge, choose upgrades and cast spells against endless waves of monsters. It takes the formula of the famous **Megabonk** and brings it down to **2D**: four heroes, twenty spells, a bestiary, elites, a boss, chests and forty achievements.

It is also an experiment. This project was made to **put an AI coding assistant to the test** and to learn how to work with one: [Claude Code](https://claude.com/claude-code), by Anthropic. I wrote the first lines of the project, then built the game with Claude, one feature at a time: I decided what the game should be and played every step; Claude proposed, wrote, tested and measured. Read [How it was made](#how-it-was-made) for the method.

| | |
|---|---|
| ![Title screen](docs/screenshots/title.png) | ![Hero choice](docs/screenshots/heroes.png) |

## Features

- **Four heroes**, each with their own stats, growth, passive and five spells:
  - the **Swordsman** heals by hitting and grows in Rage with each kill;
  - the **Wizard** turns mana into damage, shields and healing;
  - the **Archer** lives on critical hits, explosive arrows and flight;
  - the **Knight** is a tank whose burning aura grows with his health.
- **Twenty spells** that chain together: tornadoes, ghost clones, chain lightning, gravity wells, time stop, spikes, barriers.
- **Five kinds of monsters**: bats, flying eyes, skeletons, spore-throwing mushrooms and bat summoners. Add **elites** every 90 seconds and a **Goblin Warlord** boss every five minutes.
- **Endless scaling**: the night grows forever, so every run ends. Beat your best time with each hero.
- **Eight upgrades**, a spell every ten levels, and **chests** with five items.
- **Forty achievements**, a **Codex** of every spell with its real numbers, and a full end-of-run recap.
- Pixel art, animated spell effects, chiptune music and retro sound effects, all from free (CC0) asset packs.

Everything about playing is in the **[player's guide](game.md)**.

## Download and play

1. Download `LastNight-v1.0-windows-x64.zip` from the **[latest release](https://github.com/SamiLumine/project-raylib/releases/latest)**.
2. Unzip it anywhere.
3. Run `LastNight.exe` in the `Last Night` folder.

Windows 10 or 11, 64-bit. The game is not signed: if Windows SmartScreen shows "Windows protected your PC", click **More info**, then **Run anyway**.

Your best times and achievements are saved next to the game, in `records.txt` and `achievements.txt`.

### Controls

| | AZERTY | QWERTY |
|---|---|---|
| Move, jump | `←` `→`, `Space` | `←` `→`, `Space` |
| Sprint | `Left Shift` | `Left Shift` |
| Spells | `A` `Z` `E` | `Q` `W` `E` |
| Choose an upgrade | `1` `2` `3` | `1` `2` `3` |
| Stats, pause, mute | `Tab`, `Esc`, `M` | `Tab`, `Esc`, `;` |

Your basic attack is automatic. The full list is in the [guide](game.md#controls).

## Build from source

Tested on Windows 11 x64. Run every command **from the project root**, in PowerShell.

### Prerequisites

| Tool | Tested version |
|---|---|
| Visual Studio 2022 with the "Desktop development with C++" workload | 17.14 (MSVC 19.44) |
| CMake | 3.30.3 (the project requires ≥ 3.16) |
| Git | any recent version |

### Install raylib (once)

```powershell
git clone https://github.com/microsoft/vcpkg RAYLIB/vcpkg
.\RAYLIB\vcpkg\bootstrap-vcpkg.bat -disableMetrics
.\RAYLIB\vcpkg\vcpkg install raylib:x64-windows
```

Skip this if `.\RAYLIB\vcpkg\vcpkg list` already shows `raylib:x64-windows`. The game runs with raylib 5.5.

### Build and run

```powershell
cmake -S . -B build/msvc "-DCMAKE_TOOLCHAIN_FILE=RAYLIB/vcpkg/scripts/buildsystems/vcpkg.cmake"
cmake --build build/msvc --config Release
.\build\msvc\Release\LastNight.exe
```

The assets and the raylib DLLs are copied next to the executable. Use `--config Debug` for a debug build, in `build\msvc\Debug`.

### Common problems

**`Could not find toolchain file: RAYLIB/vcpkg/scripts/buildsystems/vcpkg`** (without `.cmake`): PowerShell splits the argument at the dot. Keep the quotes around `"-DCMAKE_TOOLCHAIN_FILE=..."`.

**`Could not find a package configuration file provided by "raylib"`**: the build folder was first configured without a valid toolchain path, and CMake ignores the new one. Reset its cache with `--fresh` (CMake ≥ 3.24):

```powershell
cmake --fresh -S . -B build/msvc "-DCMAKE_TOOLCHAIN_FILE=RAYLIB/vcpkg/scripts/buildsystems/vcpkg.cmake"
```

**`MSB1009`, `ALL_BUILD.vcxproj` not found**: the configure step failed. Fix its error first, then build again.

**Link errors (`LNK2019`) after adding a `.cpp` file**: sources are listed when CMake configures. Run the `cmake -S . -B ...` command again.

## How it was made

The project started in April 2026 as a raylib window with a running, jumping character. From December 1 to 6, 2026, it became the game in **61 steps**, each one on its own branch and pull request.

**The code.** About 5,800 lines of C++17, with raylib as the only dependency. The hero is an object; everything that comes in numbers (enemies, projectiles, crystals) lives in fixed-size arrays, so nothing is allocated during a run. Heroes, spells, monsters, upgrades and achievements are rows of `constexpr` tables, checked at compile time by `static_assert`. Every balance value sits in one file, [`include/config.hpp`](include/config.hpp).

**The method.**
- **One step at a time.** Each feature was planned, built, played, then merged. Nothing moved on before the step was tried in game.
- **Verified, not assumed.** Every step compiles with `/W4` and no warning, and runs in the real game, driven by a script that sends keys and takes screenshots.
- **Balanced by simulation.** A headless build of the game lets a bot play thousands of runs with fixed seeds. Every balance change was measured: median survival per hero, healing by source, unlock rate of each achievement.
- **Documented as it grew.** The [player's guide](game.md) follows every gameplay change, with numbers checked against the code.

## Credits

Last Night is made by **SamiLumine** and **Claude** (Anthropic). The game shows these credits too, on the Credits screen of the title menu.

Inspired by Megabonk. Last Night is an independent fan project with its own code, art and design, and is not affiliated with Megabonk or its developers.

The swordsman (`assets/sprite-sheets/swordsman.png`) is [Martial Hero](https://luizmelo.itch.io/martial-hero) by LuizMelo, licensed CC0. Its eight animation strips were assembled into one sheet: idle, run, jump, fall, attack 1, attack 2, hit and death.

The bat (`assets/sprite-sheets/bat.png`) is [Bat (32x32)](https://opengameart.org/content/bat-32x32) by MoikMellah, licensed CC0. It was cropped to the brown flight frames and its background made transparent.

The flying eye, skeleton, mushroom and goblin (`assets/sprite-sheets/flying-eye.png`, `skeleton.png`, `mushroom.png`, `goblin.png`) come from [Monsters Creatures Fantasy](https://luizmelo.itch.io/monsters-creatures-fantasy) by LuizMelo, licensed CC0. Each sheet stacks the pack's animation strips, one per row: move, idle (skeleton, mushroom and goblin), attack, hit and death.

The summoner (`assets/sprite-sheets/evil-wizard.png`) is [Evil Wizard](https://luizmelo.itch.io/evil-wizard) by LuizMelo, licensed CC0. Its five animation strips were assembled into one sheet: move, idle, attack, hit and death.

The wizard (`assets/sprite-sheets/wizard.png`) is [Wizard Pack](https://luizmelo.itch.io/wizard-pack) by LuizMelo, licensed CC0. Its eight animation strips were assembled into one sheet.

The ability effects (`assets/vfx/`: `tornado.png`, `quickdraw-slash.png`, `sword-combo.png`, `stun-stars.png`, `arcane-beam.png`, `meteor-strike.png`, `frost-nova.png`, `arrow-flight.png`, `roar-wave.png`, `shield-bubble.png`, `ground-slam.png`, `arcane-bolt.png`, `small-explosion.png`, `time-stop.png`, `mana-shield.png`, `gravity-well.png`, `power-up-aura.png`, `lightning-impact.png`, `burning-aura.png`, `blood-nova.png`, `blink-out.png`, `angel-feathers.png`, `scythe-reap.png`, `parry.png`, `earth-spike.png`) come from [PVFX Foundry](https://nerijs.itch.io/pvfx-foundry) by Pixel VFX Studio (nerijs), licensed CC0. They are the pack's `lit/grid` sprite sheets, unchanged. The author marks the pack as AI assisted.

The ability, passive, upgrade, sprint, item and achievement icons (`assets/icons/`) come from [RPG Ability Icons Collection](https://frosty-rabbid.itch.io/rpg-ability-icons) by frosty_rabbid (Wildan R), licensed CC0. Seventy-six of the pack's 24x24 single icons are used, unchanged, renamed after what they show. The Armor and Blade Dance icons (`armor.png`, `blade-dance.png`) are original pixel art drawn for this game inside the pack's frame.

Blade Dance's sword (`assets/sprite-sheets/sword.png`) is the second long sword of [Idylwild's Arsenal](https://opengameart.org/content/idylwilds-arsenal) by Idylwild, licensed CC0, unchanged.

The archer's wing for Wings (`assets/sprite-sheets/wing.png`) is [White wing, 32x32](https://opengameart.org/content/white-wing-32x32) by twiswist, licensed CC0, unchanged; the game draws the large top left wing twice and turns it to beat.

The knight (`assets/sprite-sheets/knight.png`) is [Hero Knight](https://luizmelo.itch.io/hero-knight) by LuizMelo, licensed CC0. Its eight animation strips were assembled into one sheet: idle, run, jump, fall, attack 1, attack 2, hit and death.

The archer and her arrow (`assets/sprite-sheets/archer.png`, `arrow.png`) are [Huntress 2](https://luizmelo.itch.io/huntress-2) by LuizMelo, licensed CC0. Its seven animation strips were assembled into one sheet: idle, run, jump, fall, attack, hit and death.

The sound effects (`assets/sounds/`) come from [512 Sound Effects (8-bit style)](https://opengameart.org/content/512-sound-effects-8-bit-style) by Juhani Junkala (SubspaceAudio), licensed CC0. Thirteen of them are used, unchanged, under their original file names.

The music (`assets/music/title.qoa`, `level1.qoa`, `level2.qoa`, `level3.qoa`, `ending.qoa`) is "Title Screen", "Level 1", "Level 2", "Level 3" and "Ending" from [5 Chiptunes (Action)](https://opengameart.org/content/5-chiptunes-action) by Juhani Junkala (SubspaceAudio), licensed CC0. They were re-encoded from WAV to raylib's QOA format to make them five times smaller.

The background (`assets/cemetery/`) comes from [GothicVania Cemetery Pack](https://opengameart.org/content/gothicvania-cemetery-pack) by Luis Zuno ([ansimuz](https://www.patreon.com/ansimuz)). The page lists it as CC0, while the license file in the pack says CC-BY 3.0: this credit covers both. `sky.png`, `mountains.png` and `graveyard.png` are the pack's background layers, unchanged; `ground.png` is a strip cut from its tileset. The game icon (`assets/icon.png`, `res/icon.ico`) is the moon of `sky.png`, cut out and tinted red.

The game is built with [raylib](https://www.raylib.com/) by Ramon Santamaria and contributors, under the zlib license.

## License

The source code is under the [MIT license](LICENSE). The art, sound effects and music keep the licenses of their authors, listed above. To report a security problem, see [SECURITY.md](SECURITY.md).
