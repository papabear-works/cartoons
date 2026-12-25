# Story-Literal Visual Cue Table — `papa_soup_war` (Gate G14)

- **Missing props / cast to fabricate (outside `engine/`):** Fabricated in `films/papa_soup_war/papa_soup_war_props.{h,cpp}` (`soupPot`, `ladle`, `chiliJar`, `sugarJar`, `milkCarton`, `steamCloud`).
- **Audio lock file:** `out/papa_soup_war/papa_soup_war_voice.json` *(all 12 lines locked — zero overruns)*
- **Cue stills command:** `python "X:/Cartoons/scripts/short.py" stills "X:/CartoonsStudio/films/papa_soup_war/papa_soup_war.cpp" hook_pot:0.5,wrong_jar:2.0,dump_splash:0.8,dump_splash:1.9,max_taste:0.9,max_taste:2.4,milk_sprint:1.8,maya_fix:2.4,park_bench:2.2,loop_outro:2.2 --full`

| Acoustic Window | Shot | Literal Spoken Phrase | Required 3D Entities (Add if Missing) | Literal Action / Before→After State | Camera Framing & `810x940` Safe Zone |
|---|---|---|---|---|---|
| `0.22–3.30s` | `hook_pot` | `"One rule in PapaBear's Town: never touch Grandpa's soup!"` | Arthur + `soupPot(false)` + `ladle` + `chiliJar` + `sugarJar` | True **"before"** state: golden soup simmering with white steam; Arthur points at pot | Kitchen mid-wide, table props clear of caption |
| `3.72–5.69s` | `max_sneak` | `"A tiny pinch of salt? He'll never even know!"` | Max + `soupPot(false)` + `chiliJar` + `sugarJar` | Max sneaks right-to-left (`walk=true`, smug grin) reaching toward jars | Clear 3/4 walk inside margins |
| `7.92–10.22s` | `wrong_jar` | `"Wait... why does this salt jar have flames on it?!"` | Max + Arthur + `chiliJar` + `sugarJar` + `soupPot(false)` | Max points at **red flame jar** (`surprised`); Arthur steps in shocked (`z=5.55` wide margin) | Two-shot with flame jar unobstructed |
| `12.40–15.77s` | `dump_splash` | `"Whoa! Whoa! That whole jar just fell in!"` | Max + `chiliJar` (tilting) + `soupPot(false→true)` + `steamCloud(false→true)` | **Before → After:** tipped chili jar + golden soup switches to glowing volcanic red + angry steam at `t=1.25s` | Medium shot `z=5.55` framing jar, pot & raised hands |
| `16.45–18.36s` | `ivy_warns` | `"Max... even the steam looks angry now."` | Ivy + Max + `soupPot(true)` + `steamCloud(true)` | Ivy deadpan (`tired`/`point`) at angry red steam; Max sweats | Clear two-shot; props on table `y=0.80` |
| `20.58–23.77s` | `max_taste` | `"One brave spoonful... OH! MY TONGUE IS ON FIRE!"` | Max + `ladle` + `soupPot(true)` + `steamCloud(true)` | **Before → After:** smug (`0–1.45s`) → wince/panic/armsUp + sweat (`1.45s`) | Reaction `z=5.55` keeping raised hands clear |
| `25.08–27.47s` | `milk_sprint` | `"Milk! Somebody bring milk! My eyebrows are sweating!"` | Max + `milkCarton` on coffee table (`y=0.42`, `x=-0.55`) | Max sprints left→right (`walk=true`, `L` front!, panicked talk) past `milkCarton` | LivingRoom wide; clear of red book & edges |
| `29.42–32.33s` | `maya_fix` | `"Relax, Max. You dumped cinnamon candy in Grandpa's pot."` | Maya + Max + `sugarJar` + `milkCarton` | Maya strolls in calmly pointing at blue sugar jar; Max shifts `panic→surprised` | Two-shot, warm LivingRoom |
| `34.02–36.90s` | `grandpa_twist` | `"Old jar, sweet secret! Keeps snoops out of my kitchen!"` | Arthur + Maya + `chiliJar` + `soupPot(true)` | Arthur grins/laughs (`smug→laugh`), Maya giggles with `armsUp` | Kitchen two-shot, props crisp |
| `38.62–40.93s` | `park_bench` | `"Best soup in town... once my tongue forgives me!"` | Arthur + Max + Ivy + Maya + `soupPot` + 2 `coffeeMug` on bench (`y=0.616`) | Cast gathered smiling in sunny PapaBear's Town; Max rubs chin sheepishly | Wide mountain vista `z=2.8`; feet above caption |
| `43.42–45.30s` | `baby_laugh` | `"Even Toby thinks you're hilarious, Uncle Max!"` | Toby + Max + Arthur + `soupPot` | Baby Toby bounces `armsUp`/`laugh`; Max flips `dazed→grin` | Warm closer park frame |
| `47.82–50.27s` | `loop_outro` | `"Now... who wants to touch Grandpa's OTHER secret pot?"` | Arthur + `soupPot(false)` + `chiliJar` + `sugarJar` | Callback framing matching Shot 1! Arthur winks/points → seamless loop | Identical Kitchen silhouette to Shot 1 |

## Gate G14 Sign-Off (`06 QA Critic`)
- [x] All spoken props fabricated outside `engine/` and grounded flush on `0.15`/`0.42`/`0.616`/`0.80`.
- [x] Exact timestamps locked from `out/papa_soup_war/papa_soup_war_voice.json` (zero overruns).
- [x] Every before→after state holds true "before" until the spoken turning point (`dump_splash` at `1.25s`, `max_taste` at `1.45s`).
- [x] Re-verify updated `--full` stills (`wrong_jar:0.05`, `dump_splash:1.9`, `max_taste:2.4`, `milk_sprint:1.4`, `park_bench:2.2`) — **Gate G14 PASSED**.
