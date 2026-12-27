# Black Acre
A dark action Metroidvania. You are Crane, a marshal eleven years dead, collecting four debts for a voice on the pay phones.

**Play:** open `Black Acre.app`, or run `./play.sh` and open the printed address. It also runs in a phone browser (landscape, touch controls).

| | Keyboard | PlayStation pad |
|---|---|---|
| Move, aim | Arrows or WASD/ZQSD | Stick, d-pad |
| Jump | Space | ✕ |
| Blade | X or J | □ |
| Shoot | C or K | R2 |
| Dash | Shift or L | ○ or L1 |
| Hook | V, F or I | R1 |
| Switch gun (hold: whole arsenal) | E, Q or U | R3 |
| Switch blade | G or T | L3 |
| Flask | R | △ |
| Stand and aim | O | L2 |
| Map / pause | M / Esc | Share / Options |

Every key and button can be changed in Settings, Controls.

Up + blade launches, down + blade in the air plunges and bounces. The blade can bat bullets back.

## Arsenal
| Weapon | Where | What it does |
|---|---|---|
| Machete, revolver | from the start | |
| Rotgun, shotgun | abilities, open gates | |
| Sledge | Big Dolly | slow, cracks the ground |
| Cleavers | the Sow King | four fast cuts, fill ash quickly |
| Scythe | Old Nail | long reach, hits everyone, heals a little |
| Nailer, furnace | the slaughterhouse | rapid nails; short range fire |
| Rifle | the cornfields | goes through a whole line |
| Dynamite | the gutters | bounces, then a big blast |
| Party line | Mr. Penny, 140 teeth | lightning that jumps between bodies |

## Saint Orla's
An optional zone past the harvest barn: a cracked wall on the west side opens onto a drowned church. Deep water keeps you afloat until you find the diver's boots in the belfry; with them you can walk and swim under it. Mother Brine waits at the font.

## Keepsakes
Twelve small things that change how you play (pause menu, Keepsakes). Two can be worn at first; there are two more pockets to find. Hints for the missing ones are in the menu.

## Death makes you stronger
Every death adds a little damage and health for good, and deals three **scars** to choose one from: twelve permanent gains, most with five ranks. Whatever killed you becomes a **grudge**: you hit it 15% harder per death (up to 60%) until you kill it. It can be turned off in Settings, Game.

## Settings and debug
Pause or title screen, **Settings**: graphics (four presets or effect by effect), sound, game, controls (keys, pad, touch buttons you can drag around). The **Debug** tab has god mode, invincibility, all weapons, all skills, flight, game speed, go to any room, fight any boss, and so on. Its switches never write to the save; the entries under "Character" do.

## After the credits
The save stays. Any pay phone offers **Old debts** (fight a beaten boss again, with your best time), and the title screen offers **New game +** (keep everything, harder county).

## How it is made
- `game/` the game: plain JavaScript and WebGL2, no framework, no build step.
- `bake/` characters. Each one is a 3D body made of distance fields, animated in C++ and baked to pixel sprites with normal maps. `cd bake && ./mk.sh hero`.
- `art/`, `tools/gen.py` environments, painted locally with ComfyUI (Anima) and cut down to pixel art by the scripts in `env_work/`.
- `audio/` score and effects, synthesised from code.
- `test/` an automated player: `bot.py` (bosses), `soak.py` (every room), `pass.py` (ability gates), `power.py` (settings, cheats, scars), `touch2.py` (taps, button editor, gamepad).
- `mac/build.sh` rebuilds the Mac app.
- World data lives in `game/src/rooms.js`, text (English and French) in `game/src/text.js` and `strings.js`. Settings live in `opt.js`, their screens and the debug menu in `menu.js`, scars in `scars.js`.

Fonts: Jacquard 24 and Jersey (SIL Open Font License).
