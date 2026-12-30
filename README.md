# cowboy menu

A GoldHEN mod menu for Red Dead Redemption 2 on PS4 (CUSA08519 EU / CUSA03041 US,
game 1.32 only). Press R1 + O to open it.

## Controls

D-pad up/down moves between rows. Left/right changes a value. X selects, toggles or cycles.
O goes back.

Money, weather and time rows show the current pick in brackets. Choose the value, then press
Apply (or Add/Remove Money) to commit it.

## Menus

**Player:** god mode, never wanted, super run, super swim, super jump, invisibility, slow
motion, unlimited stamina, unlimited deadeye, player ignore, self kill, honor, outfits,
clean player, remove satchel.

**Weapon:** give all weapons (on foot or to your horse), fill ammo, equip semi-auto or your
best guns, enable or disable dual wield, take all weapons back, max upgrades. Toggles:
infinite ammo, one hit kill, teleport gun, rapid fire, perfect accuracy, explosive bullets.

**Horse:** unlimited stamina, god mode, invisibility, super run, max bonding, upgrade saddle
and tack.

Honor accepts any value in the story's current range: -240 to 240, or -320 to 320 once the
story unlocks it. The HUD meter updates on your next honor change.

## How it works

The plugin locates the running eboot and calls RDR2 natives at offsets checked against the
CUSA08519 1.32 eboot by matching each native's 64-bit hash. EU and US use the same offset
table. One hook runs once per frame and applies every toggle that is on. Actions run once
when you select them.

Stamina uses the engine's InfiniteStamina reset flag, so cores and bars are not refilled.
Deadeye flips the same trail-vision switch the in-game cheat phrase uses. God mode blocks
damage with invincibility and entity proofs instead of restoring health every frame. Horse
protection follows the current mount and falls back to the saddle horse.

## Build

Run `make docker` with Docker installed. It builds an OpenOrbis + GoldHEN image, compiles the
plugin, runs the regression tests and writes `dist/cowboy_menu.prx`. The first build
downloads the toolchain; later builds reuse the cache.

Already have the toolchain? Set `OO_PS4_TOOLCHAIN` to its path and run `make`.

GitHub Actions also builds the prx and creates tagged releases.

## Install

1. Copy `cowboy_menu.prx` to `/data/GoldHEN/plugins/` on the PS4.
2. Add it under `[CUSA08519]` (EU) or `[CUSA03041]` (US) in `/data/GoldHEN/plugins.ini`.
3. Turn on the GoldHEN Plugin Loader and start RDR2.

For the US version:

```ini
[CUSA03041]
/data/GoldHEN/plugins/cowboy_menu.prx
```

## Status

The build, native layer and main player menus run. Weapon and horse menus still need more
testing on console.

US support uses the existing EU 1.32 offsets and has not been verified on console. Back up
your saves before testing.
