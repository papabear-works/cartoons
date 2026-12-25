# Cartoons Studio

This folder holds your films. The skill (engine, commands, manuals) is in
`X:\Cartoons`. Keep the two apart: you can update the skill without touching films.

## Folder map

    X:\CartoonsStudio\
      README.md              this file
      .cartoonstudio         marker: voice scripts can use paths from this folder
      films\<name>\          one folder per film
        <name>.cpp             the scene
        <name>_timing.txt      shot lengths and order
        <name>_voice.txt       what is said and how it feels
        voice\                 optional reference clips for this film
        out\                   everything rendered; safe to delete
      voices\                shared speaker clips (6 to 15 s, clean, mono WAV)

## Workflow

Open Git Bash and define the command once in the window:

    SHORT() { python "X:/Cartoons/scripts/short.py" "$@"; }

1. Start a film. `walker` is on foot, `driver` is in a car:

       SHORT new walker my_film --to "X:/CartoonsStudio/films/my_film"

2. Write the scene and `my_film_timing.txt`. Look at pictures first:

       SHORT stills "X:/CartoonsStudio/films/my_film/my_film.cpp" walk:0,walk:1.2,react:0.6
       SHORT sheet  "X:/CartoonsStudio/films/my_film/my_film.cpp"

3. Write the voice in `films\my_film\my_film_voice.txt`. One line per sentence:

       # shot | emotion | options | text
       walk  | calm      | at=0.3 | Another morning on Maple Street.
       react | surprised | at=0.2 | What is that up there?
       react | scared    |        | It is falling!

   - `shot`: the shot name from the timing file. Use `-` to place a line at a
     time on the film clock with `at=<seconds>`.
   - `emotion`: neutral, calm, happy, excited, surprised, angry, scared, sad,
     shout. Each emotion sets the Chatterbox `exaggeration` and `cfg_weight`.
     Higher exaggeration gives stronger feeling. Lower cfg gives slower,
     more careful speech.
   - `options` may be empty. `at=` seconds into the shot, `exag=` 0 to 1,
     `cfg=` 0 to 1, `temp=`, `seed=`, `pause=` seconds after the line.
   - The first line in a shot starts 0.2 s after the shot starts. Later lines
     in the same shot follow the line before.
   - Put `@ref voices/ivy.wav` on a line at the top to clone a voice. The path
     is from the film folder, or from this studio folder.

4. Make the voice track:

       SHORT voice "X:/CartoonsStudio/films/my_film/my_film.cpp"

   First time only: run `SHORT voice-setup` once. It installs Chatterbox TTS on
   your NVIDIA GPU (about 4 GB on disk) in `%USERPROFILE%\.cache\cartoon-shorts\tts`.
   The command prints each line with its time and warns when a line runs past
   its shot. Lines that did not change are not made again.

5. Run the QA gates. This makes a gate sheet with the first, middle and last
   frame of every shot:

       SHORT qa "X:/CartoonsStudio/films/my_film/my_film.cpp"

   Open `out/my_film/qa/qa_sheet.jpg` and check the six gates in
   `X:\Cartoons\reference\qa.md`: 3D, science, space, boundaries, hand grip,
   story. Fix what fails, then run `SHORT qa` again. Add `--full` for full-size
   pictures when you check a hand or a frame edge.

6. Check the picture, then render with the voice:

       SHORT preview "X:/CartoonsStudio/films/my_film/my_film.cpp" --voice auto
       SHORT film    "X:/CartoonsStudio/films/my_film/my_film.cpp" --voice auto

   `--voice auto` makes or refreshes the voice track from the script and puts
   it under the film. `--voice path/to/clip.wav` uses a recording instead.
   Add `--ref "X:/CartoonsStudio/voices/ivy.wav"` to force a reference voice.

## What goes where

| File | Made by | Safe to edit? |
|---|---|---|
| `<name>.cpp` | `SHORT new`, then you | yes |
| `<name>_timing.txt` | `SHORT new`, then you | yes; no rebuild needed |
| `<name>_voice.txt` | you | yes; run `SHORT voice` again |
| `voices/*.wav` | you | yes |
| `out/<name>/qa/qa_sheet.jpg` | `SHORT qa` | no; made again in seconds |
| `out/<name>/` | `SHORT` | no; delete it for a clean start |

The skill manual is `X:\Cartoons\SKILL.md`. Errors: `X:\Cartoons\reference\troubleshooting.md`.
