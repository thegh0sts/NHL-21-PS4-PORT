# NHL 21 PS4 port: handoff

State on 2026-12-08. The next thing to do is at the end, under **Next steps**.

## The project

- Runs the PS4 build of NHL 21 natively on Windows with the SacredFire/bbport loader:
  - the game's own x86-64 code;
  - Windows versions of the PS4 system libraries (`src/runtime_*.c`);
  - graphics through a shadPS4-based Vulkan backend (`gpu/shadps4/video_core`).
- Started from the NHL 19 port (v0.2.1), itself a fork of GNSB's UFC 3 port, so most fixes are shared (see **Shared code**). NHL 20 was started from this port.
- Game: **CUSA18182** (Europe) with update **1.10**, recognised by a fingerprint of its executable (`scripts/game_check.py`, profile `nhl21`). Only that version is recognised.
- Repo: `I:\PS4-ports\NHL-21-PS4-PORT` (moved on 2026-12-22), GitHub `thegh0sts/NHL-21-PS4-PORT`. Commits use `17183580+thegh0sts@users.noreply.github.com`.
- **Never commit or publish game files or files made from them:** `nhl21\` (the dump), `out\` (`boot*.bin`, `eboot.elf`, ...), `user\`. Only `out\run.txt` and launcher logs can be shared.
- **No EA art in the repo or in anything we make.** The README banner image is hosted on GitHub as an attachment.

## Building, running, releasing

All in the MSYS2 **CLANG64** shell, from the repo folder:

```
bash scripts/build-msys2.sh                         # build (out/windows/bin)
bash scripts/run-msys2.sh nhl21                     # first run: prepares out/ from the dump
BB_SKIP_PREPARE=1 bash scripts/run-msys2.sh         # later runs; log in out/run.txt
bash scripts/package-msys2.sh                       # dist/NHL21Native-windows-x86_64.zip
```

- The version comes from `git describe --tags`. **Tag before building**, or the build is `vX-dirty` / `vX-N-gHASH`.
- Release, in this order:
  1. `git tag vX`
  2. build, then package
  3. `git push origin vX`
  4. `gh release create vX dist/NHL21Native-windows-x86_64.zip --title "NHL 21 port vX" --notes-file docs/release-notes/vX.md`

  Claude sessions can't create tags or releases on GitHub: the owner runs these.

## Releases

| Version | Date | Contents |
|---|---|---|
| v0.1.0 | 2026-11-11 | First test release: menus, team select, Play Now matches at ~58-60 FPS; launcher `NHL21.exe` |
| v0.1.1 | 2026-11-14 | HangMonitor crash while loading (thread stack addresses now reported) |
| v0.1.2 | 2026-11-18 | SimThread crash at guest offset 0x885d71 (improved red-zone fix) |
| v0.1.3 | 2026-12-06 | Ice reflections (as NHL 19 v0.3.2), a texture-cache crash fix |
| v0.1.4 | 2026-12-23 | FSR 3.1 (experimental, `BB_UPSCALER=fsr3`), the redesigned launcher with self-update |

Release notes: `docs/release-notes/`. `linux-test.md` covers the Linux test builds.

## The redesigned launcher (v0.1.4)

Written on 2026-12-06/07. Run under Wine on 2026-12-22 with stand-in game files: all tabs, settings from v0.1.3, Play, FSR 3.1 and the update strip work.

The redesigned launcher, ported from NHL 19's v0.3.3 launcher (`packaging/windows/sacredfire_launcher.c`):

- 5 tabs: Game, Display, Controls, Advanced, Log. There is no Online tab: the online controls are hidden and forced to Offline.
- CUSA18182 and update 1.10, no Update-folder field.
- **7 languages without English (UK):** ENG (US), FRE, GER, SWE, FIN, CZE, RUS (game ids ENG_US, FRE_FR, GER_DE, SWE_SE, FIN_FI, CZE_CZ, RUS_RU). NHL 19 keeps UK.
- The release link points to this repo; class and property names use NHL21.
- Self-update: `scripts/self_update.py` (NHL21 names) and `tests/test_self_update.py`.
- `scripts/package-msys2.sh` and `package-windows.sh` copy `packaging/windows/banner.png` into the package when it exists. The banner otherwise comes from the user's dump (`sce_sys\pic1.png`). **Never commit EA art as `banner.png`.**
- It still uses NHL 19's navy colours. **The themes and the sun/moon switch are not in the code yet.**

The themes are designed in the Claude design canvas "NHL 21 launcher" (id `c042c033-d0e7-4b70-a7a5-1b7df7b91faa`). Boards: Paper21* (light), Dark21*, Themed21 plus Themed21Light/Dark (with the toggle). Light is the default.

| Theme | Background | Accent | Second colour |
|---|---|---|---|
| Light ("Paper") | `#ECEAE5` | red `#C8102E` | navy `#0B2346`, magenta caret, lime strip |
| Dark | `#0E0E10` | red `#E0182F` | |

