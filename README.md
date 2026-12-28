# Black Acre

**[▶ Play it in your browser](https://iamknow0ne.github.io/blackacre/)** · computer or phone (landscape) · keyboard, gamepad or touch · English and French

[![Black Acre title screen](docs/img/title.jpg)](https://iamknow0ne.github.io/blackacre/)

A dark action Metroidvania. You are Crane, a marshal eleven years dead, collecting four debts for a voice on the pay phones.

The whole game was made by Claude, Anthropic's AI, from four written requests: code, characters, scenery, music and sound. [How it was made, with numbers](#how-it-was-made).

| | |
|---|---|
| ![A shotgun blast lights up a wet alley](docs/img/gutters.jpg) | ![Big Dolly in front of a pink neon sign](docs/img/dolly.jpg) |
| **The Gutters** | **Big Dolly** |
| ![The furnace gun sets enemies on fire](docs/img/slaughter.jpg) | ![The Sow King under a hanging lamp](docs/img/sow.jpg) |
| **Tusk & Sons**, the slaughterhouse | **The Sow King** |
| ![A scythe swing in front of the corn](docs/img/corn.jpg) | ![Old Nail throws a scythe over the cornfield](docs/img/nail.jpg) |
| **The cornfields** | **Old Nail** |
| ![A blue crypt lined with skulls](docs/img/crypt.jpg) | ![Mother Brine floats over a candlelit altar](docs/img/mother.jpg) |
| **Saint Orla's**, an optional drowned church | **Mother Brine** |
| ![The Long Harvest in the burning barn](docs/img/harvest.jpg) | ![Three scar cards on the death screen](docs/img/scars.jpg) |
| **The Long Harvest**, the last debt | **Dying**: pick one of three scars |

## Controls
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

On a phone the buttons are on screen. Every key and button can be changed in Settings, Controls, and the touch buttons can be moved and resized.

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
![Settings, graphics page](docs/img/settings.jpg)

Pause or title screen, **Settings**: graphics (four presets or effect by effect), sound, game, controls (keys, pad, touch buttons you can drag around). The **Debug** tab has god mode, invincibility, all weapons, all skills, flight, game speed, go to any room, fight any boss, and so on. Its switches never write to the save; the entries under "Character" do.

## After the credits
The save stays. Any pay phone offers **Old debts** (fight a beaten boss again, with your best time), and the title screen offers **New game +** (keep everything, harder county).

## How it was made
I wrote the requests and Claude did the rest: it designed the game, wrote the code, made the art and the music, and tested it all, working in a cloud workspace and on my Mac.

### The prompts
Four requests made the game. All times are from 27 December 2026.

| | What I asked for | What came back | Hands-on time* |
|---|---|---|---|
| 1 | A Metroidvania in the style of a screen recording I sent | The first playable game: five areas, four bosses, seven abilities, map, saves, score | 56 min |
| 2 | Better graphics and more weapons | Eight weapons, the arsenal wheel, reflections, shadows, heat haze | 15 min |
| 3 | Put it on GitHub, keep polishing and extending | Saint Orla's, Mother Brine, swimming, keepsakes, boss rematches, New game + | 27 min |
| 4 | Get stronger after each death, full settings, a debug menu with cheats | Scars and grudges, rebinding, the settings and debug screens | 18 min |
| | **Four prompts** | | **just under 2 hours** |

Two more prompts put it online and wrote this page.

The first image was painted at 13:58 and the last feature was pushed at 21:00, so about seven hours by the clock, with long breaks between requests.

<sub>* From the first file each round touched to its commit. Research and planning before that first file are not counted, so the real total is a little higher.</sub>

### The numbers

| In the game | |
|---|---|
| Rooms | 32, in 6 areas |
| Bosses and enemies | 5 bosses, 12 kinds of enemy |
| Weapons | 8 guns and explosives, 4 blades |
| Abilities, keepsakes, scars | 7, 12 and 12 |
| Character animation | 293 animations, 2,060 frames, each with its own lighting map |
| Scenery | 201 pieces, cut from 350 generated images |
| Sound | 13 pieces of music (13 minutes), 95 sound effects |
| Download | 48 MB |

| Code | Lines | Size |
|---|---|---|
| The game (JavaScript) | 1,327 | 360 KB |
| Characters (C++) | 1,512 | 272 KB |
| Music and sound (C++) | 493 | 101 KB |
| Scenery and build scripts (Python, shell) | 911 | 75 KB |
| Automated tests | 413 | 47 KB |

The lines are long, so the size says more than the count. There is no game engine and no library.

| Tests on the final version | |
|---|---|
| Speed | 60 frames a second; under 3.5 ms of work per frame at 1080p on an M4 Max |
| Rooms run by the automated player | 32 of 32, no errors |
| Boss fights won by the automated player | 23 of 25, five tries at each boss |

### The parts
- **Lighting.** Every sprite and wall carries a map of which way its surface faces, so a muzzle flash or a street lamp lights the pixel art in real time and walls cast shadows. This runs in WebGL2 at 270 pixels high, then scales up.
- **Characters.** Each one is a 3D body described by formulas in C++, animated, then baked down to pixel sprites.
- **Scenery and cards.** Painted by an image model (Anima, in ComfyUI) running on the Mac, then cut down to pixel art by scripts.
- **Music and effects.** Synthesised from code. There are no samples.
- **Testing.** A scripted player runs every room, checks that each ability opens what it should, and fights every boss.

### The folders
- `game/` the game itself, no build step. Rooms are in `src/rooms.js`, text in `src/text.js` and `src/strings.js`, settings and debug menu in `src/menu.js`.
- `bake/` characters, `audio/` music and effects, `env_work/` and `tools/gen.py` scenery.
- `test/` the automated player: `bot.py` (bosses), `soak.py` (every room), `pass.py` (abilities), `power.py` (settings, cheats, scars), `touch2.py` (touch and gamepad). `shots.mjs` stages the screenshots above in the running game.
- `mac/build.sh` builds a Mac app. `./play.sh` runs the game on your own computer.

Fonts: Jacquard 24 and Jersey (SIL Open Font License).
