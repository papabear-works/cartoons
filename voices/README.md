# Speaker clips

Reference voices for Chatterbox TTS voice cloning.

- 6 to 15 seconds of one speaker. No music, no noise, no other voices.
- WAV, 16 kHz or higher, mono.
- Use a voice you have the right to use. Do not clone a real person without
  their permission.
- Name the file after the character: `ivy.wav`, `max.wav`.
- Use it at the top of a voice script for the whole film, or per line for multi-character scenes:

      @ref voices/ivy.wav
      kitchen_pour | calm | ref=voices/arthur.wav seed=201 | Good morning.
      maya_sits    | calm | ref=voices/maya.wav   seed=204 | Grandpa!

The path is from the film folder first, then from this studio folder (`ref=none` resets a single line back to the seed default).
