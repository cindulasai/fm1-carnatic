#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
set -eu
cd "$(dirname "$0")/.."
EMU="${FM1_EMULATOR:-fm1-live}"
# (a new unit starts in any raga; the emulator has no noise to draw one from, so its clock varies a little instead)
exec "$EMU" --fwsc "${1:-build/fm1-carnatic-2.0.0.fwsc}" --mhz "$((160 + $$ % 16))" --midi none
