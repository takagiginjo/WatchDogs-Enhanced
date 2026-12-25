# Watch Dogs Enhanced

## Introduction

Two separate PC enhancement paths for the original Watch Dogs and Watch Dogs: Legion; not interchangeable.

| Supported game | Graphics enhancements |
| --- | --- |
| [Watch Dogs (2014)](https://github.com/takagiginjo/WatchDogs-Enhanced/tree/experiment/wd1-classic-lens) | Native-style full-resolution and experimental vector blur, independent CA/defocus, bloom softness and Urban Decay grading; Windy City compatibility experiments. |
| [Watch Dogs: Legion](https://github.com/takagiginjo/WatchDogs-Enhanced/tree/experiment/legion-player-lens) | DX12 pre-HUD player-aware velocity blur experiments, lens effects and optional lighting controls; silhouette rejection and HUD stability need testing. |

Features vary by branch and build; successful compilation does not imply in-game validation. Experimental effects may need adjustment or fallback to native rendering.

## How to install

1. Back up your existing mod files and configuration. Close the game.
2. Download the package for your exact game and branch from [Releases](../../releases) or a successful [Actions build](../../actions). Extract the archive; do not install probe/debug artifacts.
3. Install [ReShade 6.8 with full add-on support](https://github.com/crosire/reshade/releases/tag/v6.8.0), where the selected package requires it. Only use add-ons where permitted (offline/single-player recommended).
4. Follow the game's package instructions for the exact directory. Remove previous versions of the same addon; preserve any required companion folders and DLLs. Only install the game-specific binary.
5. Launch and open the ReShade overlay (Home by default). Verify that the mod's panel appears before enabling effects.

An RTX GPU and a compatible separately obtained NVIDIA runtime are required for DLSS/DLAA, where offered; they are not requirements for standalone effects unless the selected build specifically says so.

Watch Dogs: extract the package's `bin/` contents to `Watch_Dogs/bin/`, keep native MB on, use Temporal SMAA and disable WDDLSS initially. Legion: install the title-specific DX12 ReShade addon alongside its executable; do not use the WD1 addon. Remove probe builds before normal play.

## Menus and sliders

Watch Dogs Enhanced overlay: original/vector motion, shutter, rejection, bloom, grading, defocus and CA where available. Legion's adaptive VMB experiments are a separate branch; report HUD or silhouette issues. Start with neutral lens settings and the lower sample preset where offered.

## Acknowledgements

Thanks to the Windy City and Watch Dogs community for compatibility context and to ReShade. This project uses its own supplied Disrupt capture work; it does not bundle Windy City or Living City.

Thanks to [crosire and the ReShade contributors](https://github.com/crosire/reshade) and the maintainers of the underlying SDKs. Custom rendering and testing by the Enhanced project, with AI-assisted development. All upstream credits and license notices remain applicable. Unofficial community mods.

