# Resonance
My entry for the CHgame Crystal Jam

# Checklist
# Resonance Development Checklist

## Phase 1 — Project foundation
- [x] Create the Resonance project and Git repository
- [x] Initialize native-resolution 4BPP graphics
- [x] Define board, tile and HUD dimensions
- [x] Create the 16-colour palette
- [x] Create five temporary crystal sprites
- [x] Draw the empty checkerboard playfield
- [x] Render a predefined arrangement of crystals
- [x] Create a temporary title screen
- [x] Set RNG when player presses a button

## Phase 2 — Falling-block engine
- [x] Create the 8×8 board array
- [X] Implement random two-crystal pieces
- [X] Spawn pieces in the centre column
- [X] Implement left and right movement
- [X] Implement swapping
- [x] Implement fast drop
- [X] Implement soft drop
- [X] Implement collision detection
- [X] Lock landed crystals into the board
- [X] Make it so soft/fast drop cannot be spammed
- [X] Apply individual crystal gravity
- [X] Implement game over when spawning is blocked
- [X] Implement next crystal pair

## Phase 3 — Resonance mechanic
- [X] Implement the shuffled beam colour bag
- [X] Draw the sweeping resonance beam
- [X] Advance the beam across the playfield
- [ ] Power matching crystals touched by the beam
- [ ] Detect two powered crystals aligned horizontally
- [ ] Detect two powered crystals aligned vertically
- [ ] Mark endpoints and intervening crystals for destruction
- [ ] Destroy all marked crystals simultaneously
- [ ] Apply gravity after destruction
- [ ] Handle subsequent resonance reactions
- [ ] Remove remaining charges after each sweep

## Phase 4 — Complete gameplay
- [ ] Implement score calculation
- [ ] Reward longer resonance connections
- [ ] Implement consecutive-sweep combo multiplier
- [ ] Implement gradually increasing falling speed
- [ ] Display score along the top
- [ ] Display the next falling piece
- [ ] Display the next two beam colours
- [ ] Display the current combo multiplier
- [ ] Implement restarting after game over

## Phase 5 — Graphics and animation
- [ ] Finalize all five crystal sprites
- [ ] Add two-shade crystal shading and selective dithering
- [ ] Finalize the HUD font
- [ ] Implement expanding circles from radius 7 to 12
- [ ] Implement one-pixel crystal shaking
- [ ] Draw energy connections between resonating crystals
- [ ] Implement crystal shattering particles or flashing
- [ ] Animate crystals falling into cleared spaces
- [ ] Polish the beam appearance
- [ ] Finalize HUD decorations

## Phase 6 — Sound
- [ ] Add movement and swapping sounds
- [ ] Add crystal landing sound
- [ ] Add crystal powering sound
- [ ] Add resonance connection sound
- [ ] Add crystal shattering sound
- [ ] Increase sound pitch with combo multiplier
- [ ] Add sound on/off option

## Phase 7 — Presentation
- [ ] Create the Resonance title screen
- [ ] Create a concise how-to-play screen
- [ ] Create the pause screen
- [ ] Create the game-over screen
- [ ] Implement persistent high scores
- [ ] Add credits

## Phase 8 — Playtesting and submission
- [ ] Balance resonance beam speed
- [ ] Balance falling speed
- [ ] Test overlapping horizontal and vertical resonance
- [ ] Test gravity and collision edge cases
- [ ] Test palette and HUD readability at physical display size
- [ ] Measure CPU usage
- [ ] Fix remaining bugs
- [ ] Record gameplay footage
- [ ] Prepare the game jam submission