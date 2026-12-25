# Story-Literal Visual Cue Table — `<film_stem>` (Gate G14)

Copy this file to `films/<film_stem>/<film_stem>_story_cues.md` in **Stage 1 (`01 Story Architect`)**, backfill exact `start–end` timestamps from `out/<film_stem>/<film_stem>_voice.json` in **Stage 2 (`05 Voice & Sound`)**, implement in `<film_stem>.cpp` in **Stage 3**, and verify with `short.py stills <film_stem>.cpp <cue_list> --full` in **Stages 4 & 5**.

- **Missing props / cast to fabricate (outside `engine/`):** `none` (or list additions for `rigs/series_cast.{h,cpp}` / `environments/town_env.{h,cpp}`)
- **Audio lock file:** `out/<film_stem>/<film_stem>_voice.json`
- **Cue stills command:** `python "X:/Cartoons/scripts/short.py" stills "X:/CartoonsStudio/films/<film_stem>/<film_stem>.cpp" <shot:sec,...> --full`

| Acoustic Window | Shot | Literal Spoken Phrase | Required 3D Entities (Add if Missing) | Literal Action / Before→After State | Camera Framing & `810x940` Safe Zone |
|---|---|---|---|---|---|
| `0.00–0.00s` *(lock in Stage 2)* | `shot_1` | `"[Opening hook phrase]"` | Hero rig + key visual prop | True **"before"** state visible at Frame `0` | Medium/tight; prop unobstructed inside safe box |
| `0.00–0.00s` *(lock in Stage 2)* | `shot_2` | `"[Spoken problem / negation]"` | Secondary rig + prop | Hold **"before"** state (empty/still/problem) | Clean eye lines, clear foreground/midground |
| `0.00–0.00s` *(lock in Stage 2)* | `shot_3` | `"[Spoken verb / turning point]"` | Added prop/rig if needed | Physical verb animated within `±0.5s` of cue | Tracks movement with zero edge crop |
| `0.00–0.00s` *(lock in Stage 2)* | `shot_4` | `"[Transformation / resolution]"` | Climax prop / lighting / cast | Visible **before → after** switch on cue | Wide/payoff frame; caption clear of feet/props |

## Gate G14 Sign-Off (`06 QA Critic`)
- [ ] Every concrete spoken noun/group/prop exists in 3D and sits grounded on verified height (`0.15`/`0.42`/`0.56`/`0.616`/`0.80`).
- [ ] Every spoken verb drives a deterministic `RigKey` / pure-time `w->tick(t)` action within `±0.5s` of `out/<film_stem>/<film_stem>_voice.json`.
- [ ] Zero spoiled "after" states prior to the spoken turning point.
- [ ] Cue-timestamp `--full` stills inspected via `read_file` match narration 1:1.