The footer has the sun icon, the switch and the moon icon between Stop and Add to Steam, with a gap before Add to Steam. The setting is saved as `dark=` in `sacredfire.ini` and defaults to 0. Copy the mechanics from NHL 19's launcher: the palette struct, `apply_theme`, `ID_SUN`/`ID_MOON`/`ID_DARK`.

## Online and local multiplayer

- **Online:** not available; the port only runs the network mode without a server (`BB_ONLINE_SERVER=127.0.0.1`).
- **Local multiplayer:** the runtime supports up to four controllers, one player each (ports 2-4):
  - the in-game menu toggle;
  - `local_multiplayer` in `bbport.ini` / `BB_LOCAL_MULTIPLAYER`;
  - `port.N=` bindings;
  - offline only; players 2-4 are named "Player N".

  It is untested on NHL's controller-select screen. The README still says "Not yet".

## Performance work from NHL 19 to port (2026-12-08)

Done in NHL 19 on 2026-12-08, in three commits. On a 4080 Super:

- gameplay holds 60 FPS;
- pre-game ~32-46 → 50-55 FPS;
- goal replays → 51-58 FPS;
- write-fault readbacks ~200/s → ~35/s.

Full details are in the Claude project doc `claude/nhl20-21-performance-port.md`. **This repo's `vk_rasterizer.cpp` (242,053 bytes) and `vk_constant_ring.h` (4,198 bytes) match NHL 19's from before the changes**, so they can be applied as in NHL 19. Do NHL 21 before NHL 20.

1. **Constant ring fix** (`vk_constant_ring.h`, `Stamp`): the pending stamp is published once its tick is over, also when the packet allocated nothing. A full ring was never retired, and every constant fell to the draw recording thread. **Most valuable; probably the same bug here.**
2. **Constant reuse** (`BB_RING_REUSE`, default on):
   - `CollectRingBindings`: hashes the bytes and binds an equal copy still in the ring again;
   - `vk_constant_ring.h`: reuse floors (`NoteReuse`, `EndPacket`, `Limit`, `Holds`, `LastAllocation`);
   - `PostDraw` calls `EndPacket`.
3. **Readback waits on the faulting thread** (`BB_READBACK_PREWAIT`, default on, `buffer_cache.cpp` `ReadMemory`): the faulting thread waits for the GPU, and the work is first submitted through `liverpool->SendInOrderCommand` if it is still being recorded.
4. **Copies beside GPU data without a fault** (`BB_COPY_BESIDE_GPU`): `src/runtime.c`, `runtime.h`, `runtime_memory.c`, `gpu/shim/bbgpu.cpp`, `Rasterizer::CopyBesideGpu`, `BufferCache::CopyBesideGpu`, `MemoryTracker::MarkCpuModifiedBesideGpu`.
5. **Statistics:**
   - `BB_FAULT_STATS`: `src/platform/platform_win.c`, plus write-fault time per step in `Rasterizer::OnWriteFault`;
   - `BB_SECTIONS`: stage A timers, the constant-buffer skip and reuse counts, the ring-full report.

These don't carry over as is:

- NHL 19's `patches/NHL19-Performance.xml` (an inline copy loop turned into a memcpy call) uses NHL 19 addresses. Check this game's write-fault sites for a similar loop. **This repo's `scripts/patches.py` is older** (9,190 bytes): it has no `Signature` support, and so no `Relocate="false"` either. Port NHL 19's `patches.py` first if a code patch is needed.
- `BB_WRITE_STEP=1` became NHL 19's default (no jersey shake with write windows off). Here it needs a visual check first.
- The SSE4a patch (planned for NHL 19) uses NHL 19 addresses.

Test: CPU vs CPU through the pre-game and a goal replay:

```
BB_FRAME_STATS=1 BB_SECTIONS=1 bash scripts/run-msys2.sh
```

Read `Faults`, `Write fault time`, `Readback sites`, `Copies beside GPU data`, `Readback waits on the faulting thread`, `stage A constant buffers per draw`, `Constant ring full` and the frame stats in `out/run.txt`.

## Shared code: the other ports

- NHL 19 (`NHL-19-PS4-PORT-WINDOWS`, v0.3.3) is the base. Fixes there usually apply here and in NHL 20.
- The improved red-zone fix (`src/runtime_fp.c`) is the same in NHL 19, 20, 21, NHL 24 and Madden 17.
- A one-off "Device lost" on an RTX 3070 while the main menu loaded was reported against v0.1.1; the cause is unknown.

## Next steps

1. Add the themes and the sun/moon switch to the launcher.
2. Port the performance work above, test it with the statistics, then release it.
3. Test local multiplayer with 2-4 controllers and update the README's status table.
4. Check the graphics details listed as unchecked in the README (jerseys, beards, hub tiles) and the untested modes.
