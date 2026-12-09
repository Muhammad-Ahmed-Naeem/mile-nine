# MILE NINE — Game Design Overview (GDD v1.0 Reference)

> **Note**: Place the approved PDF (`MILE_NINE_GDD_v1.0.pdf`) in this directory (`Docs/GameDesign/`) if you want the binary source PDF tracked alongside these engineering summaries.

## 1. Identity & Core Vision
- **Title**: MILE NINE
- **Tagline**: *Some customers never leave.*
- **Genre**: First-Person Psychological / Supernatural Survival Horror
- **Target Playtime**: 45–60 minutes (one continuous overnight shift, `11:00 PM – 5:00 AM`)
- **Platform / Engine**: Windows PC, Unreal Engine 5.3.2
- **Art Style**: PS2-inspired semi-realistic 3D (low-to-medium poly, 512–1024px textures, imperfect fluorescent lighting, restrained film grain, believable human proportions — disturbing behavior over monster visuals)
- **Audio Direction**: Minimal music; environmental audio and deliberate silence carry tension (fluorescent hum, fridge hum, rain on glass, distant traffic/trees, electrical interference, footsteps, vehicle idling).

## 2. Five Design Pillars
1. **Ordinary life becoming disturbing**: Establish a believable convenience-store routine before disrupting it.
2. **Human behavior as horror**: Customers look human; unnatural repetition, timing, and dialogue create dread.
3. **Limited information**: Gradual discovery via CCTV, receipts, documents, and phone calls.
4. **Vulnerability**: No combat or weapons; survive via observation, hiding, locking doors, and managing lights/power.
5. **Compact but memorable storytelling**: Every prop, room, and encounter directly serves gameplay or narrative.

## 3. Shift Progression (6 Scripted Stages)
The in-game clock advances through scripted narrative stages rather than real-time simulation:
1. **Stage 1 – The Beginning (`11:00 PM`, ~7–9 min)**: Arrive, receive Dale's instructions & note, learn interactions, serve ordinary customers.
2. **Stage 2 – The Regular Customer (`12:00 AM`, ~7–9 min)**: Coffee prep, restocking, phone call, Thomas Reed's normal visit followed by his exact repeat visit & unusual receipt.
3. **Stage 3 – The Woman (`1:00 AM`, ~8–10 min)**: Sarah asks about the old highway and a family outside in an empty lot; CCTV footage contradicts her movement; newspaper clipping found in office.
4. **Stage 4 – The Driver (`2:00 AM`, ~8–10 min)**: Unplated vehicle arrives, headlights go out while engine idles, horn sounds, vehicle shifts closer; Dale warns not to open entrance; later power disturbance requires generator reset.
5. **Stage 5 – The Previous Employee (`3:00 AM`, ~8–10 min)**: Lights fail, investigate exterior generator (figure glimpsed), discover Eli Mercer's records & investigation note, Eli appears inside demanding the final transaction.
6. **Stage 6 – The Final Customer (`4:00–5:00 AM`, ~8–12 min)**: Final customer places accident-linked item on counter; register prints receipt dated years earlier with Eli's name; phone rings; CCTV shows someone behind the cashier; player's evidence and final choice trigger Ending A or Ending B.

## 4. Mandatory Gameplay Systems (GDD Section 5 & 12.1)
- **First-Person Player Controller**: Walk, run, look, interact, pick up/inspect objects, doors, hide (no jumping, no combat/weapons).
- **Reusable Interaction System**: Contextual HUD prompt + consistent `IInteractable` contract across doors, register, products, phone, CCTV, switches, generator, documents, receipts, and customers.
- **Store Operations**: Simple Checkout (receive item -> scanner -> register -> payment), Coffee Prep (cup -> machine -> brew -> serve), and lightweight Restocking.
- **Customer System**: Scripted sequence & state machine (`Approaching`, `Entering`, `Browsing`, `Interacting`, `Purchasing`, `Waiting`, `Leaving`, `Disturbing`, `Hostile`).
- **CCTV System**: Manager's office monitor switching 4 cameras (`Main Entrance`, `Parking Lot`, `Rear Entrance`, `Storage Room`) with pre-scripted anomalies.
- **Telephone System**: Scripted incoming calls from Dale and unknown callers with answer/ignore options.
- **Evidence Collection**: Simple tracker recording discovered receipts, newspaper clipping, employee records, photos, Eli's notes, and Dale's instructions.
- **Survival & Power**: Lock entrance, toggle lights, hide in storage room, gaze check (avoid looking directly at certain customers), and rear generator power restoration.

## 5. Strictly Excluded Scope (GDD Section 12.3)
Do **not** implement:
- Multiplayer, open-world forest exploration, combat/weapons, autonomous complex enemy AI, procedural horror generation, grid/full inventory management, crafting, multiple playable characters, multiple stations, five separate nights, extensive character customization, complex RPG dialogue trees, large cinematic cutscenes, or full retail management simulation.
