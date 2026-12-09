# MILE NINE

> *Some customers never leave.*

A compact, 45–60 minute first-person psychological and supernatural survival horror game built in **Unreal Engine 5.3.2** (C++ & Blueprints). You work a single overnight shift (`11:00 PM – 5:00 AM`) at an isolated roadside gas station along closed Highway Route 9.

---

## Tech Stack & Target Specs

- **Engine**: Unreal Engine 5.3.2 (starting from First Person C++ Template)
- **IDE / Tools**: Visual Studio 2022, GitHub Desktop, Antigravity
- **Platform**: Windows PC (Single-player)
- **Primary Development Hardware**: Dell XPS 9510 — 32 GB RAM, **NVIDIA RTX 3050 Ti (4 GB VRAM)**
- **Performance Target**: Stable 1080p @ 30–60 FPS in packaged builds (Static/Baked lighting, no Lumen/VSM/Nanite requirements, 512–1024px prop textures, single-feed throttled CCTV SceneCapture2D).

---

## Repository Structure

```text
mile-nine/
├── .gitignore
├── .gitattributes
├── AGENTS.md                   # AI agent instructions, architecture & optimization guardrails
├── README.md
├── MileNine.uproject           # (Added after UE 5.3.2 C++ template initialization)
├── Config/                     # Engine, Input, Scalability & Project INI settings
├── Content/
│   ├── FirstPerson/            # Template baseline assets (kept isolated)
│   └── MileNine/               # All project-owned assets (Blueprints, Data, Maps, UI, Audio, etc.)
├── Docs/
│   ├── GameDesign/             # GDD summary & core mechanics specs
│   ├── TechnicalDesign/        # C++/BP architecture, optimization & AI workflow guides
│   ├── Narrative/              # Story outline, character encounters, endings logic
│   ├── LevelDesign/            # Station interior/exterior layout & environmental progression
│   ├── Production/             # 7-milestone roadmap & asset checklist
│   └── QA/                     # Playthrough verification & 4 GB VRAM profiling checklist
├── Source/
│   └── MileNine/
│       ├── Public/             # C++ headers organized by system domain
│       └── Private/            # C++ implementations organized by system domain
└── Tools/                      # Optional editor scripts & CSV source tables
```

---

## First-Time Unreal Engine 5.3.2 Setup

Because this Git repository was initialized before creating the Unreal project:

1. Open **Unreal Engine 5.3.2** Project Browser.
2. Choose **Games -> First Person**, select **C++**, set **Target Platform: Desktop**, **Quality Preset: Scalable** (recommended for 4 GB VRAM baseline), and create a project named **`MileNine`** in a temporary folder (e.g., `C:\Temp\MileNine_Init\`) so UE does not nest or reject an existing folder.
3. Close Unreal Editor and Visual Studio, then copy `Config/`, `Content/`, `Source/`, and `MileNine.uproject` from the temporary project into `mile-nine/`.
4. Delete the temporary folder, right-click `MileNine.uproject`, and click **Generate Visual Studio project files**.
5. Open `MileNine.sln` in Visual Studio 2022 (`Development Editor | Win64`), build once, and verify the editor opens cleanly.
6. Verify with `git status` that `Binaries/`, `Intermediate/`, `Saved/`, `DerivedDataCache/`, `.vs/`, and `*.sln` are ignored before committing the initial UE template setup.

---

## Naming Conventions

- **C++**: `A` (Actor), `U` (UObject/Component/Subsystem), `F` (Struct), `E` (Enum), `I` (Interface), `T` (Template)
- **Assets**: `BP_`, `BPC_`, `BPI_`, `WBP_`, `ABP_`, `AM_`, `M_`, `MI_`, `T_`, `RT_`, `SM_`, `SK_`, `SFX_`, `SC_`, `MS_`, `DT_`, `DA_`, `IA_`, `IMC_`, `L_`, `LS_`, `NS_`

---

## Git Workflow

1. Start from an up-to-date `main` branch.
2. Create a focused feature branch (`feat/...`, `fix/...`, `docs/...`, `chore/...`).
3. Make one cohesive change and compile/test in Unreal Engine 5.3.2.
4. Commit via GitHub Desktop using Conventional Commits:
   - `feat(interaction): add reusable interaction component`
   - `feat(doors): implement lockable entrance door`
   - `fix(interaction): prevent line trace through walls`
   - `docs(design): update customer encounter timeline`
5. Push, review the diff, and merge into `main`.

---

## Documentation Index

- [GDD Overview](Docs/GameDesign/GDD_Overview.md)
- [Technical Architecture & 4 GB VRAM Optimization](Docs/TechnicalDesign/Architecture_And_Optimization.md)
- [Characters, Encounters & Endings](Docs/Narrative/Characters_And_Encounters.md)
- [Station Level Layout](Docs/LevelDesign/Station_Layout.md)
- [Production Roadmap & Asset Checklist](Docs/Production/Roadmap_And_Assets.md)
- [QA & Profiling Plan](Docs/QA/Verification_And_Profiling.md)
