# Toy Edition — Environment (verified, not assumed)

All commands were run on this machine and their real outputs captured.

| Tool | Command | Output | Notes |
|---|---|---|---|
| KiCad CLI | `kicad-cli --version` | **10.0.8** | Pre-existing current-user install. KiCad 10 opens/saves KiCad-9 projects; **file-format version may bump on GUI save** (see CHANGELOG). Path: `C:\Users\aswin\AppData\Local\Programs\KiCad\10.0\bin\kicad-cli.exe` |
| ESP-IDF | `idf.py --version` (via IDF Python env) | **ESP-IDF v4.4.7-dirty** | `-dirty` = local edit to `tools/tools.json` (dropped 2 unused tool entries). Original backed up to `skill/tools.json.bak` |
| IDF target | `idf.py set-target esp32s2` | exit 0 | Managed components `espressif__esp-now`, `espressif__cmake_utilities` already vendored — no download |
| Firmware build | `idf.py build` (esp32s2) | **exit 0 — "Project build complete"** | `ESPDrone.bin` = 814,784 B (0xc6ec0), 22% app partition free |
| S2 toolchain | `xtensa-esp32s2-elf-gcc` | present | `C:\Espressif\tools\xtensa-esp32s2-elf\esp-2021r2-patch5-8.4.0\...\bin` |
| Schematic parser | `kiutils` | import OK | **Lossless-enough for `.kicad_sch` (ERC preserved) but CORRUPTS `.kicad_pcb`** → not used on board |
| Schematic parser | `kicad-skip` | import OK | `skip.PCB.read()` throws on this board → not used on board |
| Authoring method used | balanced depth-1 S-expression block deletion (`skill/toytools/edit_sch.py`) | — | Structure-preserving; validated by `kicad-cli` ERC + netlist export |

## How to re-activate ESP-IDF (it is not on global PATH)
```powershell
$env:IDF_PATH="C:\esp\v4.4.7\esp-idf"
$env:IDF_TOOLS_PATH="C:\Espressif"      # EIM placed tools here, NOT ~/.espressif
& "$env:IDF_PATH\export.ps1"            # run from a FRESH shell so bare `python` isn't the IDF venv
idf.py --version
```
NOTE: after `export.ps1`, bare `python` resolves to the IDF venv (no `nodriver`); use the full
system-Python path for the robu crawler.
