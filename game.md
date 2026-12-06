# Last Night: Player's Guide

Night falls on an old cemetery, and it does not end. Bats come first, then flying eyes, skeletons, spore-throwing mushrooms, summoners and a goblin warlord. Your hero fights on their own: you move, jump, pick your upgrades and cast your spells. **Survive as long as you can.**

This guide explains everything the game does, with its real numbers. For how to install it, see the [readme](readme.md).

## Contents

1. [The goal](#the-goal)
2. [How a run goes](#how-a-run-goes)
3. [Controls](#controls)
4. [Screens and menus](#screens-and-menus)
5. [The four heroes](#the-four-heroes)
6. [Stats, explained](#stats-explained)
7. [Spells](#spells)
8. [Leveling up](#leveling-up)
9. [Chests and items](#chests-and-items)
10. [Enemies](#enemies)
11. [How the night gets harder](#how-the-night-gets-harder)
12. [Achievements](#achievements)
13. [Saved progress](#saved-progress)
14. [Tips](#tips)

---

## The goal

There is no final wave and no victory screen. Enemies grow stronger forever, so **every run ends**. What you take with you is your **best time** for each hero, and your **achievements**.

A good first run lasts five minutes, until the first boss. A strong run passes ten minutes. Twenty minutes earns the achievement that gives the game its name.

## How a run goes

1. **Pick a hero.** Each one plays differently: two fight up close, two from afar.
2. **Your basic attack is automatic.** The hero strikes or shoots at the nearest enemy as soon as one is in reach. You only move, jump and dodge.
3. **Killed enemies drop experience crystals.** Walk near them to pick them up.
4. **Each level offers three upgrades.** Pick one with `1`, `2` or `3`. The game is frozen while you choose.
5. **Every ten levels, a new spell.** Three spells of your hero are offered. Spells cost mana and have a cooldown.
6. **Elites and bosses drop chests.** Touch one to choose among three items.
7. **The night gets harder.** More enemies, tougher enemies, new kinds of enemies.
8. **When your health reaches zero, the run ends.** The game over screen shows your time, your record, and the story of your run.

Nothing carries over from one run to the next except your best times and your achievements: every run starts again at level 1.

## Controls

The game reads **where a key is** on the keyboard, not what is printed on it. The table shows both layouts.

| Action | AZERTY | QWERTY |
|---|---|---|
| Move | `←` `→` | `←` `→` |
| Jump (from the ground) | `Space` | `Space` |
| Sprint | `Left Shift` | `Left Shift` |
| Cast the spell of slot 1, 2, 3 | `A` `Z` `E` | `Q` `W` `E` |
| Aim a spell to one side | hold `←` or `→` while casting | same |
| Choose an upgrade, spell, item or hero | `1` `2` `3` (`4` for the fourth hero) | same |
| Show every stat | hold `Tab` | hold `Tab` |
| Pause, resume, go back | `Esc` | `Esc` |
| Restart, after death or in pause | `R` | `R` |
| Change hero, after death or in pause | `C` | `C` |
| Quit, after death or in pause | `Q` | `A` |
| Mute or unmute | `M` | `;` |
| Volume, in pause | `←` `→` | `←` `→` |
| Menus | `↑` `↓` or `←` `→`, then `Enter` | same |

Pressing left and right together cancels out. `F1` shows the debug boxes.

## Screens and menus

| Screen | What you find |
|---|---|
| **Title** | Play, Codex, Achievements, Credits, Quit |
| **Hero choice** | One card per hero: portrait, passive, starting stats, growth per level, and your best time in gold |
| **Pause** (`Esc`) | Resume, Codex, Achievements, Restart, Change hero, Quit, a volume bar, and a summary of your run: hero, level, time, kills, spells, upgrades and items |
| **Codex** | Every hero's passive and spells, with their exact numbers. Opens from the title or the pause |
| **Achievements** | The forty achievements on two pages, with progress bars for the long ones |
| **Credits** | Who made the game and every asset in it |
| **Game over** | Your time, your record, and a recap: kills, damage dealt, biggest hit, damage taken, hits avoided, and your healing by source |

While you play, the screen shows:
- **top left**: your health bar (a shield appears in lavender after it), your passive badge (hover it with the mouse for its description), your experience bar, your level, and the icons of your upgrades;
- **top center**: the clock and your kill count;
- **bottom center**: your mana, your three spell slots and your sprint. A locked slot shows a padlock until you learn a spell. A spell that is still working glows gold;
- **top of the screen**, while a boss lives: its name and health bar.

---

## The four heroes

| Hero | Style | Health | Speed | Damage | Attack |
|---|---|---|---|---|---|
| **Swordsman** | Melee bruiser who heals by hitting | 120 | 300 | 65 | sword, 3.6 per second |
| **Wizard** | Spell caster | 90 | 330 | 100 | magic bolt, 3.3 per second |
| **Archer** | Fast and deadly, but fragile | 70 | 330 | 65 | arrow, 3.3 per second |
| **Knight** | Tank who hurts everything around him | 160 | 270 | 70 | sword, 2.5 per second |

Each hero has a **unique passive**, **five spells** of their own, and grows in their own way at each level.

### Swordsman

A samurai who lives on the edge of his blade. He never regenerates: **all his healing comes from hitting**.

| Stat | Start | Per level |
|---|---|---|
| Health | 120 | +3 |
| Armor | 20% | +0.5 points (up to 50%) |
| Damage | 65 | +1 |
| Attack speed | 3.6 per second | |
| Dodge | 0% (cap 40%) | |
| Critical chance | 3% (cap 60%) | |
| Critical damage | 150% (cap 225%) | |
| Invulnerability after a hit | 0.25 s, half the others' | |

**Passive: Bloodthirst**
- **Life steal**: every hit, spells included, heals him for 1.2% of the damage dealt. A hit that strikes a whole group heals for each enemy.
- **Rage**: every kill adds a stack, up to 1,000, kept for the whole run. Each stack gives +0.025% damage, +0.015% attack speed and +0.01% move speed: at 1,000 stacks, **+25% damage, +15% attack speed, +10% speed**. The red gauge next to his badge fills, then turns gold.
- **The cost**: each stack lowers his dodge cap by 0.02 points, from 40% down to 20% at full Rage.
- He never regenerates health, even with Vitality.

His sword strikes **every enemy on the side of the nearest one**, 150 pixels in front of him, and pushes them back.

| Spell | Mana | Cooldown | Effect |
|---|---|---|---|
| **Wind Slash** | 30 | 6 s | A tornado runs along the ground for 1.2 s (about 540 px), hitting for 100% every 0.2 s and pushing back. He keeps attacking meanwhile |
| **Phantom Dance** | 40 | 9 s | A ghost of himself rushes to the nearest enemy, then dances there for 1.6 s, hitting everything within 130 px for 60% every 0.15 s. He keeps attacking meanwhile |
| **Iaido** | 30 | 7 s | One draw: a cut along a 450 px line for 300%, and a dash of about 300 px, untouchable for 0.3 s |
| **Crimson Moon** | 35 | 10 s | A red slash over a half circle of 260 px, on the side with the most enemies, for 250%. Then his life steal doubles for 5 s |
| **Counter Stance** | 25 | 12 s | For 1.5 s he parries every hit: none hurts him, and each one strikes back at every enemy within 180 px for 150% |

### Wizard

His bolts are weak on their own: they feed his mana. His spells do the killing, and spending mana heals him.

| Stat | Start | Per level |
|---|---|---|
| Health | 90 | +1 |
| Damage | 100 | +2 |
| Attack speed | 3.3 per second | |
| Dodge | 10% (cap 20%) | |
| Critical chance | 10% (cap 75%) | +0.3 points |
| Critical damage | 150% (cap 250%) | |
| Regeneration | 0.5 health per second | |

**Passive: Arcane Mastery**
- **His spells deal double damage.**
- Every bolt that hits gives back **1.5 mana**.
- **Resonance**: every 100 mana spent on spells adds **+0.5% to all his damage** for the run. The spell that earns a stack is overloaded: every one of its hits is critical.
- **Arcane Ward**: each enemy hit by the first strike of a spell gives him a shield of 0.01 × his level, up to 10% of his max health. It absorbs damage before his health and fades 5 s after the last spell that fed it.
- **Mana heals**: each point of mana spent on a spell heals 0.4% of his max health. Arcane Ray, at 30 mana, heals 12%.

He starts the run with **Arcane Ray** already learned.

| Spell | Mana | Cooldown | Effect (before the ×2 of his passive) |
|---|---|---|---|
| **Arcane Ray** | 30 | 6 s | A 700 px ray through every enemy in line: 3 hits of 120% |
| **Fire Rain** | 40 | 9 s | Fire falls for 1.5 s on the thickest crowd, 150 px wide: 5 hits of 90% |
| **Frost Nova** | 30 | 10 s | Ice bursts 280 px around him for 60%, pushes back, and slows enemies to 40% speed for 3 s |
| **Time Stop** | 35 | 14 s | Freezes every enemy within 320 px for 2.5 s (1 s for elites) and erases enemy shots around him, for 30% |
| **Invisibility** | 50 | 30 s | For 3 s he cannot be hurt and nearly vanishes: enemies lose him and aim where he disappeared |

### Archer

Fast, fragile and lethal. Her **critical hits** are her signature: she alone reaches 75% dodge, 90% critical chance and unlimited critical damage.

| Stat | Start | Per level |
|---|---|---|
| Health | 70 | +1 |
| Damage | 65 | +2 |
| Attack speed | 3.3 per second | |
| Dodge | 10% (cap 75%) | +0.5 points |
| Critical chance | 10% (cap 90%) | +0.3 points |
| Critical damage | 200% (no cap) | |
| Regeneration | 1 health per second | |

**Passive: Explosive Arrows**
- A **critical arrow explodes**, dealing 100% damage to every other enemy within 110 px.
- Each critical arrow takes **0.2 s off the cooldown** of her spells.
- **Armor pierce**: her hits ignore 0.6% of enemy armor per level, up to 30% at level 50.

Her arrows fly straight at the nearest enemy within 700 px and hit one enemy each.

| Spell | Mana | Cooldown | Effect |
|---|---|---|---|
| **Wings** | 35 | 15 s | Wings open and she rises 240 px straight up, then flies for 3.5 s, out of reach of every ground enemy. While she flies, **each shot fires three arrows** at the three nearest enemies |
| **Gravity Arrow** | 25 | 10 s | An arrow opens a 170 px field on the thickest crowd for 2.5 s: it pulls enemies to its center, hits them 10 times for 30%, and halves their damage for 5 s |
| **Arrow Rain** | 32 | 9 s | Arrows fall for 1.5 s on the thickest crowd, 170 px wide: 6 hits of 80%. Enemies hit **lose half their armor** for 5 s (tinted orange) |
| **Storm Arrow** | 25 | 7 s | A lightning arrow leaps from enemy to enemy, up to 300 px each time: 100% per enemy, 6 enemies at level 1, one more per level |
| **Eagle Eye** | 25 | 14 s | For 5 s: +40% attack speed and +50 points of critical damage |

### Knight

Slow and heavy. He does not dodge: he takes the hits, and the crowd around him burns.

| Stat | Start | Per level |
|---|---|---|
| Health | 160 | +6 |
| Armor | 20% | +1 point (up to 50%) |
| Damage | 70 | +1 |
| Attack speed | 2.5 per second | |
| Dodge | none, ever | |
| Critical chance | 3% (cap 60%) | |
| Critical damage | 150% (cap 225%) | |

**Passive: Bastion**
- +1 point of armor at each level.
- An **aura** hits every enemy inside it twice a second, for 5% of his max health. Its radius is 80 px + 0.5 px per point of max health, up to 350 px: 160 px at the start. **More health means a bigger, deadlier aura.**
- The aura **heals** him: 0.45% of his max health per second for each enemy inside, counting 10 at most. In the middle of a crowd, that is 4.5% per second.

His sword reaches only 90 px in front of him.

Several of his spells scale with his **toughness**: max health ÷ (1 − armor). At the start, that is 200.

| Spell | Mana | Cooldown | Effect |
|---|---|---|---|
| **Blade Dance** | 30 | 12 s | Two swords hover at his sides for 4 s and strike 10 times, each hit 12% of his toughness. He keeps attacking meanwhile |
| **Taunt** | 30 | 12 s | Pulls every enemy within 420 px most of the way to him, for 30% of his toughness. They deal half damage for 5 s. Heals 1.5% of his max health per enemy pulled (10 at most). Then **thorns** for 6 s: each enemy touching him takes 10% of his toughness twice a second |
| **Rampart** | 30 | 14 s | A shockwave (150 px, 50%) and a **barrier** that absorbs 30% of his max health for up to 6 s. While it holds, mushroom spores bounce back at the enemies |
| **Retribution** | 25 | 14 s | For 6 s, each hit he takes adds **+10% to all his damage**, up to +100% |
| **Earthbreaker** | 30 | 12 s | Spikes burst along 450 px of ground on the side with the most enemies, for 25% of his toughness, and **stun** them for 1.5 s |

---

## Stats, explained

| Stat | What it does |
|---|---|
| **Health** | At zero, the run ends |
| **Armor** | Removes a share of every hit you take. Capped at 50% |
| **Dodge** | Chance to ignore a hit completely. Each hero has their own cap |
| **Invulnerability** | After a hit, you cannot be hurt again for a moment, and your hero blinks. However many enemies touch you, you take at most one hit per blink |
| **Regeneration** | Health per second. The swordsman never regenerates |
| **Damage** | Your basic attack. Spells deal a share of it |
| **Attack speed** | Hits or shots per second, up to 10 |
| **Critical chance and damage** | A critical hit multiplies its damage by your critical damage, and shows in orange with a "!" |
| **Mana** | 100, refilling at 5 per second. Spells cost mana |
| **Pickup range** | How close crystals and chests must be: 90 px |
| **Experience gain** | Multiplies the experience of each crystal |

**When an enemy hits you**, in this order:
1. if you are invulnerable, nothing happens;
2. a ready **Shield** item blocks the whole hit;
3. **dodge** may ignore it;
4. **armor** removes its share;
5. a **barrier** (Rampart, Arcane Ward) absorbs what it can;
6. the rest comes off your health.

**When you hit an enemy**: critical chance, then your bonuses (Rage, Resonance, Retribution, Whetstone), then the enemy's armor (lowered by armor pierce or shred), then its late-game damage reduction.

Hold `Tab` to see every stat, with your passive's current value. The panel also shows during level-up choices.

## Spells

- **Three slots.** Every ten levels (10, 20, 30…), three spells are offered, after the usual upgrade:
  - a spell you own **gains a level**: +40% damage, or +40% duration for Wings, Eagle Eye, Retribution, Invisibility and Crimson Moon's life steal, or one more leap for Storm Arrow;
  - a new spell takes a **free slot**;
  - with every slot full, you choose which spell to **replace**. Press `4` to go back to the choice.
- **Spells chain.** Each slot plays its own spell, so you can cast one while another is still working: an Arrow Rain on a Gravity Arrow field, Retribution right after a Taunt. Only mana and cooldowns hold you back.
- **Your basic attack pauses** while a spell plays, except during Wind Slash, Phantom Dance, Gravity Arrow, Storm Arrow and Blade Dance, which work on their own.
- **Spells aim for the crowd.** A ray or a zone goes where it hits **the most enemies**, the nearest one on a tie. Hold `←` or `→` while casting to aim to that side. With no enemy in reach, it fires ahead of you.
- **Spells can be critical**, but they do not trigger Explosive Arrows.

## Leveling up

Each enemy drops a crystal worth 1 to 4 experience (10 for an elite, 40 for a boss). Crystals fall to the ground and never disappear.

A level costs 2 more experience than the one before:

| Level | 1→2 | 2→3 | 3→4 | 4→5 | 5→6 | 6→7 | 7→8 | 8→9 | 9→10 |
|---|---|---|---|---|---|---|---|---|---|
| Experience | 5 | 7 | 9 | 11 | 13 | 15 | 17 | 19 | 21 |

Extra experience carries over. If it covers several levels, the choices follow one another.

### Upgrades

Each level offers **three different upgrades**, at random.

| Upgrade | Each pick | Limit |
|---|---|---|
| **Strength** | +10 damage | none |
| **Attack Haste** | about +10% attack speed | 10 attacks per second |
| **Agility** | +15 speed, +20 points of dodge, sprint cooldown −0.6 s | dodge: your hero's cap |
| **Vitality** | +25 max health (healed at once), +0.4 health per second | none |
| **Wisdom** | +30% experience, +50 px pickup range | none |
| **Ability Haste** | spell cooldowns ×0.88, +1.5 mana per second | cooldowns ×0.4. Offered once you have a spell |
| **Precision** | +10 points of critical chance, +25 points of critical damage | your hero's caps |
| **Armor** | +10 points of armor | 50% |

An upgrade that has reached its limit is no longer offered. Your hero also grows on their own at each level (see their tables above).

### Sprint

Every hero can sprint with `Left Shift`: ×1.6 speed for 1.5 s, no mana needed. It recharges in 8 s, 0.6 s less for each Agility, down to 3 s.

## Chests and items

Every **elite** and every **boss** leaves a golden chest. Touch it to choose one of three items:

| Item | Effect |
|---|---|
| **Elixir** | +15% max health, healed at once |
| **Bomb** | Hits every enemy on screen for 10× your damage |
| **Shield** | Kept for the run: blocks a whole hit, then recharges in 20 s. Each extra Shield shortens the wait: 10 s with two, 6.7 s with three. A blue bubble shows when it is ready |
| **Whetstone** | Kept for the run: +20% damage against elites and bosses, +20% more per extra Whetstone |
| **Hourglass** | Spell cooldowns ×0.85, down to the same floor as Ability Haste |

Several chests touched in a row open one after another, before any waiting level-up.

---

## Enemies

Every enemy hurts you as long as it **touches** you.

| Enemy | Arrives | Health | Damage | Speed | Experience | How it fights |
|---|---|---|---|---|---|---|
| **Bat** | 0:00 | 50 | 10 | 140 | 1 | Flies straight at you |
| **Flying eye** | 1:00 | 25 | 7 | 220 | 1 | Flies fast, dies in one or two hits |
| **Skeleton** | 2:00 | 150 | 12 | 70 | 3 | Walks on the ground, slow and tough. Blocks the way in groups |
| **Mushroom** | 3:00 | 75 | 6 | 100 | 2 | Keeps its distance and throws spores |
| **Evil Wizard** | 4:00 | 120 | 10 | 90 | 4 | Keeps its distance and summons bats |

These are starting values. Health doubles every 110 seconds of run, damage every 240 seconds (see below). Speeds vary by ±30% from one enemy to the next, but even the fastest eye is slower than every hero: **running away is always possible**.

**Flying enemies** (bats, eyes) come from the sides and from above, and cross each other freely. **Ground enemies** (skeleton, mushroom, Evil Wizard, boss) walk on the ground only: **jumping over them** gets you past.

### Mushroom

It backs off when you are closer than 300 px and walks closer past 450 px. Every 3.5 s, if you are within 650 px, it stops, winds up for half a second, then throws a red spore at where you stand. **Jump or step aside**: the spore flies straight and vanishes at the first thing it touches. Your attacks do not destroy spores.

### Evil Wizard

It keeps its distance like the mushroom. Every 6 s, it raises its flame and **three bats** appear around it. Its bats give **no experience**: only the wizard does. Go and kill it.

### Elites

Every 90 seconds from 1:30, an **elite** arrives: a bigger, golden copy of an ordinary enemy, with **12× the health**, 1.5× the damage, and a small gold health bar. It is pushed back much less, and it drops **10 experience and a chest**.

### The boss: Goblin Warlord

At **5:00**, then every five minutes, the **Goblin Warlord** arrives. His name fills the screen and his health bar stays at the top while he lives. Only one at a time.

- Starting health 2,500, which makes about 16,500 at 5:00. Contact damage 20, about 48 at 5:00.
- **Charge**: every 6 s, when you are within 700 px, he stops and **flashes orange** for 0.8 s, then rushes 560 px toward where you were. **Jump over him**: running is not fast enough.
- He drops 40 experience and a chest.

## How the night gets harder

**More enemies.** They arrive one at a time, faster and faster:

| Time | Enemies per second |
|---|---|
| 0:00 | 0.5 |
| 1:00 | 0.8 |
| 3:00 | 1.7 |
| 5:00 | 3.2 |
| 8:00 | 6.5 |
| 10:00 | 9.5 |

At most 200 enemies are on the field at once. An ordinary enemy that falls 1,500 px behind disappears, without experience.

**Tougher enemies.** Each enemy gets its strength when it appears:
- its **health doubles** every 110 seconds of run;
- its **damage doubles** every 240 seconds;
- it gains **armor**, +10 points per minute, up to 70% at 7:00;
- from 5:00, it also blocks a share of the damage that gets through its armor, closing in on 95% over the next 20 to 30 minutes. Armor pierce does not get through this.

| Enemy appearing at | Armor | Extra reduction | Share of your damage that lands |
|---|---|---|---|
| 3:00 | 30% | 0% | 70% |
| 5:00 | 50% | 0% | 50% |
| 7:00 | 70% | 23% | 23% |
| 10:00 | 70% | 48% | 16% |
| 15:00 | 70% | 71% | 8.6% |
| 20:00 | 70% | 83% | 5.1% |

This is why every run ends: you grow fast, but the night grows forever.

**The music follows.** A new track starts with the first boss at 5:00, and another with the second at 10:00.

---

## Achievements

Forty achievements, made to be hard. They unlock **during the run**, the moment you reach them, with a banner under the clock. Those marked "total" count across all your runs.

| Achievement | How to get it |
|---|---|
| Swordsman Veteran, Wizard Veteran, Archer Veteran, Knight Veteran | Survive 10 minutes with that hero |
| Swordsman Master, Wizard Master, Archer Master, Knight Master | Survive 15 minutes with that hero |
| **Last Night** | Survive 20 minutes with any hero |
| Untouchable | Survive the first 4 minutes without losing health |
| Purist | Survive the first 5 minutes without casting a spell |
| Ascetic | Survive 10 minutes without opening a chest |
| Close Call | Fall under 10% health, then heal back to full, in the same run |
| Slayer | Kill 2,000 enemies in one run |
| Massacre | Kill 4,000 enemies in one run |
| Exterminator | Kill 25,000 enemies (total) |
| Annihilator | Kill 100,000 enemies (total) |
| Warlord's Fall | Kill the Goblin Warlord |
| Warlord Slayer | Kill 2 Goblin Warlords in one run |
| Silence the Summoner | Kill 25 Evil Wizards in one run |
| Witch Hunter | Kill 1,000 Evil Wizards (total) |
| Giant Slayer | Kill 8 elites in one run |
| Elite Hunter | Kill 100 elites (total) |
| Treasure Hunter | Open 50 chests (total) |
| Bloodthirsty | Fill the swordsman's Rage: 1,000 stacks |
| Resonant | Reach 50 stacks of the wizard's Resonance |
| Sky Hunter | Kill 1,000 enemies while the archer flies with Wings (total) |
| Unbreakable | Fill the knight's Retribution: 10 hits taken |
| Ascended | Reach level 50 |
| Transcendent | Reach level 100 |
| Spell Master | Raise one spell to level 5 |
| Archmage | Raise one spell to level 8 |
| Full Arsenal | Have your three spells at level 3 or more at once |
| Timeless | Bring your spell cooldowns down to their floor (×0.4) |
| Bulwark | Hold 3 Shields at once |
| Razor's Edge | Hold 3 Whetstones at once |
| Devastator | Deal 10,000 damage in a single hit |
| Devoted | Play 100 runs |
| Night Owl | Survive 600 minutes (total) |
| Collector | Unlock the 39 others |

## Saved progress

Two small text files sit next to the game:
- `records.txt`: your best time with each hero. Only a death counts as a record: a run you leave from the pause does not;
- `achievements.txt`: your unlocked achievements, with their date, and the running totals.

Delete a file to start that progress over. The volume is not saved: it is back to 100% at each launch.

## Tips

- **Keep moving.** Your attack is automatic: your job is to stay where enemies cannot all reach you at once.
- **Jump over ground enemies**, the boss's charge and the spores.
- **Mix your upgrades.** Spreading your picks lasts longer than stacking a single one.
- **Kill the Evil Wizards first.** Their bats never stop coming and give no experience.
- **Pick up chests early.** A Shield or two makes the late game much safer.
- **Swordsman**: stay in the crowd, your healing comes from hitting. Counter Stance turns the boss's charge into damage.
- **Wizard**: spend your mana; it heals you and makes you stronger. Time Stop and Invisibility are your way out.
- **Archer**: keep your distance and fly over the crowd with Wings. Arrow Rain then Storm Arrow cuts through armor.
- **Knight**: let them come. Taunt pulls the crowd into your aura, Retribution turns their hits into your damage.
