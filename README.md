![Flame Story · CoopChaos](docs/cover.png)

<div align="center">

<a href="https://github.com/k4d3in0sl4v/FlameStory-COOP">COOP</a> &nbsp; / &nbsp; <a href="https://github.com/k4d3in0sl4v/FlameStory-CoopHub">CoopHub</a> &nbsp; / &nbsp; <a href="https://github.com/k4d3in0sl4v/FlameStory-CoopSave">CoopSave</a> &nbsp; / &nbsp; <b>CoopChaos</b>

</div>

# Flame Story · CoopChaos

Run synchronized chaos effects in co-op. The host selects the effects and sets the interval. Guests receive events through SA:COOP.

**[Download all four mods](https://github.com/k4d3in0sl4v/FlameStory-COOP/raw/refs/heads/main/downloads/FlameStory-Suite-0.3.zip)** &nbsp; · &nbsp; [CoopChaos only](https://github.com/k4d3in0sl4v/FlameStory-CoopChaos/raw/refs/heads/main/downloads/FlameStory-CoopChaos.zip) &nbsp; · &nbsp; [Checksums](downloads/SHA256SUMS.txt)

> **Compatibility** · Windows x86 · Flame Story 1.7 · SA:COOP 0.3.5 · Protocol 67

## Installation

For a first installation, choose **Download all four mods**. Use the individual ZIP to update this component. The menu requires MoonLoader with Lua 5.1 and all three modules installed together — CoopHub, CoopSave and CoopChaos.

Close the game, back up the files you’ll replace and extract the ZIP into the folder containing `gta-sa.exe` on every PC.

## Running a chaos session

1. Connect everyone to the server. Open the Chaos tab in **CoopHub** or press **F10** with the default controls.
2. On the host PC, choose the effects and interval, then start the session.
3. If effects differ between players, check that everyone has the same library version. Look for `channel 249 registered` in `CoopChaos/status.log`.

[Effect catalog in Ukrainian](install/CoopChaos/Effects-UA.tsv) · [Effect implementation](src/effects.h)

---

[Game files](install/) · [Source code](src/) · [Original release archive](archive/)
