# Station Level Layout & Environmental Progression

## 1. Level Scope (GDD Section 8)
- **Primary Level**: One compact, interconnected level (`L_MileNineStation`) combining interior and bounded exterior zones.
- **Boundary Rule**: Dense pine forests and closed Route 9 provide claustrophobic backdrop scenery; the player cannot wander freely into the forest.

## 2. Interior Zones (`Section 8.1`)
| Area | Key Props & Gameplay Elements |
| :--- | :--- |
| **Main Convenience Store** | Main customer floor, product shelves, glass-door refrigerators, entrance door (lockable), counter approach path. |
| **Cashier Counter** | Cash register (prints receipts), barcode scanner, payment interaction point, coffee machine + cup placement, small storage cabinets. |
| **Storage Room** | Product storage & shelving, restocking interaction points, **designated hiding location**. |
| **Manager's Office** | Desk, **Telephone**, **CCTV monitoring station** (4 camera feeds), employee records, historical evidence (Route 9 newspaper clipping). |
| **Employee Bathroom** | Compact environmental storytelling area + optional clue placement. |

## 3. Exterior Zones (`Section 8.2`)
- **Main Entrance**: Glass storefront, `OPEN` sign, lockable door, threshold where exterior threats knock/attempt entry.
- **Parking Lot**: Scripted vehicle arrival & repositioning markers (for The Driver / empty lot reveals).
- **Fuel Pumps**: Roadside gas station silhouettes & exterior lighting focal points.
- **Rear Generator & Dumpster**: Behind building; controlled exterior excursion when power fails in Stage 4/5.
- **Road Entrance**: Route 9 approach & True Ending escape path.

## 4. Scripted Environmental Progression (`Section 8.3`)
Tie environmental shifts directly to `UMileNineShiftSubsystem` stage transitions:
- Selected fluorescent lights flicker or fail permanently (reducing safe visibility and shifting shadow contrast).
- Parking lot empties as the night deepens.
- The unplated vehicle repositions across scripted beats.
- Telephone ringing frequency and unnerving silence gaps escalate.
- Ambient audio layers crossfade between normal interior hum and subtle electrical interference / exterior footsteps.
- Story props/clues appear in areas where they were not previously visible.
