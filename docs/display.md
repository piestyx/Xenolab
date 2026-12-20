[Xenolab v1.0 · Flight manual](../README.md) / [Inside Xenolab](README.md)

# Setting up the display

I draw the lab at **640 × 360** and enlarge each pixel by a whole number.
The window stays at that size for the flight. On a multi-monitor desktop,
X11 can report the size of all your screens together. If you can’t reach
the controls at the bottom, close the window and choose a smaller scale.

```sh
XENOLAB_SCALE=2 ./xenolab 42
```

| Scale | Window | When I choose it automatically |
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
| Xenolab needs a local X display | Is X11 or XWayland running? I support local screen zero, including `:0`, `:1.0` and `unix:0`. The game has no TCP or remote X backend. |
| X server refused the connection | Use the same login and environment as your desktop. Check that the file named by `XAUTHORITY`, or the usual `$HOME/.Xauthority`, is readable by that user. |
| Xenolab needs a 24-bit X display | I use the standard TrueColor layout at depth 24 with 32-bit little-endian pixels. |
| LOG WRITE FAILED | The window is fine. Check that you can create a new file in the folder you launched the game from and that the disk has space. |

If you have no display, you can still run `make test` or
`./xenolab --replay docs/flights/42.xlog`. The
[other headless modes](recording.md) also work without X11.

## What the window needs

I wrote the [X11 client](../src/x11.s) directly against the local protocol.
It tries the Linux abstract socket and then the filesystem socket. For
authorisation, it looks through the first 256 KiB of the authority file
for a local or wildcard `MIT-MAGIC-COOKIE-1` entry. It uses
`XAUTHLOCALHOSTNAME` or the kernel hostname for the local name.
Without a matching cookie the server’s existing access rules decide
whether to accept the connection. You don’t need to send me this file
to report a problem.

I read the server’s keyboard mapping at startup and use the unshifted and
shifted symbols in the first group. Arrows and Backspace can repeat.
The close button uses `WM_DELETE_WINDOW`.

Each frame travels in strips sized to fit the server’s request limit.
I assemble those strips in a pixmap, then present the complete frame in
one copy. I aim for a frame every 34 milliseconds and pause drawing
when the window is unmapped. The simulation has its own clock, so a
slow desktop costs you no turns.

## Test the window

I use [this optional driver](../tests/display.py) to play through the actual
window and capture what the player sees. It needs Python 3 and
`libX11.so.6`. Keep the window visible and unobscured for screenshots.

```sh
make
python3 tests/display.py --seed 42 --scale 2 \
    shot=build/start.png f1 shot=build/help.png esc s enter space shot=build/slide.png
```

The driver finds the child window by process ID, checks the plant icon,
sends events to that window, reads pixels with `XGetImage` and writes PNGs.
At the end it requests a normal window close and checks the exit status.

You can pass single characters, named keys such as `left`, `down`, `space`,
`enter`, `backspace` and `esc`, or instructions such as `click=100,330`
in logical pixels and `pause=0.5` in seconds. Screenshot paths are relative
to your shell. The game writes its recordings under `build/display` unless
you choose another folder with `--cwd`.
