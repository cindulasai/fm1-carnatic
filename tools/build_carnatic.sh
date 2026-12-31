#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
set -eu
cd "$(dirname "$0")/.."
DEV_TOOLCHAIN_ROOT="${FM1_TOOLCHAIN_ROOT:-$HOME/fm1_dark/toolchain}"
export JIELI_TOOLCHAIN="${JIELI_TOOLCHAIN:-$DEV_TOOLCHAIN_ROOT/toolchain}"
export AC79_SDK="${AC79_SDK:-$DEV_TOOLCHAIN_ROOT/ac79-sdk}"
export PYTHON="${PYTHON:-$PWD/.venv/bin/python}"
export EN_FONT_NORAQM="${EN_FONT_NORAQM:-1}"
exec sh build.sh "$@"
