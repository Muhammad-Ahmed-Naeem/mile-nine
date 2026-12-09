# Production Roadmap & Asset Checklist

## 1. Seven Production Milestones (GDD Section 15)

| Milestone | Core Deliverables | Exit Gate |
| :--- | :--- | :--- |
| **1. Pre-production** | Approved GDD, story outline, encounter list, store layout, asset checklist, C++/BP technical architecture, repo & optimization setup. | Story, core systems, and scope locked to begin implementation. |
| **2. Greybox Prototype** | Basic store layout (`L_Greybox`), grounded FP controller, `IInteractable` + `UInteractionComponent`, basic doors, baseline lighting, initial ambient audio. | Player moves through greyboxed station and interacts with basic objects. |
| **3. Functional Store** | Checkout loop, products, coffee machine, basic customer entry/exit, telephone, baseline customer dialogue. | Short ordinary store shift plays cleanly without horror events. |
| **4. Horror Prototype** | 4-camera CCTV system (optimized single-feed capture), customer anomalies, horror event subsystem, hiding spot, door locking, power failure + rear generator. | Short playable horror sequence runs end-to-end. |
| **5. Full Narrative Implementation** | All 5–7 customer encounters, all evidence clues, Eli Mercer sequence, Final Customer climax, Ending A & Ending B, full stage progression. | Full 45–60 min experience playable from opening to both endings. |
| **6. Art & Audio Polish** | Final PS2-inspired environment/character meshes, animations, baked lighting, full ambient/horror audio layers, minimal UI polish, 4 GB VRAM optimization pass. | Visual identity complete and all systems integrated. |
| **7. Testing & Release Prep** | Full playthrough QA, bug fixes, RTX 3050 Ti 4 GB performance verification, ending verification, packaged Win64 release build. | Reliably completable in packaged build with zero progression blockers. |

## 2. Reusable Asset Checklist (GDD Section 13 & 10)
*Principle: Reuse character rigs, clothing materials, shelves, and prop variants wherever possible; keep textures 512–1024px.*

### Environment Assets (`Section 13.1`)
- [ ] Gas station exterior structure & canopy
- [ ] Convenience store interior shell (walls, floor tiles, ceiling grid, glass storefront)
- [ ] Product shelves & storage room racks
- [ ] Refrigerators (glass front)
- [ ] Cashier counter, cash register, scanner, coffee machine
- [ ] Office desk, CCTV monitor unit, landline telephone
- [ ] Fuel pumps, exterior generator, dumpster, road signs / Route 9 markers
- [ ] Lockable doors & windows
- [ ] Low-poly pine trees / boundary vegetation & parking lot props

### Character Assets (`Section 13.2`)
- [ ] Dale Harris (Manager)
- [ ] 2–3 reusable ordinary customer models (swappable clothing/materials)
- [ ] Thomas Reed (Recurring customer — brown jacket)
- [ ] Sarah (Primary supernatural customer)
- [ ] Eli Mercer (Previous employee — identical uniform to protagonist)
- [ ] Final Customer / Driver silhouettes (can leverage shared base rigs/models with distinct outfits/lighting)

### Interactive Props (`Section 13.3`)
- [ ] Coffee cups & ingredients
- [ ] Store product packages (coffee, cigarettes, snacks/drinks)
- [ ] Printed receipts (including Eli Mercer dated receipt)
- [ ] Newspaper clipping (Route 9 accident), employee records, photographs, keys, handwritten notes
- [ ] Generator controls / fuse switch

### Audio Layers (`Section 10`)
- [ ] Ambient beds: store interior (fluorescent hum + fridges), parking lot, wind/trees, generator hum, electrical interference
- [ ] Horror cues: exterior footsteps, idling car without headlights, unexpected phone ring, door handle rattle, knocking on glass, lights popping off, storage room noises, unnatural breathing
- [ ] Minimal music stings for major transitions + restrained, natural customer voice lines (or subtle audio/subtitle pacing)
