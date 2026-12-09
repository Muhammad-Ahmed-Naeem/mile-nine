# MILE NINE - AI Agent Instructions

## Project Overview
MILE NINE is a single-player, first-person psychological and supernatural survival horror game built in **Unreal Engine 5.3.2** for **Windows PC**.
- **Scope**: Compact 45-60 minute experience across one continuous overnight shift (`11:00 PM - 5:00 AM`), divided into 6 scripted stages (`Stage 1` through `Stage 6`), 5-7 scripted customer/horror encounters, and 2 endings (`Ending A - The Escape`, `Ending B - The New Employee`).
- **Setting**: One isolated rural highway gas station (`Route 9`) with compact interior/exterior zones (main store, cashier counter, storage room, manager's office, bathroom, parking lot, fuel pumps, rear generator).
- **Art & Audio Style**: PS2-inspired semi-realistic 3D graphics, restrained film grain, minimal music, heavy reliance on environmental audio and unsettling human behavior.

## Target Hardware & Performance Constraints (CRITICAL)
- **Development & Baseline Hardware**: Dell XPS 9510, 32 GB RAM, **NVIDIA RTX 3050 Ti (4 GB VRAM)**, Windows PC.
- **Target**: Stable 1080p at 30-60 FPS in packaged builds, measured on target hardware (never assume editor frame rate equals packaged performance).
- **Mandatory Optimization Rules**:
  - **4 GB VRAM Ceiling**: Treat VRAM as the primary bottleneck. Avoid features that inflate shadow/GI/texture pools.
  - **Lighting**: Prefer **baked/static lighting** (Lightmass) + limited stationary lights. **Do NOT require Lumen** and **disable Virtual Shadow Maps (VSM)** in favor of standard Shadow Maps. Keep dynamic shadow-casting lights strictly minimal.
  - **Geometry**: **Disable Nanite** for low-to-medium poly PS2-inspired meshes. Use simple collision primitives wherever possible. Keep outdoor forest/vegetation strictly bounded and lightweight.
  - **Textures & Materials**: Author prop textures at `512-1024px`. Keep shader instruction counts lean; share master materials (`M_`) via Material Instances (`MI_`). Cap `r.Streaming.PoolSize` responsibly for 4 GB VRAM.
  - **CCTV Render Targets**: Never update all 4 SceneCapture2D feeds every frame. Capture **only the currently viewed camera**, set `bCaptureEveryFrame = false` and `bCaptureOnMovement = false`, drive captures from a low-frequency timer (e.g., 10-15 Hz), use low resolution (`512x512` or `640x360`), and disable expensive capture show-flags (motion blur, SSR, volumetric fog, AO).
  - **Level Architecture**: Use one primary compact level (`L_MileNineStation`); avoid unnecessary level streaming unless profiling proves a need.

## Technical Direction: C++ & Blueprint Hybrid
- **Engine & Tooling**: Unreal Engine 5.3.2, Visual Studio 2022, Git + GitHub Desktop, Antigravity.
- **Starting Base**: UE 5.3.2 First Person C++ Template (adapted to grounded horror movement: no jumping, no combat/weapons).
- **Architecture Split**:
  - **C++ (`Source/MileNine/`)**: Core reusable systems, interfaces, components, game/world subsystems, data structs/enums, player controller/character, interaction trace & component, shift stage/flag state machine, evidence tracking, customer base & state machine, CCTV capture throttling controller, power/door base actors.
  - **Blueprints (`Content/MileNine/Blueprints/`)**: Extending C++ base classes, assigning meshes/materials/animations/SFX, UMG widget layout (`WBP_`), Level Sequences (`LS_`), scripted encounter beats, and level wiring.
  - **Data (`Content/MileNine/Data/`)**: `DataTables` (`DT_`) and `DataAssets` (`DA_`) for dialogue lines, evidence items, customer encounter configs, and store products.

## Repository Layout (Industry Standard)
```text
mile-nine/
├── .gitignore
├── .gitattributes
├── AGENTS.md
├── README.md
├── MileNine.uproject
├── Config/
├── Docs/
│   ├── GameDesign/
│   ├── TechnicalDesign/
│   ├── Narrative/
│   ├── LevelDesign/
│   ├── Production/
│   └── QA/
├── Source/
│   └── MileNine/
│       ├── Public/   (Core, Player, Interaction, Store, Customers, Horror, Investigation, UI)
│       └── Private/  (mirrors Public/)
├── Content/
│   ├── FirstPerson/  (UE template assets kept isolated until replaced/removed)
│   └── MileNine/     (All project assets: Blueprints, Characters, Data, Environment, Audio, UI, Maps, VFX, Cinematics, Input)
└── Tools/            (Optional editor validation scripts and CSV data sources)
```
- Keep all original game assets inside `Content/MileNine/` so template or third-party packs never pollute project folders.

## Naming Conventions
### C++ Prefixes
| Prefix | Meaning | Example |
| :--- | :--- | :--- |
| `A` | Actor | `AInteractableBase`, `ADoorActor`, `ACustomerBase` |
| `U` | UObject / Component / Subsystem | `UMileNineInteractionComponent`, `UMileNineShiftSubsystem` |
| `F` | Struct | `FShiftEventData`, `FEvidenceItemRow` |
| `E` | Enum (`enum class ... : uint8`) | `EShiftStage`, `ECustomerState` |
| `I` | Interface | `IInteractable` |
| `T` | Template | `TArray`, `TObjectPtr` |

### Blueprint & Asset Prefixes
- `BP_` Blueprint Actor | `BPC_` Blueprint Actor Component | `BPI_` Blueprint Interface
- `WBP_` Widget Blueprint | `ABP_` Animation Blueprint | `AM_` Animation Montage
- `M_` Master Material | `MI_` Material Instance | `T_` Texture | `RT_` Render Target
- `SM_` Static Mesh | `SK_` Skeletal Mesh | `SFX_` Sound Effect | `SC_` / `MS_` Sound Cue / MetaSound
- `DT_` DataTable | `DA_` DataAsset | `IA_` Input Action | `IMC_` Input Mapping Context
- `L_` Level / Map | `LS_` Level Sequence | `NS_` Niagara System

## Development Rules
1. Read the relevant docs in `Docs/` (and GDD) before implementing features.
2. Inspect existing C++ classes, subsystems, and assets before creating new ones.
3. Reuse existing systems wherever possible (no duplicate managers or redundant components).
4. Do not modify unrelated files.
5. Do not change core project architecture without explicit user approval.
6. Do not introduce unnecessary third-party dependencies or plugins.
7. **Never** modify `.uasset` or `.umap` binary files directly outside Unreal Editor (or an approved editor tool/MCP bridge).
8. Never delete, rename, or overwrite project assets without explicit approval.
9. Preserve Unreal Engine naming and coding conventions (`Public/` headers, `Private/` implementations, `TObjectPtr` in UE5 headers).
10. Keep systems modular: communicate via interfaces (`IInteractable`) and subsystem delegates/events rather than hard-coded level actor references.

## C++ Rules
- Use Unreal reflection macros (`UCLASS`, `USTRUCT`, `UENUM`, `UPROPERTY`, `UFUNCTION`) properly so Blueprints can configure and extend C++ systems cleanly.
- Prefer Actor Components, Interfaces, and `UGameInstanceSubsystem` / `UWorldSubsystem` for decoupled state.
- Avoid `Tick()` wherever timers, events, overlaps, or delegates can drive behavior.
- Avoid hard-coded asset paths in C++ unless backed by `FSoftObjectPath` / `TSoftObjectPtr` / `DataAssets`.
- Keep functions small and single-purpose with shallow nesting; document non-obvious *why*.

## Blueprint Rules
- Blueprints should configure and extend C++ base classes, not duplicate core systems.
- Keep Event Graphs tidy (use collapsed graphs, functions, and comments); avoid dumping all game logic into Level Blueprint or one God Blueprint.
- Prefer event-driven logic over `Event Tick`.

## Git Workflow & Commits
- **Workflow**: Branch from `main` (`feat/<scope>`, `fix/<scope>`, `docs/<scope>`, `chore/<scope>`) -> make one focused change -> compile & test in UE5 -> commit via GitHub Desktop (or git) -> push -> review -> merge to `main`.
- **Commit Format** (Conventional Commits):
  - `feat(interaction): add reusable interaction component`
  - `fix(cctv): throttle scene capture updates to active feed`
  - `refactor(customers): move dialogue rows to data table`
  - `docs(tech): document 4gb vram rendering settings`
  - `chore(repo): configure unreal gitignore and folder layout`

## Agent Workflow & Verification
### Before Making Changes
1. Inspect relevant existing files.
2. Explain the proposed solution and list files to create/modify.
3. Identify dependencies, VRAM/performance impact, and risks.
4. Wait for approval before introducing major architectural changes.

### After Implementation
1. Summarize exact files changed and how the implementation works.
2. Provide concrete Unreal Editor steps (any Blueprint child classes, `Default*.ini` checks, or asset hookups needed).
3. Run UnrealBuildTool / build verification for C++ changes; never claim code compiles unless a build succeeded after the final edit.
4. Explicitly state anything not verified in Unreal Editor / PIE / packaged build.

## Scope Control (Strict GDD Guardrails)
Do not add or suggest out-of-scope features:
- **Excluded**: Multiplayer, open-world forest exploration, combat/weapons, autonomous enemy AI navigation systems, procedural horror generation, complex grid inventory, crafting, multiple playable characters, multiple stations, five separate nights, complex branching RPG dialogue trees, large cinematic cutscenes, full retail simulation.
- Every new mechanic must directly serve store simulation, investigation, survival, or narrative pacing within the 45-60 minute target.
