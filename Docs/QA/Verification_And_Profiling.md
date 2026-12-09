# QA, Playthrough Verification & 4 GB VRAM Profiling Plan

## 1. Definition of Done (GDD Section 16)
The game is complete only when all criteria pass **in a packaged Windows build** (not solely in Editor PIE):
1. Complete 45–60 minute shift plays end-to-end.
2. All required store duties (checkout, coffee prep, restocking) function cleanly.
3. All major customer encounters (`Stage 1`–`Stage 6`) trigger and resolve cleanly.
4. CCTV monitor switches all 4 feeds and triggers scripted anomalies cleanly.
5. Evidence documents can be inspected and reliably unlock tracking flags.
6. Final Customer encounter handles both evidence-complete and incomplete paths cleanly.
7. Both **Ending A (The Escape)** and **Ending B (The New Employee)** are reachable and verified.
8. Zero soft-locks or progression-blocking bugs (e.g., locked out of generator, stuck in inspection/hiding state, broken interaction prompts).
9. Performance holds target **1080p @ 30–60 FPS** on Dell XPS 9510 (`RTX 3050 Ti 4 GB VRAM`, `32 GB RAM`).
10. Audio mixing, lighting mood, and minimal UI feel cohesive and readable.

## 2. Per-Feature Pre-Merge Checklist (Every Branch -> `main`)
- [ ] C++ compiles cleanly in Visual Studio 2022 (`Development Editor | Win64`) with zero new warnings/errors.
- [ ] Tested in Unreal Editor PIE (full interaction path + edge cases like double-interacting or walking away mid-interaction).
- [ ] No new `Event Tick` / C++ `Tick()` added without strict justification.
- [ ] No oversized textures (>1024px) or unrequested dynamic shadow lights introduced.
- [ ] `git status` confirms no `.uasset` corruption, stray temp files, or `Intermediate/`/`Saved/` leaks.

## 3. RTX 3050 Ti (4 GB VRAM) Profiling Protocol
Run these checks at Milestones 2, 4, 6, and 7 on a **Standalone / Packaged Shipping or Development build** at `1920x1080`:
- `stat fps` & `stat unit`: Verify Frame, Game, Draw, and GPU times stay under **16.6 ms** (60 FPS target) or well under **33.3 ms** (30 FPS minimum floor), especially when CCTV is active or looking across the full store toward the exterior.
- `stat gpu`: Identify expensive shadow passes, translucent glass/rain passes, or post-process overhead.
- `stat streaming` / `stat memory`: Confirm texture streaming pool stays comfortably inside budget without `Texture Streaming Pool Over Budget` warnings or VRAM spillover to system RAM.
- **Stress test worst-case scenes**:
  1. Looking through storefront glass at parking lot + fuel pumps + headlights + rain.
  2. Opening the CCTV monitor in Manager's Office while lights flicker.
  3. Power-outage sequence walking behind the building to the generator.
