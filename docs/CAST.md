# CAST - sprite reference
Sheets in game/assets/spr: <id>.png, <id>_n.png, <id>.json. Facing right, origin = feet on ground (y down in the numbers below: negative = up).
Rebuild: `cd bake && ./mkc.sh grunts|beasts|bosses|bosses2|items [id] [anim]` -> bake/outc, then copy to game/assets/spr. (Tables: grunts = thug gunner butcher scarecrow rotter penny; beasts = hound hog crow spitter; bosses = dolly sowking; bosses2 = oldnail harvest.)
Frame indices are 0-based. "body" is a suggested hurtbox w x h, without weapon.

| id | body | anims (frames) | hit / release frames |
|---|---|---|---|
| thug | 18x50 | idle8 walk10 run10 alert5 attack9 attack2 8 hurt3 die11 | attack: 5-6 (reach +34); attack2: 4-5 (reach +33) |
| gunner | 18x46 (+12 ears) | idle8 walk10 aim6 shoot5 hurt3 die11 | shoot: fire on 0 (recoil first), muzzle (+20,-39). aim's last frame is the hold pose |
| hound | 34x24 | idle8 run8 leap7 bite7 hurt3 die9 | bite: 4 (reach +31); leap: wind-up 0-2, airborne/bite 3-6, hold 6 |
| butcher | 24x49 | idle8 walk10 chop9 throw9 hurt3 die11 | chop: 5-6 (reach +35); throw: spawn cleaver on 5 at (+21,-36) |
| hog | 56x38 | idle8 walk10 windup8 charge8(loop) stun8(loop) hurt3 die10 | charge: always; tusks ~(+35,-14) |
| scarecrow | 18x56 | hidden4 rise9 idle8 walk10 slash9 hurt3 die11 | slash: 5-6 (reach +39); rise: can hit on 3-4 |
| crow | 20x12, origin = body centre | fly8 dive3 perch8 hurt2 die6(loop tumble) | dive: always. perch: origin is on the branch/ground line |
| rotter | 20x42 | idle8 walk10 swell8 hurt3 die10 | burst when swell ends (7) |
| spitter | 20x36 (roots 36 wide) | idle10 spit9 hurt3 die10 | spit: 5, mouth (+11,-25). Flip vertically for the ceiling |
| dolly | 40x92 | intro12 idle8 walk10 swing11 slam12 jump5 fall3 land7 charge8 hurt3 stagger10 die14 | swing: 6-7 (reach +70); slam: 7 (reach +78, ground shock); land: 0; charge: always; jump leaves the ground on 3 |
| sowking | 56x108 | intro14 idle8 walk10 hookthrow11 hookpull9 chop11 stomp10 charge8 hurt3 stagger10 die15 | hookthrow: release on 6, hand (+71,-61), last frame = hold while the hook is out; hookpull: yank 3-4, hook is back in hand from 6; chop: 6-7 (reach +92); stomp: 5 |
| oldnail | 40x115 (robe hovers ~8 px) | intro14 idle10 float8 slash12 dive7 throw11 summon12(loop) hurt3 stagger10 die15 | slash: 6-7 (reach +99); dive: wind-up 0-3, strike 4+, hold 6; throw: spawn scythe on 6 at (+56,-90) |
| harvest | 90x95 (+50 antlers) | intro12 idle8 walk8 swipe10 slam11 roar12 grab11 charge8 hurt3 stagger8 die14 | swipe: 5-6 (reach +87); slam: 6 (reach +100, ground shock); roar: core open 5-10 at (0,-91); grab: reach 6, clamp 7, lift 8-10 (held player ~(+80,-75)); stagger: core exposed at (+32,-31) |
| penny | 26x43 | idle10 talk10 | lantern light at (+23,-32) |

items (one sheet, origin = object centre unless noted):
coin6 vial4 shell1 heart8 revolver6 shotgun6 rotgun6 meathook6 spurs6 crowfeather6 dashboots6 cleaver8(spin) scythe8(spin, ~46 px) key6 ring6 lantern6 bighook1 (Sow King's thrown hook, points right, chain attaches at (-14,0)).
phone1 / phone_ring6: 34x63 booth, origin on the ground, light at (+2,-38).

Notes
- hidden, rise and all boss ground poses are clipped at the ground line. Other sprites may show 1-8 px of the front foot below the origin (3/4 view), as the hero does.
- In hookthrow/hookpull the hand hook is hidden while the engine should draw bighook + chain.
- In oldnail throw the near scythe disappears on 6; cut back to idle/float when the thrown scythe returns.
- Weapons land beside the body in humanoid die anims (baked in the sheet).
- hurt anims are short flinches; bosses have them too but are meant to be used only on big hits.
