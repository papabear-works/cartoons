# Cartoons Studio

This folder holds your films, modular 2.5D character rigs, and CI/CD workflow.
The core skill (engine, commands, manuals) stays untouched in `X:\Cartoons`.
Keep the two apart: you can update the skill without touching studio work.

## Folder map

```text
X:\CartoonsStudio\
  .github\workflows\ci.yml     GitHub Actions CI (validates films, timings, voice & rigs)
  .agents\                     Antigravity workspace rules & 9-role `cinematic-crew` skill/workflow
  .gitignore                   ignores out/, binaries, rendered media, TTS caches
  .cartoonstudio               marker: voice scripts can resolve @ref paths from here
  README.md                    this file
  rigs\                        shared modular 2.5D character rig library (no engine edits)
    README.md                  rig customization reference
    custom_rig.h               RigSpec, enums, presets, ModularActor API
    custom_rig.cpp             2-bone IK, hands, shoes, lower body, shoulders, card renderer
    series_cast.h              recurring drama cast presets (Arthur, Claire, Evelyn, Sam) & props
    series_cast.cpp            procedural geometry & inked card props for series storytelling
  films\
    box_tower\                 36 s YouTube Short testing skit (hook, loop, physics payoff)
    rig_showcase\              12 s visual showcase of all 5 modular rig presets
    ep01_two_cups\             PapaBear's Town Ep 1 (18 s drama + Chatterbox TTS)
    ep02_unopened_lunch\       PapaBear's Town Ep 2 (18 s drama + Chatterbox TTS)
    ep03_wooden_sparrow\       PapaBear's Town Ep 3 (18 s drama + Chatterbox TTS)
    ep04_last_bus\             PapaBear's Town Ep 4 (18 s drama + Chatterbox TTS)
    ep05_bench_blooms\         PapaBear's Town Ep 5 finale (18 s drama + Chatterbox TTS)
    papa_soup_war\             52 s comedic Short in PapaBear's Town (custom props + G14 + TTS)
    <name>\                    one folder per film:
      <name>.cpp                 the scene
      <name>_rigs.cpp            optional: 1-line `#include "../../rigs/custom_rig.cpp"`
      <name>_timing.txt          shot lengths and order (no rebuild on edit)
      <name>_voice.txt           dialogue script (`shot | emotion | options | text`)
      voice\                     optional reference clips for this film
      out\                       everything rendered; ignored by git, safe to delete
  voices\                      shared speaker clips (6 to 15 s, clean, mono WAV)
