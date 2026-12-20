[Xenolab v2.0 · Flight manual](../README.md) / [Inside Xenolab](README.md)

# Setting up the display and sound

Xenolab draws the lab at **640 × 360** and scales it by a whole number.
The window stays at that size for the flight. On a multi-monitor desktop,
X11 can report the size of all your screens together. If you can’t reach
the controls at the bottom, close the window and choose a smaller scale.

```sh
XENOLAB_SCALE=2 ./xenolab 42
```

| Scale | Window | When the game selects it |
| ---: | --- | --- |
| 1 | 640 × 360 | The screen is too small for 2× |
| 2 | 1280 × 720 | At least 1280 × 768 |
| 3 | 1920 × 1080 | At least 1920 × 1160 |
| 4 | 2560 × 1440 | Only when you request it |

## If the window won’t open

Run the game from a terminal inside your desktop session, as your usual
user. On Wayland you’ll need XWayland. You can check which display your
terminal is using with `printf '%s\n' "$DISPLAY"`.

| Message | What I’d check |
| --- | --- |
| Xenolab needs a local X display | Is X11 or XWayland running? The game supports local screen zero, including `:0`, `:1.0` and `unix:0`. It has no TCP or remote X backend. |
| X server refused the connection | Use the same login and environment as your desktop. Check that the file named by `XAUTHORITY`, or the usual `$HOME/.Xauthority`, is readable by that user. |
| Xenolab needs a 24-bit X display | Check for a standard TrueColor layout at depth 24 with 32-bit little-endian pixels. |
| LOG WRITE FAILED | The window is fine. Check that you can create a new file in the folder you launched the game from and that the disk has space. |

If you have no display, you can still run `make test` or
`./xenolab --replay docs/flights/42.xlog`. The
[other headless modes](recording.md) also work without X11.

## What the window needs

The [X11 client](../src/x11.s) speaks the X11 protocol directly.
It tries the Linux abstract socket and then the filesystem socket. For
authorisation, it looks through the first 256 KiB of the authority file
for a local or wildcard `MIT-MAGIC-COOKIE-1` entry. It uses
`XAUTHLOCALHOSTNAME` or the kernel hostname for the local name.
Without a matching cookie the server’s existing access rules decide
whether to accept the connection. You don’t need to send me this file
to report a problem.

At startup the client reads the server’s keyboard mapping. It uses the
unshifted and shifted symbols in the first group. Arrows and Backspace can repeat.
The close button uses `WM_DELETE_WINDOW`.

Each frame travels in strips sized to fit the server’s request limit.
The client assembles those strips in a pixmap, then presents the complete
frame in one copy. It aims for a frame every 34 milliseconds and pauses drawing
when the window is unmapped. The simulation has its own clock, so a
slow desktop costs you no turns.

## Sound

The sound control is at the top of the flight deck. Click it or press
**U** anywhere. The setting lasts until you quit. To start with sound
off, run `XENOLAB_AUDIO=0 ./xenolab`. To change the volume, look for
**Xenolab** in your desktop mixer while sound is on.

| Indicator | What it means |
| --- | --- |
| U SOUND ON | The desktop has accepted the playback stream. |
| U MUTED | The stream is closed. Press **U** to reopen it. |
| U TUNING | The game is waiting for the local audio service to reply. |
| U RETRY SOUND | Sound is unavailable. You can keep playing and press **U** to try again. |

The [audio client](../src/pulse.inc) uses the native PulseAudio protocol
on `$XDG_RUNTIME_DIR/pulse/native`. That can be a standalone PulseAudio
server or the PulseAudio service supplied by PipeWire. Check that the
service is running in the same desktop session. A remote server, a custom
`PULSE_SERVER` path or an ALSA device alone won’t work. The client relies
on the local server accepting your user ID. It doesn’t read a sound
server cookie, launch a helper or ask for microphone access.

The [mixer](../src/sound.inc) generates signed 16-bit stereo samples at
24 kHz. It asks for 80 ms of buffering and fills requests as the desktop
consumes samples. The window polls both sockets. If a sound request fails,
the lab stays open. Unmapping the window closes the stream. Mapping it again
restores sound if it was on. Headless commands never open an audio socket.

### Reading the slide by ear

A note begins at 220 Hz for zero and rises by 5 Hz per point on the dial.
A plays first, towards the left. B follows 133 ms later towards the right.
The order also works in mono. If you scrub to another step or change the
channel, the mixer drops any pending note from the old pair.

On seed 42, try a cut and listen to plant at step six. Compare it with
seed 18. The [audio tests](../tests/audio.py) measure both pitches against
the printed readings on all five channels. I use the [offline test
entry point](../tests/mix.s) to do that without opening a window.

## Test the window

[This optional driver](../tests/display.py) plays through the actual
window and captures what the player sees. It needs Python 3 and
`libX11.so.6`. Keep the window visible and unobscured for screenshots.

```sh
make
make test-window
python3 tests/display.py --seed 42 --scale 2 \
    shot=build/start.png f1 shot=build/help.png esc s enter space shot=build/slide.png
```

The driver finds the child window by process ID, checks the plant icon,
sends events to that window, reads pixels with `XGetImage` and writes PNGs.
At the end it requests a normal window close and checks the exit status.

The [sound test](../tests/audio_window.py) runs a private stand-in for the
audio server. It splits replies between packets, collects stereo samples
and cuts the connection while the experiment is running. The resulting
flight must still match the [original recording](flights/42.xlog).
Both parts of `make test-window` leave your speakers quiet.

The [mouse tests](../tests/pointer.py) run in temporary folders under
`build/`. They compare the recordings against scripted flights, including
one that closes the game and comes back to finish a rescue. They also
follow the debrief links, tune the journal receiver, start practice
and launch a date from the daily calendar. To capture the
deck yourself, leave off `--seed` and use a fresh working directory.

```sh
python3 tests/display.py --cwd build/deck-test shot=build/deck.png r 4 h shot=build/hint.png
```

You can pass single characters, named keys such as `left`, `down`, `space`,
`enter`, `backspace` and `esc`, or instructions such as `click=100,330`
in logical pixels and `pause=0.5` in seconds. Screenshot paths are relative
to your shell. The game writes its recordings under `build/display` unless
you choose another folder with `--cwd`.
