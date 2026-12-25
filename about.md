# Whats the issue?
Geometry Dash's Audio Engine (FMOD) plays audio in chunks, if a song starts between these chunks, it waits until the next chunk is free to begin playing, this can cause an audio delay varying up to 12ms in some cases.
This bug can be easily showcased using the mod [FMOD Hacker](mod:square3ang.fmod-hacker) and changing the Buffer Size to 8192.

# How does this mod fix it?
This mod offsets music by the amount of milliseconds left until the next audio chunk, causing music to remain in sync even though a chunk isnt free.

# Support
Please support me on [Ko-fi](https://ko-fi.com/thesillydoggo) (https://ko-fi.com/thesillydoggo)

Any amount of money is greatly appreciated :)