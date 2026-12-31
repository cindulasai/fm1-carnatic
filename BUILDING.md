# Building FM1 Carnatic

FM1 Carnatic targets the M-VAVE FM-1 and uses the inherited JieLi pi32v2 toolchain and AC79 SDK. The source tree does not include SDK binaries.

## Requirements

- macOS or Linux with Python 3 and Pillow.
- JieLi Linux x86-64 toolchain (`pi32v2/bin/clang`). On Apple Silicon, the build invokes it through Docker with x86-64 emulation.
- AC79 SDK `AC79NN_SDK_V1.2.1_2023-12-13` (commit `d179b4484759423312073f5fbb232501aa491047`). The build verifies pinned SDK files.
- Docker Desktop or another running Docker-compatible VM on macOS.

`tools/get_toolchain.sh` downloads the toolchain. The SDK is at <https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK>. The build looks for both under `FM1_TOOLCHAIN_ROOT` (default `~/fm1_dark/toolchain`, with the folders `toolchain` and `ac79-sdk`). Keep the source inside your home folder if your Docker VM shares only that.

## Build

```sh
python3 -m venv .venv
.venv/bin/python -m pip install Pillow
./tools/build_carnatic.sh --release 2.0.0
```

The wrapper sets `JIELI_TOOLCHAIN` and `AC79_SDK` from `FM1_TOOLCHAIN_ROOT`. To use explicit paths:

```sh
JIELI_TOOLCHAIN=/path/to/toolchain AC79_SDK=/path/to/ac79-sdk \
  PYTHON="$PWD/.venv/bin/python" ./tools/build_carnatic.sh --release 2.0.0
```

## Outputs

- `build/fm1-carnatic-2.0.0.fwsc`: firmware and update-loader package.
- `build/amb.bin`, `build/amb.elf`, `build/amb.dis`: application outputs used by the build checks.
- `build/loader/ota.bin`: update loader.

The build checks firmware memory bounds, RAM-resident routines, register access, soft-double references and `.fwsc` structure. A successful build does not establish physical device safety or sound quality. The current project still needs flash-storage isolation work before a hardware installation should be attempted.
