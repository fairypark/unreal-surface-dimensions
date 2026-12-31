# UE 5.9.0 release validation (0.1.2)

Date: 2026-12-31. Windows x64; Epic installed Unreal Engine 5.9.0, changelist and Editor BuildId 61469031. Visual Studio MSVC 14.44.35228; Windows SDK 10.0.26100.0.

## Build results

UAT BuildPlugin succeeded for UnrealEditor Development, UnrealGame Development and UnrealGame Shipping, targeting Win64. A fresh disposable project loaded the packaged plugin with both Editor modules, without a version incompatibility prompt. The plugin was explicitly enabled and registered the Prototyping placement category.

Native automation (NullRHI, unattended): 4 passed, 0 failed, 0 warnings, 0 not run.

| Test | Result |
| --- | --- |
| SurfaceDimensions.Editor.PrototypingCategory | Pass |
| SurfaceDimensions.Formatting | Pass |
| SurfaceDimensions.ScaleRotationAndSurfacePlacement | Pass |
| SurfaceDimensions.VisibilityAndDegenerateInputs | Pass |

The runtime and Editor C++ sources and original grid material are unchanged from 0.1.1. The before/after images are historical captures from UE 5.8.3, not new UE 5.9 GPU captures.

## Scope

This validates compilation and automation in a clean project, not every engine, OS, game package, or rendering configuration. Full cooked game execution, visual rendering on UE 5.9, and long-running performance were not retested. No Epic engine binaries, external textures, third-party Fab assets, host projects, logs or debug PDB files are included in release archives. Only the plugin source, authored material and screenshots, and plugin-specific UAT build products are included. Existing project copies and historical ZIPs were preserved. Source is the portable fallback when Engine BuildId differs.
