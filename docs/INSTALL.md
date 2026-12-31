# Installing FM1 Carnatic on an FM-1

FM1 Carnatic has been installed and played on one real FM-1 with the newer flash chip (JEDEC `B36014`): from the official V15 and from FM1 Dark, and back to both. Other units, timing and battery life have not been measured. Installing custom firmware is at your own risk, without warranty.

## Before you start

- Back up anything you want to keep: saved data on the FM-1 can be lost when you change firmware.
- Connect the FM-1 with a USB data cable straight to the computer, not through a hub.
- Do not unplug it or switch it off while it is writing.

## Install

Download `fm1-carnatic-2.0.0.fwsc` from the [latest release](https://github.com/cindulasai/fm1-carnatic/releases/latest). Then, from this repository:

```sh
python3 -m venv .venv
.venv/bin/pip install mido python-rtmidi
.venv/bin/python tools/fm1_install.py path/to/fm1-carnatic-2.0.0.fwsc
```

If the connection drops, the FM-1 stays in update mode. Run the same command again to finish.

## Go back to the official firmware

Get the official firmware from M-VAVE and install it the same way, adding `--force`. This rewrites the whole flash, so take the same care. On the unit tested, V15 worked; V16 was refused before anything was written.

For an FM-1 that does not start, `tools/fm1_rescue.sh` puts stock firmware back through the chip's own update mode.
