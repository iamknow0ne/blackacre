# Environment art (assets/env, assets/ui)

Sizes in px at 270 px screen height. `n` = has `<name>_n.png` (r=x right, g=y up, b=out, alpha = 1 - emission/2; some normals are 24-bit PNGs with no alpha = no emission). Albedo files are 8-bit palette PNGs with 1-bit alpha.
manifest.json: name -> {w,h,layer,parallax,tile,anchor,n,emit,lights:[[x,y,'#hex',radius]]} ; light x,y are in image pixels from top-left.

Notes
- Walls (512x288) of a zone share the same half-pipe/half-post on both edges, so any panel butts against any other. Floor line = panel bottom. For rooms taller than 288 use `<z>_wallfill` (tiles xy) above, or stack panels.
- corn_wall1/2/5 are outdoor alpha rows (floor-anchored, 768 wide, tile x) with sky/far/mid behind; corn_wall3/4 are opaque barn interiors.
- Foreground strips are tall: sink them so only the top ~45-60 px shows above the screen bottom. anchor 'ceil' ones hang from the top of the screen.
- Lips are 14 px tall; draw 2 px above the floor line (grass/moss blades overlap). Fade the fill to black over ~34 px below the lip.
- Destructible: <z>_barrel, <z>_crate. gut_phone = save point. cel_rootwall = rot-gun barrier. cel_chainstone = The Long Harvest's anchor. cel_face = wall panel with a face of roots (secret / pre-boss).
- sky/far/mid are unlit (draw as-is, scale brightness per room).
- Lighting that looked right in tests: ambient 0.16 (corn 0.4), lamp intensity 2.4-2.6, light height z about 34 px.

## THE GUTTERS (gut)

| name | size | layer | tile | anchor | n | lights |
|---|---|---|---|---|---|---|
| gut_sky | 640x270 | sky | x |  |  |  |
| gut_sky2 | 640x270 | sky | x |  |  |  |
| gut_far | 1024x236 | far | x | floor |  |  |
| gut_mid | 1024x222 | mid | x | floor |  |  |
| gut_mid2 | 1024x231 | mid | x | floor |  |  |
| gut_wall1 | 512x288 | wall | x |  | y | 6 |
| gut_wall2 | 512x288 | wall | x |  | y |  |
| gut_wall3 | 512x288 | wall | x |  | y | 6 |
| gut_wall4 | 512x288 | wall | x |  | y | 4 |
| gut_wall5 | 512x288 | wall | x |  | y |  |
| gut_wall6 | 512x288 | wall | x |  | y | 6 |
| gut_wall7 | 512x288 | wall | x |  | y | 6 |
| gut_wall8 | 512x288 | wall | x |  | y |  |
| gut_fill | 256x256 | fill | xy |  | y |  |
| gut_wallfill | 128x128 | fill | xy |  | y |  |
| gut_lip | 256x14 | lip | x | floor | y |  |
| gut_plat | 96x12 | plat | x | floor | y |  |
| gut_fg1 | 512x109 | fg | x | floor |  |  |
| gut_fg2 | 512x113 | fg | x | floor |  |  |
| gut_barrel | 18x29 | prop |  | floor | y |  |
| gut_barrier | 66x40 | prop |  | floor | y |  |
| gut_crate | 26x26 | prop |  | floor | y |  |
| gut_door | 38x72 | prop |  | floor | y |  |
| gut_dumpster | 66x71 | prop |  | floor | y |  |
| gut_fence | 170x68 | prop |  | floor | y |  |
| gut_firebarrel | 25x50 | prop |  | floor | y | 1 |
| gut_fireescape | 112x236 | prop |  | floor | y |  |
| gut_lamp | 39x150 | prop |  | floor | y | 1 |
| gut_neon | 33x58 | prop |  | wall | y | 1 |
| gut_neon2 | 51x46 | prop |  | wall | y | 1 |
| gut_phone | 35x84 | prop |  | floor | y | 1 |
| gut_shutter | 100x95 | prop |  | floor | y |  |
| gut_trash | 58x29 | prop |  | floor | y |  |
| gut_tyres | 34x28 | prop |  | floor | y |  |
| gut_van | 152x67 | prop |  | floor | y |  |
| gut_van2 | 146x69 | prop |  | floor | y |  |
| gut_vent | 62x76 | prop |  | floor | y |  |
| gut_walllamp | 13x30 | prop |  | wall | y | 1 |
| gut_watertower | 81x190 | prop |  | floor | y |  |

