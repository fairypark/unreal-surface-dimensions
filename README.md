# Surface Dimensions 0.1.2

Unreal Engine prototyping boxes with real measurements aligned to their faces. Place a block to see `2 M`; move, rotate or scale it and the values and placement update. These are surface-aligned Text Render components, not camera-facing billboards or screen overlays.

## Quick start

Download the ZIP from [GitHub Releases](https://github.com/fairypark/unreal-surface-dimensions/releases). The packaged Windows version has been tested in an isolated project. The repository itself contains source only.

1. Copy the ZIP's `SurfaceDimensions` folder into your project's `Plugins` folder. Back up an existing plugin with the same name before replacing it.
2. Enable **Surface Dimensions** in **Edit > Plugins** and restart. Use the Win64 ZIP only for UE 5.9.0 BuildId 61469031; for other builds use the source ZIP and compile with your own C++ toolchain.
3. Open **Place Actors > 프로토타이핑** (the requested Korean title for Prototyping) and drag **Surface Dimension Block** into the level. Search and `C++ Classes > SurfaceDimensions > SurfaceDimensionBlock` remain available.
4. Edit **Dimensions Cm** or use the actor scale gizmo (`R`). The default box is 100 x 100 x 200 cm with its pivot at bottom center.
5. **Longest Face Edge** prints the longer edge of each face. **Face Dimensions** prints width x height. **Block Height** prints the local Z dimension on all faces.

## Options

Meters, centimeters or feet; up to four fractional digits; color, maximum text height, face fill fraction, surface offset, side/top/bottom visibility. Text automatically fits each face and does not inherit stretching or mirroring from the actor.

Labels are hidden in games by default. Enable **Show Labels In Game** to include them. Enable **Update At Runtime** for animated resizing; otherwise runtime ticking is disabled. Editor construction/move/undo events and a fallback tick update the labels. Call **Refresh Dimensions** after changing options from scripts or Blueprints. The Block Mesh materials can be replaced. Custom fonts must be compatible offline Text Render fonts.

The included original dark grid is a texture-free procedural unlit material with a 20 cm world grid. Material instances expose `GridSizeCm`, `GridLineFraction`, `BaseColor` and `GridColor`.

![Actual UE capture after changing a 2 M block to 3 M](Docs/after.png)

The historical UE 5.8.3 [before](Docs/before.png) and [after](Docs/after.png) images use the same camera and real UE rendering. Only the left block's actor Z scale changes from 1 to 1.5. Labels are explicitly enabled in Game View for these captures.

## Scope and limitations

- Version 0.1 uses its own box actor, rather than attaching labels to arbitrary existing actors.
- Labels lie on the six local bounding faces. Curved/concave surface measurement and CAD-grade geometry analysis are outside scope. Replacing Block Mesh assumes a box-shaped mesh.
- Dimensions follow scaled mesh-local axes, not the world AABB. Rotation does not inflate them; Block Height is not a world-vertical height measurement.
- Occlusion works normally; labels do not show through other geometry. Very thin faces necessarily produce small text.
- Undo/redo, duplication, reload, geometric tests and rendered captures have separate validation entries.
- Release target: UE 5.9.0 (CL 61469031), Windows x64. The historical 0.1.1 release targeted UE 5.8.3. Other engine versions require their own rebuild and validation.
- This is an independent beta; it is not a Fab-certified product and does not claim all-platform support.

## Distribution

Original plugin source and the included grid material are MIT licensed. The engine cube and default Text Render font/material are referenced by path; no Epic assets or third-party Fab products are bundled. Host projects, caches, debug symbols and private logs are excluded from distribution ZIPs.

Levels containing this plugin's actors depend on the plugin. Replace or remove those actors and save the level before uninstalling the plugin.

See **README.ko.md** for the equivalent Korean guide.

See [historical validation and provenance](Docs/VALIDATION.md) and [UE 5.9 release validation](Docs/VALIDATION-UE5.9.md) for the tested scope. The source ZIP contains source and the original material; the Win64 ZIP also contains the Editor DLL and UAT precompiled game objects. Each archive includes a SHA-256 file inventory in MANIFEST.json.
