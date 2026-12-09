# Technical Architecture & Optimization Guide (UE 5.3.2)

## 1. C++ vs. Blueprints Hybrid Strategy
While GDD Section 9.1 notes that initial prototyping can be Blueprint-driven, this project uses a **C++ Core + Blueprint Configuration/Scripting** architecture so reusable systems stay clean, testable, and performant while narrative beats remain fast to iterate in the editor.

| Layer | Implemented In | Responsibilities |
| :--- | :--- | :--- |
| **Core Contracts & Subsystems** | C++ (`Source/MileNine/Public\|Private/`) | `IInteractable`, `UMileNineShiftSubsystem`, `UEvidenceSubsystem`, `UHorrorEventSubsystem`, enums (`EShiftStage`, `ECustomerState`), DataTable row structs (`FCustomerDialogueRow`, `FEvidenceRecordRow`). |
| **Reusable Gameplay Actors & Components** | C++ Base + BP Child | `AMileNineCharacter`, `UMileNineInteractionComponent`, `AInteractableBase`, `ADoorActor`, `AInspectableDocument`, `ACashRegister`, `ACoffeeMachine`, `ACCTVSystem`, `APowerSystem`, `ACustomerBase`. |
| **Asset Wiring, UI & Level Scripting** | Blueprints (`Content/MileNine/Blueprints/`) | `BP_*` subclasses assigning meshes/materials/SFX, `WBP_*` UMG widgets, `LS_*` Level Sequences, room light/door placement, scripted stage triggers. |
| **Tuning & Narrative Content** | DataTables / DataAssets (`Content/MileNine/Data/`) | Dialogue text, evidence metadata, product prices, stage timing/audio parameters. |

## 2. Planned C++ Module Layout (`Source/MileNine/`)
Once the UE 5.3.2 First Person C++ template is initialized, organize `Public/` and `Private/` into domain folders:
- `Core/`: `MileNineGameMode`, `MileNineGameInstance`, `MileNineShiftSubsystem`, `MileNineTypes`
- `Player/`: `MileNineCharacter`, `MileNinePlayerController`, `MileNineInteractionComponent`
- `Interaction/`: `Interactable` (Interface), `InteractableBase`, `DoorActor`, `InspectableDocument`
- `Store/`: `CashRegister`, `StoreProduct`, `CoffeeMachine`, `RestockPoint`
- `Customers/`: `CustomerBase`, `CustomerSequenceComponent`, `CustomerDirector`
- `Horror/`: `HorrorEventSubsystem`, `AnomalyTrigger`, `PowerSystem`, `HidingSpot`
- `Investigation/`: `CCTVSystem`, `TelephoneActor`, `EvidenceSubsystem`
- `UI/`: `MileNineHUD`, `MileNinePromptWidget` (optional C++ widget bases)

> Maps cleanly to GDD Section 9.2 logical entities (`BP_PlayerCharacter`, `BPI_Interactable`, `BP_ShiftManager`, `BP_CustomerBase`, `BP_CCTVSystem`, etc.) without creating redundant manager actors.

## 3. Dell XPS 9510 / RTX 3050 Ti (4 GB VRAM) Optimization Plan
UE 5.3 defaults enable high-end features (Lumen, Virtual Shadow Maps, Nanite, heavy TSR) that rapidly exhaust 4 GB VRAM on laptop GPUs. Configure `Config/DefaultEngine.ini` and `Config/DefaultScalability.ini` early:

### Rendering & Lighting Guardrails
1. **Disable Lumen as a baseline requirement**: Use **Static / Baked Lighting (CPU/GPU Lightmass)** for interior/exterior bounce, paired with minimal stationary/movable lights.
2. **Disable Virtual Shadow Maps (VSM)**: Use standard **Shadow Maps** (`r.Shadow.Virtual.Enable=0`). VSM shadow pools consume excessive VRAM on 4 GB cards. Limit shadow-casting movable lights to at most 1–3 active sources (e.g., vehicle headlights, key flicker/emergency light).
3. **Disable Nanite**: Low-to-medium poly PS2-inspired meshes do not benefit from Nanite overhead.
4. **Texture & VRAM Pool Management**:
   - Author prop textures at `512x512` to `1024x1024` (UI/key clue documents up to `1024px` where legibility requires).
   - Keep `r.Streaming.PoolSize` bounded (e.g., `1500`–`1800` MB) so UE does not fight Windows desktop apps for the 4 GB VRAM ceiling.
   - Share Master Materials (`M_`) with cheap Material Instances (`MI_`) rather than duplicating complex shaders.
5. **Anti-Aliasing & Post-Processing**:
   - Prefer **FXAA** or lightweight **TAA** over heavy Epic TSR presets for crisp retro edges and low frame cost.
   - Keep post-process film grain and supernatural screen distortion as lightweight material parameters toggled only when needed.
6. **Collision & Foliage**:
   - Use simple box/capsule collision primitives on shelves, props, and walls.
   - Keep forest boundary trees strictly low-poly / instanced (`HISMC`) with culled shadows and distance-culled fill.

### CCTV `SceneCapture2D` Optimization Contract
Four simultaneous real-time SceneCapture2D components will tank frame rate and VRAM. Enforce:
- **Only 1 camera captures at a time** (the currently selected feed; none capture when the player is away from the monitor, unless a specific scripted moment requires updating a preview).
- `bCaptureEveryFrame = false` and `bCaptureOnMovement = false`.
- Trigger `CaptureScene()` on a timer at **10–15 FPS** (adds authentic low-budget security camera feel while cutting GPU cost by 75–85%).
- Render Target resolution: **`512x512` or `640x360`** (`RT_CCTV_Feed`, single shared Render Target if viewing one feed at a time, using `PF_B8G8R8A8` / low-cost format without HDR bloom overhead).
- Disable expensive `ShowFlags` on the capture component: Motion Blur, SSR, Volumetric Fog, Ambient Occlusion, Eye Adaptation.

## 4. AI Agent & MCP Server Workflow
- **Direct Repo Workflow (Core)**: Antigravity writes/refactors C++ (`Source/`), config (`Config/`), DataTable CSVs (`Tools/Data/`), and documentation (`Docs/`), and compiles via UnrealBuildTool (`Development Editor | Win64`).
- **Asset Boundary**: Binary `.uasset` and `.umap` files are **never** edited directly by text tools; keep Blueprints thin so they extend C++ base classes.
- **Optional UE 5.3 MCP Bridge (Phase 2+)**: UE 5.3 predates Epic's built-in MCP plugin. Once the C++ template builds cleanly, we can optionally configure a local stdio MCP bridge in `~/.gemini/config/mcp_config.json` backed by UE 5.3's **Python Editor Script Plugin** or **Remote Control API** for automated greybox actor placement, texture/mesh size auditing, and static-lighting validation.