```

## Current projects

| Project | Length | Status | Notes |
|---|---|---|---|
| `films/box_tower/` | 36.0 s | Preview ready (`out/box_tower/box_tower_preview.mp4`) | 11 shots, hook → curiosity loop → `-4.9 t²` gravity payoff → seamless outro loop; fixed-seed `box_tower_voice.txt` ready for `--voice auto` |
| `films/rig_showcase/` | 12.0 s | QA passed (`out/rig_showcase/qa/qa_sheet.jpg`) | 4 shots showcasing all 5 modular 2.5D rig presets, hand poses, lower body styles, shoes, and walk cycle |
| `films/ep01_two_cups/` – `ep05_bench_blooms/` | 5 × 18.0 s | Full HD + Voice rendered | **"PapaBear's Town — The Empty Bench"** 5-episode English tear-jerker drama series with life lessons, recurring cast (`series_cast.h`), indoor/outdoor town environments, and Chatterbox TTS dialogue |
| `films/papa_soup_war/` | 52.0 s | Full HD + Voice rendered | **"Don't Touch Grandpa's Secret Soup!"** 12-shot comedy Short in PapaBear's Town (`soupPot`, `ladle`, `chiliJar`, `sugarJar`, `milkCarton`, `steamCloud`, Gate G14 verified, Virality `92/100`, Compliance `approved`) |

## CI/CD Branching & Merging Workflow

All new features, rigs, docs, and film projects follow a branch-and-merge flow to `main`:

1. Create a short-lived branch from `main`:
   - `feat/<name>` — new rig/animation/tool features
   - `proj/<name>` — new films/shorts
   - `fix/<name>` — bug or QA fixes
   - `docs/<name>` — documentation updates
2. Make changes and verify locally:
   - Run `SHORT qa "X:/CartoonsStudio/films/<name>/<name>.cpp"` and inspect `out/<name>/qa/qa_sheet.jpg` across all 6 QA gates (`3D`, `Science`, `Space`, `Edges`, `Grip`, `Story`).
   - Run `SHORT preview` before rendering full-size `SHORT film`.
3. Commit and push the branch to `origin`:
   - GitHub Actions ([ci.yml](.github/workflows/ci.yml)) runs automatically on `main`, `feat/**`, `fix/**`, `proj/**`, and PRs to `main`.
   - CI checks `RK_SCENE(<name>)`, timing syntax, voice script emotions/shot names, rig `#pragma once` guards, and C++ delimiter balance.
4. Merge cleanly into `main` (`git merge --no-ff <branch>`) and push `origin main`.

> **License note:** Keep any remote for `X:\Cartoons` (the skill/engine itself) **private**. Your films and rigs in `X:\CartoonsStudio` are yours to host publicly or privately.

## Using Modular 2.5D Character Rigs

Films can use either the built-in `kit::Actor` (`max`, `ivy`, `gus`, `leo`) or the modular `studio::rig::ModularActor` from `rigs/` with the same inked cut-out 2.5D feel.

1. Add a 2-line sibling file `films/<name>/<name>_rigs.cpp` (compiled automatically by `short.py`):

   ```cpp
   #include "../../rigs/custom_rig.cpp"
   ```

2. Include the header in `films/<name>/<name>.cpp`:

   ```cpp
   #include "../../rigs/custom_rig.h"
   using namespace studio::rig;
   ```

3. Start from a preset (`presetMaxRig()`, `presetIvyRig()`, `presetGusRig()`, `presetLeoRig()`, `presetBuilderRig()`) or customize any `RigSpec` field (see [rigs/README.md](rigs/README.md) for all enums and options).

## Film Workflow (`short.py`)

Open Git Bash (or PowerShell) and define the helper once:

```bash
SHORT() { python "X:/Cartoons/scripts/short.py" "$@"; }
```

1. **Start a film** (`walker` on foot, `driver` in a car):

   ```bash
   SHORT new walker my_film --to "X:/CartoonsStudio/films/my_film"
   ```

2. **Write the scene & timing**, then inspect stills and a contact sheet:

   ```bash
   SHORT stills "X:/CartoonsStudio/films/my_film/my_film.cpp" walk:0,walk:1.2,react:0.6
   SHORT sheet  "X:/CartoonsStudio/films/my_film/my_film.cpp"
   ```

3. **Write the voice script** in `films/my_film/my_film_voice.txt`:

   ```text
   # shot | emotion | options | text
   walk  | calm      | at=0.3 seed=101 | Another morning on Maple Street.
   react | surprised | at=0.2 seed=102 | What is that up there?
   react | scared    |        seed=103 | It is falling!
   ```

   - `shot`: shot name from `<name>_timing.txt`, or `-` for the film clock (`at=<seconds>`).
   - `emotion`: `neutral`, `calm`, `happy`, `excited`, `surprised`, `angry`, `scared`, `sad`, `shout`.
   - `options`: `at=`, `exag=`, `cfg=`, `temp=`, `seed=`, `pause=` (empty allowed).
   - Optional header `@ref voices/ivy.wav` clones a speaker voice (resolved relative to the film folder or studio root).

4. **Generate the voice track** (first run downloads the ~3 GB Chatterbox model to `%USERPROFILE%\.cache\cartoon-shorts\tts\hf`):

   ```bash
   SHORT voice "X:/CartoonsStudio/films/my_film/my_film.cpp"
   ```

5. **Run the 6 QA gates** (first, middle, and last frame of every shot):

   ```bash
   SHORT qa "X:/CartoonsStudio/films/my_film/my_film.cpp"
   ```

   Inspect `out/my_film/qa/qa_sheet.jpg` against `X:\Cartoons\reference\qa.md`. Use `--full` for close checks on hands, edges, or faces.

6. **Render preview, then final 1080×1920 film**:

   ```bash
   SHORT preview "X:/CartoonsStudio/films/my_film/my_film.cpp" --voice auto
   SHORT film    "X:/CartoonsStudio/films/my_film/my_film.cpp" --voice auto
   ```

   `--voice auto` builds/refreshes the Chatterbox voice track from `<name>_voice.txt`. Use `--voice path/to/clip.wav` for a pre-recorded/externally mixed audio track (music, SFX, multi-speaker).

## What goes where

| File | Made by | Safe to edit? | Tracked in git? |
|---|---|---|---|
| `<name>.cpp`, `<name>_rigs.cpp` | `SHORT new` / you | yes | yes |
| `<name>_timing.txt` | `SHORT new` / you | yes (no rebuild needed) | yes |
| `<name>_voice.txt` | you | yes (re-run `SHORT voice`) | yes |
| `rigs/custom_rig.h`, `rigs/custom_rig.cpp` | studio library | yes | yes |
| `voices/*.wav` | you | yes | yes |
| `out/<name>/` | `SHORT` | no (delete for a clean start) | no (ignored) |

The skill manual is `X:\Cartoons\SKILL.md`. Errors: `X:\Cartoons\reference\troubleshooting.md`.