## TUSK & SONS (sla)

| name | size | layer | tile | anchor | n | lights |
|---|---|---|---|---|---|---|
| sla_sky | 640x267 | sky | x |  |  |  |
| sla_sky2 | 640x261 | sky | x |  |  |  |
| sla_far | 1024x287 | far | x | floor |  |  |
| sla_mid | 1024x236 | mid | x | floor |  |  |
| sla_wall1 | 512x288 | wall | x |  | y |  |
| sla_wall2 | 512x288 | wall | x |  | y | 6 |
| sla_wall3 | 512x288 | wall | x |  | y |  |
| sla_wall4 | 512x288 | wall | x |  | y |  |
| sla_wall5 | 512x288 | wall | x |  | y | 6 |
| sla_wall6 | 512x288 | wall | x |  | y |  |
| sla_fill | 256x256 | fill | xy |  | y |  |
| sla_fill2 | 256x256 | fill | xy |  | y |  |
| sla_wallfill | 256x256 | fill | xy |  | y |  |
| sla_lip | 256x14 | lip | x | floor | y |  |
| sla_plat | 96x12 | plat | x | floor | y |  |
| sla_fg1 | 512x176 | fg | x | ceil |  |  |
| sla_fg2 | 512x105 | fg | x | floor |  |  |
| sla_barrel | 22x30 | prop |  | floor | y |  |
| sla_cage | 70x43 | prop |  | floor | y |  |
| sla_carcass | 24x112 | prop |  | ceil | y |  |
| sla_carcass2 | 37x104 | prop |  | ceil | y |  |
| sla_chute | 29x140 | prop |  | ceil | y |  |
| sla_conveyor | 128x40 | prop |  | floor | y |  |
| sla_crate | 22x32 | prop |  | floor | y |  |
| sla_door | 39x78 | prop |  | floor | y |  |
| sla_grinder | 51x78 | prop |  | floor | y |  |
| sla_hook | 21x110 | prop |  | ceil | y |  |
| sla_lamp | 69x96 | prop |  | ceil | y | 1 |
| sla_meatpile | 52x17 | prop |  | floor | y |  |
| sla_pigs | 124x87 | prop |  | ceil | y |  |
| sla_saw | 50x84 | prop |  | floor | y |  |
| sla_table | 64x50 | prop |  | floor | y |  |
| sla_vat | 47x94 | prop |  | floor | y |  |

## BLACK ACRE (corn)

| name | size | layer | tile | anchor | n | lights |
|---|---|---|---|---|---|---|
| corn_sky | 640x270 | sky | x |  |  |  |
| corn_sky2 | 640x270 | sky | x |  |  |  |
| corn_far | 1024x139 | far | x | floor |  |  |
| corn_mid | 1024x184 | mid | x | floor |  |  |
| corn_wall1 | 768x126 | wall | x | floor | y |  |
| corn_wall2 | 768x103 | wall | x | floor | y |  |
| corn_wall3 | 512x288 | wall | x |  | y | 1 |
| corn_wall4 | 512x288 | wall | x |  | y |  |
| corn_wall5 | 768x109 | wall | x | floor | y |  |
| corn_fill | 256x256 | fill | xy |  | y |  |
| corn_wallfill | 128x128 | fill | xy |  | y |  |
| corn_lip | 256x14 | lip | x | floor | y |  |
| corn_plat | 96x12 | plat | x | floor | y |  |
| corn_fg1 | 512x186 | fg | x | floor |  |  |
| corn_fg2 | 640x129 | fg | x | floor |  |  |
| corn_barndoor | 91x118 | prop |  | floor | y |  |
| corn_barrel | 23x29 | prop |  | floor | y |  |
| corn_cart | 84x36 | prop |  | floor | y |  |
| corn_crate | 40x32 | prop |  | floor | y |  |
| corn_cross | 72x104 | prop |  | floor | y |  |
| corn_crowpost | 81x96 | prop |  | floor | y |  |
| corn_grave | 84x31 | prop |  | floor | y |  |
| corn_haybale | 54x36 | prop |  | floor | y |  |
| corn_lamp | 40x132 | prop |  | floor | y | 1 |
| corn_mailbox | 13x52 | prop |  | floor | y |  |
| corn_totem | 61x112 | prop |  | floor | y | 1 |
| corn_tractor | 78x75 | prop |  | floor | y |  |
| corn_tree | 247x250 | prop |  | floor | y |  |
| corn_well | 60x78 | prop |  | floor | y |  |
| corn_windmill | 115x236 | prop |  | floor | y |  |

