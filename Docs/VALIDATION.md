# Validation and provenance

Date: 2026-10-21. Local beta 0.1.0.

Version 0.1.1 retains the measurement implementation validated below and adds an Editor-only Prototyping placement category. The versioned release verification records the category registration test and the new archive installation separately.

## Verified scope

- Epic installed UE 5.8.3, CL 58210709, Windows x64.
- UAT BuildPlugin: UnrealEditor Development, UnrealGame Development and UnrealGame Shipping succeeded.
- Native automation: formatting; scale/rotation/surface placement; visibility/degenerate inputs. Three tests passed, zero failed. Tests cover nonuniform and negative scale, face alignment, surface offset, text fitting, units and hidden-in-game defaults.
- Real D3D12 offscreen Editor rendering: fixed-camera before/after, 2 M becomes 3 M after actor Z scale changes from 1 to 1.5. These are direct rendered screenshots without image editing.
- Saved 3 M scene reopened successfully. Duplication produced six labels at the translated surface positions and retained 3 M. A freshly spawned actor loaded the included default material.
- The host fixture and screenshots opt into game-visible labels; the normal plugin default hides them during play.

## Limits of the evidence

This is local plugin validation, not a Fab certification or a full game release test. A cooked/staged standalone game, interactive Undo/Redo, long sessions, Blueprint subclass inheritance, arbitrary third-party fonts/meshes and other engines/platforms were not tested. The local release report records the separate archive extraction/install test.

The duplication test must run in an initialized Editor session. Calling EditorActorSubsystem.duplicate_actor from a Python commandlet crashed the test harness inside UnrealEd; the initialized Editor run passed. Earlier fixture initialization, script path parsing and capture scheduling failures were repaired and retained only in local evidence.

## Asset provenance and license

The C++ source and M_SurfaceDimensionsGrid material were authored for this plugin and are MIT licensed. The material uses only mathematical material nodes and scalar/vector parameters, with no imported textures. No Fab products are included.

The plugin references /Engine/BasicShapes/Cube and Unreal's default Text Render font and material by path. These engine assets remain subject to Epic's terms and are not copied into this distribution. The preview images show only the authored grid and the engine primitive.

Binary archives include standard UAT output needed by the plugin. Debug symbols, test host projects, generated project configuration, private logs and caches are excluded. Secret checks inspect the exact candidate paths and high-confidence credential signatures before archiving.
