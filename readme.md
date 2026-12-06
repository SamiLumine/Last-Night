# Last Night

Small 2D C++17 game using [Raylib](https://www.raylib.com/) and CMake.

Every step below was tested on Windows 11 x64. Run all commands **from the project root**, in PowerShell.

## Prerequisites

| Tool | Tested version |
|---|---|
| Visual Studio 2022 with the "Desktop development with C++" workload | 17.14 (MSVC 19.44) |
| CMake | 3.30.3 (the project requires ≥ 3.16) |
| Git | any recent version |

## Install Raylib (once)

```powershell
git clone https://github.com/microsoft/vcpkg RAYLIB/vcpkg
.\RAYLIB\vcpkg\bootstrap-vcpkg.bat -disableMetrics
.\RAYLIB\vcpkg\vcpkg install raylib:x64-windows
```

Skip this if `.\RAYLIB\vcpkg\vcpkg list` already shows `raylib:x64-windows`.
The game was built and run with Raylib 5.5 and 6.2.

## Build

```powershell
cmake -S . -B build/msvc "-DCMAKE_TOOLCHAIN_FILE=RAYLIB/vcpkg/scripts/buildsystems/vcpkg.cmake"
cmake --build build/msvc --config Debug
```

Use `--config Release` for a release build. The assets and the Raylib DLLs are copied next to the executable.

## Run

```powershell
.\build\msvc\Debug\MyGame.exe
```

Release: `.\build\msvc\Release\MyGame.exe`

## Common problems

**`Could not find toolchain file: RAYLIB/vcpkg/scripts/buildsystems/vcpkg`** (without `.cmake`)

PowerShell splits the argument at the dot. Keep the quotes around `"-DCMAKE_TOOLCHAIN_FILE=..."`.

**`Could not find a package configuration file provided by "raylib"`**

The build folder was first configured without a valid toolchain path, and CMake ignores the new one.
Reset its cache with `--fresh` (CMake ≥ 3.24):

```powershell
cmake --fresh -S . -B build/msvc "-DCMAKE_TOOLCHAIN_FILE=RAYLIB/vcpkg/scripts/buildsystems/vcpkg.cmake"
```

**`MSB1009`, `ALL_BUILD.vcxproj` not found**

The configure step failed. Fix its error first, then build again.

## Credits

Last Night is made by SamiLumine and Claude (Anthropic). The game shows these credits too, on the Credits screen of the title menu.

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

The background (`assets/cemetery/`) comes from [GothicVania Cemetery Pack](https://opengameart.org/content/gothicvania-cemetery-pack) by Luis Zuno ([ansimuz](https://www.patreon.com/ansimuz)). The page lists it as CC0, while the license file in the pack says CC-BY 3.0: this credit covers both. `sky.png`, `mountains.png` and `graveyard.png` are the pack's background layers, unchanged; `ground.png` is a strip cut from its tileset.