## THE ROOT CELLAR (cel)

| name | size | layer | tile | anchor | n | lights |
|---|---|---|---|---|---|---|
| cel_sky | 640x270 | sky | x |  |  |  |
| cel_sky2 | 640x270 | sky | x |  |  |  |
| cel_far | 1024x247 | far | x | floor |  |  |
| cel_far2 | 1024x281 | far | x | floor |  |  |
| cel_mid | 1024x238 | mid | x | floor |  |  |
| cel_mid2 | 1024x188 | mid | x | floor |  |  |
| cel_face | 512x288 | wall | x |  | y |  |
| cel_wall1 | 512x288 | wall | x |  | y |  |
| cel_wall2 | 512x288 | wall | x |  | y |  |
| cel_wall3 | 512x288 | wall | x |  | y |  |
| cel_wall4 | 512x288 | wall | x |  | y | 6 |
| cel_wall5 | 512x288 | wall | x |  | y |  |
| cel_wall6 | 512x288 | wall | x |  | y |  |
| cel_fill | 256x256 | fill | xy |  | y |  |
| cel_fill2 | 256x256 | fill | xy |  | y |  |
| cel_wallfill | 256x256 | fill | xy |  | y |  |
| cel_lip | 256x14 | lip | x | floor | y |  |
| cel_plat | 96x12 | plat | x | floor | y |  |
| cel_fg1 | 512x134 | fg | x | floor |  |  |
| cel_fg2 | 512x161 | fg | x | ceil |  |  |
| cel_barrel | 23x29 | prop |  | floor | y |  |
| cel_boil | 17x42 | prop |  | floor | y | 1 |
| cel_bones | 66x27 | prop |  | floor | y |  |
| cel_brazier | 34x66 | prop |  | floor | y | 1 |
| cel_burningx | 89x96 | prop |  | floor | y | 1 |
| cel_chainstone | 92x56 | prop |  | floor | y |  |
| cel_crate | 40x24 | prop |  | floor | y |  |
| cel_fungus | 56x35 | prop |  | floor | y | 1 |
| cel_fungus2 | 25x46 | prop |  | floor | y | 1 |
| cel_lamp | 28x74 | prop |  | ceil | y | 1 |
| cel_minecart | 68x42 | prop |  | floor | y |  |
| cel_ribs | 132x118 | prop |  | floor | y |  |
| cel_roots | 49x124 | prop |  | ceil | y |  |
| cel_rootwall | 58x128 | prop |  | floor | y | 1 |
| cel_stalag | 70x76 | prop |  | floor | y |  |
| cel_support | 150x117 | prop |  | floor | y |  |
| cel_totem | 50x128 | prop |  | floor | y |  |

## ARENA (arena)

| name | size | layer | tile | anchor | n | lights |
|---|---|---|---|---|---|---|
| arena_wall1 | 512x288 | wall | x |  | y | 5 |
| arena_wall2 | 512x288 | wall | x |  | y | 6 |
| arena_wall3 | 512x288 | wall | x |  | y | 1 |

## UI (assets/ui)

- card_cel.png 256x108
- card_corn.png 256x108
- card_gut.png 256x108
- card_sla.png 256x108
- por_dolly.png 96x96
- por_harvest.png 96x96
- por_oldnail.png 96x96
- por_operator.png 96x96
- por_penny.png 96x96
- por_sowking.png 96x96
- title_bg.png 672x288
- title_bg2.png 672x288
