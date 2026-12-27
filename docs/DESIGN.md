# BLACK ACRE - design contract (working title)
Original dark action Metroidvania. Browser game (WebGL2, no framework), plays on phone (touch), keyboard, gamepad; later wrapped for Mac.
Reference look: gritty, near-black sets, one coloured light source per scene, 1px rim-lit sprites, muzzle flashes that light the room, full red hit-flash, white crescent slashes, ground lip bright then falling to black, black foreground silhouettes, fog, god rays, gore. Everything must be ORIGINAL: no characters, names or logos from any existing game/film/brand.

Internal resolution: 270 px tall, 480-600 wide, nearest upscaled. Tile 16 px. Hero ~52 px tall (+hat).

## Story
Crane, a marshal eleven years dead, wakes on a city rooftop with the wrong voice on a pay phone in his ear: the Operator. The Congregation of the Long Harvest planted something under Black Acre and it is feeding on the county. Four debts to collect, and he gets his name back. Pay phones are the save points.

## Zones
1 gut  THE GUTTERS    - city alleys, rooftops, loading docks. Night, rain/steam. Teal lamp + red sodium + magenta window accents.
2 sla  TUSK & SONS    - slaughterhouse. Hooks, carcasses, vats, conveyor, slatted orange light, cold steel, wet red.
3 corn BLACK ACRE     - fog-grey dusk cornfields, crosses, dead giant tree, barn. Desaturated grey/ochre/olive.
4 cel  THE ROOT CELLAR- mine/caves under the field, roots, ribs, stalagmites, sickly green glow; ends in the burning barn-pit arena (orange fire, scrap wood, bones).

## Cast (sprite ids, facing right, feet on the origin)
hero (done by lead).
Enemies: thug (burlap-sack mask, studded leather vest, crowbar) / gunner (rubber animal mask, long coat of fur, pistol) / hound (skinny mutt, muzzle strap)
 butcher (fat, bloody apron, welding goggles, throws cleavers) / hog (huge charging pig, harness, tusks)
 scarecrow (thin, sack head with stitched grin, straw, scythe; rises out of the corn) / crow (flying, glowing eye)
 rotter (swollen shambling corpse with green glowing boils, bursts) / spitter (root-bound torso on the ground/ceiling plant, spits green)
Bosses: dolly "BIG DOLLY" (gutters: enormous woman-shaped bouncer in cracked porcelain doll mask, tutu of chains, sledgehammer, ~95 px tall)
 sowking "THE SOW KING" (slaughterhouse: giant butcher wearing a sow's head and crown of hooks, chain-hook arm, ~110 px)
 oldnail "OLD NAIL" (cornfield: 120 px gaunt scarecrow-preacher, wide straw hat, ragged black robe, two scythes, crow familiars)
 harvest "THE LONG HARVEST" (final: ~150 px hunched antlered giant of muscle, roots and bone, chained by the neck to a stone, green-lit chest cavity)
NPC: penny (Mr. Penny, hunched merchant with a birdcage lantern and a heap of keys)

## Abilities/weapons in order
machete combo + revolver (start) -> DASH/slide (Big Dolly) -> SHOTGUN (slaughterhouse; breaks cracked walls, blast downwards = recoil jump) -> MEATHOOK grapple (Sow King) -> SPURS wall-climb (cornfield) -> CROW STEP double jump (Old Nail) -> ROT GUN (cellar; melts root barriers) -> The Long Harvest.

## Sprite format (bake/sdf.hpp writeSheet)
assets/spr/<id>.png (albedo) + <id>_n.png (normal rgb: x right, y up, z out; alpha = 1-emission/2) + <id>.json {w,h,anims:{name:{fps,loop,f:[[x,y,w,h,ox,oy]..]}}}; ox,oy = top-left offset from ground origin.

## Environment format
assets/env/<zone>_<name>.png (+ _n.png normals when lit in play plane) and assets/env/manifest.json {name:{w,h,layer,parallax,tile:"x"|"xy"|null,emit?:bool,anchor?:"floor"|"ceil"|"wall"}}
