# MyGame : document de gameplay

Survivors-like 2D en vue de côté. Le joueur survit le plus longtemps possible à des vagues d'ennemis croissantes, attaque automatiquement, lance des compétences et devient plus fort à chaque niveau.

**Ce document décrit ce qui est dans le jeu.** Il est mis à jour avec chaque fonctionnalité (voir [Tenir ce document à jour](#tenir-ce-document-à-jour)). Les valeurs viennent de `include/config.hpp` ; le nom de la constante est indiqué pour les retrouver.

Dernière mise à jour : étape 28 (le cimetière de nuit).

## Sommaire
1. [Règles du jeu](#règles-du-jeu)
2. [Contrôles](#contrôles)
3. [Joueur](#joueur)
4. [Attaque](#attaque)
5. [Compétences actives](#compétences-actives)
6. [Progression](#progression)
   - [Coffres et objets](#coffres-et-objets)
   - [Succès](#succès)
7. [Mobs](#mobs)
8. [Vagues](#vagues)
9. [Monde et affichage](#monde-et-affichage)
10. [Sons et musique](#sons-et-musique)
11. [À venir](#à-venir)

## Règles du jeu

- Une **run** commence avec 100 PV et 100 de mana, au niveau 1, sans ennemi ni compétence (sauf le mage, qui a déjà Arcane Ray). Elle n'a pas de fin prévue, mais les ennemis se renforcent sans limite : le but est de tenir longtemps.
- Le **chronomètre** tourne tant que la partie est en cours. Il s'arrête pendant tous les choix et au game over.
- **Défaite** : les PV tombent à 0. Le temps survécu s'affiche, `R` relance une run.
- **Rien n'est conservé** entre deux runs : niveau, stats, compétences, ennemis et cristaux repartent de zéro. Seuls le **meilleur temps** de chaque héros et les **succès** restent, même après avoir fermé le jeu.
- **Meilleur temps** : enregistré à la mort, s'il bat le précédent (une run abandonnée par `R`, `C` ou `Q` depuis la pause ne compte pas). L'écran de choix l'affiche en doré sur la carte du héros ; le game over affiche « New record! » ou le record à battre. Il est gardé dans `records.txt`, à côté de l'exécutable : supprimer ce fichier remet les records à zéro.
- Pendant un choix (amélioration, compétence, remplacement, objet), **tout est figé** : joueur, ennemis, projectiles, cristaux, recharges, chronomètre.

| État | Ce qui se passe | Sortie |
|---|---|---|
| Écran titre | Au lancement : nom du jeu sur le décor qui défile, boutons Play, Codex, Achievements, Credits et Quit, signature « Made by SamiLumine & Claude » | `↑` `↓` puis `Entrée` ; `Échap` : quitter |
| Codex | Depuis l'écran titre ou la pause (bouton Codex) : le passif et les sorts de chaque héros, détaillés | `←` `→` ou `1` à `4` : héros ; `Échap` : retour à l'écran d'où il a été ouvert |
| Crédits | Depuis l'écran titre (bouton Credits) : les auteurs du jeu, puis l'auteur et la licence de chaque ressource (héros, monstres, décor, effets, icônes, sons, musique, raylib) | `Échap` : retour à l'écran titre |
| Succès | Depuis l'écran titre ou la pause (bouton Achievements) : les 40 succès, débloqués ou non, sur deux pages | `←` `→` : page ; `Échap` : retour à l'écran d'où il a été ouvert |
| Partie en cours | Tout bouge | PV à 0 → game over ; coffre touché ou XP suffisante → choix |
| Sélection | Après l'écran titre et après `C` : choix du personnage | `←` `→` puis `Entrée`, ou directement `1` à `4` ; `Échap` : retour au titre |
| Choix d'amélioration | Jeu figé, 3 propositions | Touche `1`, `2` ou `3` |
| Choix de compétence | Jeu figé, 3 propositions, aux niveaux 10, 20, 30... | Touche `1`, `2` ou `3` |
| Remplacement | Jeu figé, quand les 3 emplacements sont pris | `1` `2` `3` remplace, `4` revient au choix |
| Coffre | Jeu figé, 3 objets ; passe avant les niveaux en attente | Touche `1`, `2` ou `3` |
| Game over | Jeu figé, temps, record et récapitulatif de la partie affichés, boutons Restart, Change hero, Quit | `←` `→` puis `Entrée` ; ou `R` : même personnage ; `C` : sélection ; `Q` : quitter |

Si le joueur meurt et gagne un niveau dans la même image, c'est le game over qui l'emporte.

## Contrôles

| Touche | Action |
|---|---|
| `←` `→` | Se déplacer ; les deux ensemble s'annulent |
| `Espace` | Sauter (au sol uniquement) |
| `1` `2` `3` | Choisir le personnage (écran de sélection, avec `4` pour le chevalier), une amélioration, une compétence, un objet de coffre, ou l'emplacement à remplacer (touches du haut du clavier) |
| `4` | Revenir au choix de compétence, depuis le remplacement |
| `C` | Changer de personnage, en pause ou après un game over (une fois l'animation de mort finie) |
| `TAB` (maintenue) | Afficher le panneau de stats |
| `A` `Z` `E` | Lancer la compétence de l'emplacement 1, 2 ou 3 (positions physiques d'un clavier AZERTY) |
| `R` | Recommencer, en pause ou après un game over (une fois l'animation de mort finie) |
| `Maj gauche` | Sprint, voir [Moveset actuel](#moveset-actuel) |
| `F1` | Afficher ou masquer les repères de débogage |
| `Entrée` | Valider le bouton ou la carte en surbrillance (écran titre, choix du héros, pause, game over) |
| `↑` `↓` | Déplacer la surbrillance des boutons, à l'écran titre et en pause |
| `Échap` | Mettre en pause ou reprendre pendant la partie ; revenir à l'écran titre depuis le choix du héros ; quitter le Codex, les succès et les crédits ; quitter depuis l'écran titre |
| `Q` | Quitter, depuis la pause ou le game over (position physique d'un clavier AZERTY) |
| `M` | Couper ou remettre le son, à tout moment (position physique d'un clavier AZERTY) ; le volume choisi est gardé |
| `←` `→` | Baisser ou monter le volume par pas de 10 %, en pause ; déplacer la surbrillance au choix du héros et au game over ; changer de héros dans le Codex, de page dans les succès |

L'attaque de base est automatique, il n'y a pas de touche.

**Pause** : le jeu, le chronomètre et la musique s'arrêtent sous un voile sombre (étape 50). À gauche, six boutons (Resume, Codex, Achievements, Restart, Change hero, Quit ; tous sauf Codex et Achievements ont leur touche écrite à droite) et la barre de volume en dix segments, avec « Muted » en rouge quand le son est coupé. À droite, le résumé de la partie : le héros animé, sa classe, son niveau, le temps, les kills, son passif, puis ses sorts, ses améliorations et ses objets gardés (Bouclier, Pierre à aiguiser) avec leurs niveaux ou leur nombre. `Échap` ne met en pause que pendant le jeu lui-même, pas dans les menus de niveau ni après la mort.

**Codex** (étape 54) : une page qui explique en détail le passif et les sorts de chaque héros, ouverte par le bouton Codex de l'écran titre ou de la pause ; la partie reste figée derrière. Quatre onglets en haut, un par héros (`←` `→` ou `1` à `4`) ; il s'ouvre sur le héros de la dernière partie. À gauche : le héros animé, sa classe, ses plafonds (esquive, chance et dégâts critiques), puis son passif en entier avec ses chiffres. À droite, chaque sort de sa réserve : icône, nom, phrase courte, une ligne bleue (mana, recharge, dégâts et nombre d'impacts, zone), puis ce qu'il fait et ce qu'apporte un niveau (+40 % de dégâts, ou de durée pour Eagle Eye, Retribution, Invisibility et Wings, les deux pour Crimson Moon, +1 ennemi pour Storm Arrow). Les dégâts sont en part de ceux de l'attaque, ou de la robustesse (PV max / (1 − armure)) pour Blade Dance, la Taunt et Earthbreaker ; ceux du mage sont à doubler par Arcane Mastery, ce que dit son passif. **Tous les chiffres sont lus dans le code** (table des compétences et `config.hpp`) : un réglage change aussi la page. `Échap` revient à l'écran d'où il a été ouvert, sur le bouton Codex.

## Joueur

### Personnages

| Personnage | Classe | Passif |
|---|---|---|
| Épéiste (Swordsman) | Mêlée | **Bloodthirst** (soif de sang, étape 44), en deux parties. **Vol de vie** : chaque coup, compétences comprises, rend 1,2 % des dégâts infligés (`LIFE_STEAL`, 0,85 % de l'étape 44 à l'étape 59, 1,25 % avant), sans plafond. Les dégâts comptent en entier, même au-delà des PV restants de l'ennemi : un sort ou un coup d'épée qui touche un groupe soigne pour chaque ennemi touché. **Armure** de départ : 20 % (`SWORDSMAN_ARMOR`). **Contreparties : invulnérabilité deux fois plus courte** après un coup (0,25 s) et **aucune régénération de vie**, même avec Vitality (`canRegen` dans `CHARACTERS`) : ses soins ne viennent que du vol de vie. **Rage** : chaque ennemi tué ajoute une charge, gardée toute la partie, jusqu'à 1 000 (`RAGE_MAX`, environ 10 min de kills en simulation). Chaque charge donne +0,025 % de dégâts, sorts compris (`RAGE_DAMAGE`), +0,015 % de vitesse d'attaque (`RAGE_ATTACK_SPEED`) et +0,01 % de vitesse de déplacement (`RAGE_SPEED`) : à 1 000, +25 %, +15 % et +10 %. **Contrepartie** (étape 45) : chaque charge abaisse son plafond d'esquive de 0,02 point (`RAGE_DODGE_CAP`), de 40 % (`SWORDSMAN_DODGE_MAX`, étape 51) à 20 % à 1 000 ; l'esquive au-delà du plafond est perdue tant que la Rage est là, le panneau de stats l'affiche alors « (max) ». Une **jauge « RAGE »** à côté du badge se remplit en rouge et devient dorée une fois pleine ; le panneau de stats affiche le compte (« Rage 250 / 1000 ») et inclut la Rage dans les dégâts, les attaques par seconde et la vitesse |
| Mage (Wizard) | Lanceur de sorts | **Arcane Mastery** : ses sorts font **×2 dégâts** (`ARCANE_MASTERY_SPELLS`, ×3 avant l'étape 41), et chaque orbe de son attaque automatique qui touche rend **1,5 mana** (`ARCANE_MASTERY_MANA`). **Résonance** : tous les 100 mana dépensés en sorts (`ARCANE_RESONANCE_MANA`), il gagne **+0,5 % de dégâts**, orbes et sorts, jusqu'à la fin de la partie (`ARCANE_RESONANCE_DAMAGE`, affiché à côté du badge) ; le sort qui franchit le palier est **surchargé** : tous ses coups sont critiques. **Arcane Ward** (étape 43) : chaque ennemi touché par le premier coup d'un sort lui donne un **bouclier** de 0,01 × son niveau (`ARCANE_WARD_PER_HIT`), jusqu'à 10 % de ses PV max (`ARCANE_WARD_MAX`) ; il absorbe les dégâts avant les PV, s'efface 5 s après le dernier sort qui l'a nourri (`ARCANE_WARD_TIME`) et se voit comme un dôme violet, plus opaque quand il est plein. Il ne renvoie pas les spores, contrairement à Rampart. En échange, sa régénération de départ tombe à 0,5 PV/s (`WIZARD_REGEN`, 2 avant). **Soin par le mana** (étape 59) : chaque point de mana dépensé en sort le soigne de 0,4 % de ses PV max (`WIZARD_MANA_HEAL`) : Arcane Ray, à 30 mana, rend 12 % de ses PV max (11 PV au départ). Le panneau de fin de partie le compte (« Healed: mana spent »). Il commence avec **Arcane Ray** (niveau 1, touche `A`) ; ses autres sorts arrivent au niveau 10, comme pour tous les héros |
| Archère (Archer) | Distance | **Explosive Arrows** : une flèche critique explose et inflige 100 % des dégâts aux ennemis à moins de 110 px de sa cible (`EXPLOSIVE_ARROW_DAMAGE`, `EXPLOSIVE_ARROW_RADIUS`). Une explosion ne déclenche pas d'autre explosion. Chaque flèche critique **raccourcit aussi de 0,2 s la recharge de ses sorts** en cours (étape 49, `ARCHER_CRIT_COOLDOWN`), explosions et sorts critiques exclus. **Dégâts critiques de départ : 200 %** au lieu de 150 % (`ARCHER_CRIT_DAMAGE`). Son **esquive grandit** de 0,5 point à chaque niveau (étape 44, `ARCHER_GROWTH_DODGE`), dans la limite de 75 % (`ARCHER_DODGE_MAX`, 80 % avant l'étape 59). L'esquive et les critiques sont **sa signature** (étape 51) : elle seule monte à 75 % d'esquive, 90 % de chance de critique et des dégâts critiques sans limite. **Pénétration d'armure** (étape 46, étalée à l'étape 51) : ses coups, explosions et sorts compris, ignorent 0,6 % de l'armure des monstres par niveau (`ARCHER_PIERCE_PER_LEVEL`), 30 % au plus, atteints au niveau 50 (`ARCHER_PIERCE_MAX`) ; 6 % au niveau 10, 12 % au niveau 20. Contre l'armure maximale des monstres (70 %), elle n'en subit plus que 49 % au niveau 50, donc +70 % de dégâts. Elle ne traverse pas la réduction des dégâts finaux. Le panneau de stats l'affiche (« Armor pierce ») |
| Chevalier (Knight) | Tank (mêlée) | **Bastion** : +1 point d'armure à chaque niveau (`KNIGHT_GROWTH_ARMOR`, dans la limite de 50 %), et une **aura** qui frappe toutes les 0,5 s chaque ennemi qui la touche (`KNIGHT_AURA_TICK`). Elle grandit avec les **PV max** : rayon de 80 px + 0,5 px par PV (`KNIGHT_AURA_RADIUS`, `KNIGHT_AURA_RADIUS_PER_HEALTH`), 350 px au plus (`KNIGHT_AURA_RADIUS_MAX`) ; dégâts de 5 % des PV max par coup (`KNIGHT_AURA_DAMAGE_PER_HEALTH`). Au départ : 160 px, 8 dégâts par coup (16 par seconde). Ses coups passent par l'armure des monstres, peuvent être critiques et continuent pendant les compétences. Un cercle orangé la montre autour de lui. Elle **soigne** : 0,45 % des PV max par seconde pour chaque ennemi dedans, 10 ennemis comptés au plus (`KNIGHT_AURA_HEAL`, `KNIGHT_AURA_HEAL_ENEMIES` ; 0,08 % avant l'étape 59), soit 4,5 % des PV max par seconde au cœur d'une foule, même s'il n'a pas de régénération |

Le personnage se choisit après l'écran titre et après un game over (touche `C`) : `←` `→` déplacent la surbrillance (bordure dorée, carte levée, les autres assombries), `Entrée` lance la partie, et `1` à `4` la lancent directement. Le héros de la dernière partie est en surbrillance à l'ouverture.

Le passif est un badge à droite de la barre de vie ; sa description s'affiche quand la souris le survole. **Le soin du vol de vie se voit** : un chiffre vert au-dessus de l'épéiste additionne les PV rendus et s'efface 1 s après le dernier soin (`HEAL_NUMBER_TIME`). Il ne compte que les PV réellement gagnés : à PV pleins, rien ne s'affiche.

Le vol de vie grandit avec les dégâts, le nombre d'ennemis touchés et les compétences. Il n'a pas de plafond : en fin de partie, les niveaux s'enchaînent, les dégâts du joueur explosent, et le soin avec eux. Il compte les dégâts **après l'armure et la réduction des dégâts finaux des monstres** (voir [Mobs](#mobs)) : la réduction, qui monte lentement vers 95 % à partir de 5 min, l'éteint peu à peu entre 15 et 30 min. Avant la Rage, en simulation à 1,25 %, aucune partie de l'épéiste n'atteint 30 min ; les parties durent nettement plus longtemps qu'avec le mage : 2 / 31 / 73 % dépassent 15 min (robot bon / moyen / faible), et les 10 % les plus longues finissent vers 9, 20 et 24 min. Les sorts soignent au même taux que les attaques, même lancés pendant une attaque automatique (vérifié en jeu, soin journalisé coup par coup) : ils comptent peu parce qu'un sort fait, par ennemi touché, à peu près les dégâts d'une seconde d'attaques, et que les attaques automatiques s'arrêtent pendant le sort. Écartés : un soin proportionnel aux PV max (avec Vitality) et un plafond en PV par seconde.

Chaque personnage a un passif unique.

**Chaque héros a son profil de départ et sa croissance**, propres à lui et non à sa classe d'attaque : une future classe de mêlée pourra être fragile, une classe à distance solide. L'épéiste est **solide et posé** (plus de PV, armure) et devient plus robuste à chaque niveau ; l'archère est **rapide et mortelle, mais fragile** (moins de PV, plus de dégâts, de vitesse, d'esquive et de critique) et devient plus meurtrière ; le mage est un **lanceur de sorts** : ses orbes nourrissent son mana, ses sorts frappent fort, et il tient un peu mieux que l'archère (90 PV) ; le chevalier est un **tank** : lent, beaucoup de PV et d'armure, peu de dégâts, et son aura grandit avec ses PV. Les profils de départ, la régénération de départ (« Regen », si le héros en a) et la croissance par niveau s'affichent sur les cartes de sélection.

Survie simulée (médiane, robot bon / moyen / faible, parties limitées à 15 min, élites et boss compris) : épéiste 5:44 / 10:21 / 15:00+, mage 5:31 / 4:32 / 4:00, archère 5:42 / 4:57 / 4:21. Le robot ne saute jamais par-dessus les spores et lance ses sorts dès que trois ennemis sont proches, sans viser : un joueur fait mieux, surtout avec le mage, dont les sorts comptent le plus. Avant l'étape 24, l'archère n'existait pas et le mage jouait sur ses tirs (Arcane Burst, 65 dégâts, 70 PV) : 4:51 / 4:25 / 4:02. Chevalier, à l'étape 37 (coffres compris) : 4:26 / 3:24 / 2:47, le plus faible des quatre ; avec ses propres compétences (étape 38) : 5:01 / 3:31 / 2:48. À l'étape 39, l'épéiste samouraï : 496 / 654 / 900 s (avant : 399 / 671 / 900). Son équilibrage est reporté à la fin. À l'étape 38, la nouvelle hitbox de l'épéiste (plus étroite, plus haute) fait passer sa survie de 361 / 631 / 900 s à 399 / 671 / 900 s.

### Stats

Constantes `SWORDSMAN_*`, `WIZARD_*`, `ARCHER_*` et `KNIGHT_*` dans `config.hpp`, une par stat et par héros.

| Stat | Épéiste | Mage | Archère | Chevalier | Améliorable |
|---|---|---|---|---|---|
| PV max | 120 | 90 | 70 | 160 | Oui |
| Vitesse | 300 px/s | 330 px/s | 330 px/s | 270 px/s | Oui |
| Dégâts par coup | 65 (40 avant l'étape 59) | 100 | 65 | 70 (30 avant l'étape 59) | Oui |
| Vitesse d'attaque | 3,57 coups/s (0,28 s) | 3,33 tirs/s (0,3 s) | 3,33 tirs/s (0,3 s) | 2,5 coups/s (0,4 s) | Oui (maximum 10 par seconde) |
| Esquive | 0 % | 10 % | 10 % | 0 % | Oui, jusqu'au plafond du héros |
| Plafond d'esquive (étape 51) | 40 % | 20 % | 75 % (80 % avant l'étape 59) | 0 % | Non |
| Armure | 20 % | 0 % | 0 % | 20 % | Oui (maximum 50 %) |
| Invulnérabilité après un coup | 0,25 s | 0,5 s | 0,5 s | 0,5 s | Non |
| Régénération | Jamais (même avec Vitality) | 0,5 PV/s | 1 PV/s (2 avant l'étape 59) | 0 PV/s | Oui, sauf l'épéiste |
| Chance de critique | 3 % | 10 % | 10 % | 3 % | Oui, jusqu'au plafond du héros |
| Plafond de chance de critique (étape 51) | 60 % | 75 % | 90 % | 60 % | Non |
| Dégâts critiques | 150 % | 150 % | 200 % | 150 % | Oui, jusqu'au plafond du héros |
| Plafond de dégâts critiques (étape 51) | 225 % | 250 % | aucun | 225 % | Non |

Les plafonds sont les constantes `*_DODGE_MAX`, `*_CRIT_CHANCE_MAX` et `*_CRIT_DAMAGE_MAX`. Le chevalier n'esquive jamais : Agility ne lui montre que la vitesse.

**Croissance à chaque niveau**, en plus de l'amélioration choisie (constantes `*_GROWTH_*`) :

| Stat | Épéiste | Mage | Archère | Chevalier |
|---|---|---|---|---|
| PV max (et soigne d'autant) | +3 | +1 | +1 | +6 (+4 avant l'étape 59) |
| Armure | +0,5 point (dans la limite de 50 %) | 0 | 0 | +1 point (passif Bastion) |
| Dégâts | +1 | +2 | +2 | +1 |
| Chance de critique | 0 | +0,3 point (dans la limite de 75 %) | +0,3 point (dans la limite de 90 %) | 0 |
| Esquive | 0 | 0 | +0,5 point (dans la limite de 75 %) | 0 |

Au niveau 20 : épéiste 177 PV, 29,5 % d'armure, 84 dégâts ; mage 109 PV, 118 dégâts, 15,7 % de critique ; archère 89 PV, 103 dégâts, 15,7 % de critique, 19,5 % d'esquive ; chevalier 274 PV, 39 % d'armure, 89 dégâts, aura de 217 px et 13,7 dégâts par coup, avant améliorations. Sans l'armure des monstres, cette croissance rendait 20 à 80 % des parties sans fin, mage compris.

Communes à tous les héros :

| Stat | Départ | Constante | Améliorable |
|---|---|---|---|
| Rayon de ramassage | 90 px | `PICKUP_RADIUS` | Oui |
| Gain d'XP | 100 % | | Oui |
| Dégâts critiques | 150 % (200 % pour l'archère) | `CRIT_DAMAGE`, `ARCHER_CRIT_DAMAGE` | Oui |
| Mana | 100 | `PLAYER_MAX_MANA` | Non |
| Régénération de mana | 5 /s | `PLAYER_MANA_REGEN` | Oui |

Une régénération de départ pour l'épéiste (0,5 PV/s) a été essayée : avec le vol de vie, jusqu'à 37 % des parties devenaient sans fin. Une vitesse plus basse (280) avait le même effet : le robot restait plus longtemps dans la foule.

Les soins viennent de l'amélioration Vitality (sauf pour l'épéiste), du vol de vie de l'épéiste et de la régénération de départ de l'archère (1 PV/s, `ARCHER_REGEN` ; 2 avant l'étape 59) et du mage (0,5 PV/s depuis l'étape 43, `WIZARD_REGEN` ; 2 avant, et son bouclier Arcane Ward le défend désormais), et du mana que le mage dépense (étape 59). Le chevalier se soigne par son aura, sa Taunt et Vitality (mesuré à l'étape 43, robot moyen, par seconde de jeu : aura 1,05 PV, Taunt 1,0, régénération 0,8, montées de niveau 0,4). C'est la seule aide qui les a sortis de leur mur vers 4:30 en simulation : pour le mage, +33 % de PV, des sorts ×5 ou 10 % d'armure ne gagnaient que 10 à 40 s ; pour l'archère, 80 dégâts au lieu de 65 gagnaient 10 à 30 s, la régénération 95 à 130 s. Pour l'épéiste, le menu de niveau n'affiche pas la régénération de Vitality, et le panneau de stats affiche « none ».

### Moveset actuel

| Action | Détail |
|---|---|
| Marche | Vitesse identique au sol et en l'air. Gauche + droite : s'annulent. |
| Saut | Impulsion de 800 px/s, gravité 2000 px/s². Hauteur ≈ 153 px, durée ≈ 0,78 s. Pas de double saut. |
| Sprint (`Maj gauche`) | Commun aux trois héros, sans mana. Vitesse ×1,6 pendant 1,5 s (`SPRINT_SPEED`, `SPRINT_TIME`), animation de course. Recharge de 8 s (`SPRINT_COOLDOWN`), qui démarre à l'appui : 0,6 s de moins par niveau d'Agility (0,04 s par px/s de vitesse gagnée, `SPRINT_COOLDOWN_PER_SPEED`), au minimum 3 s (`SPRINT_COOLDOWN_MIN`), atteint à la 9ᵉ Agility. Ability Haste ne la réduit pas. Se cumule avec le Dash, qui impose sa propre vitesse. |
| Mort | À 0 PV, le héros joue son animation de mort en 1,2 s (`PLAYER_DEATH_TIME`) puis reste sur la dernière image ; l'épéiste se dissout. Le corps tombe s'il était en l'air mais ne glisse plus. Le jeu se fige, l'écran s'assombrit peu à peu, puis le texte du game over apparaît. `R` et `C` sont ignorés avant. |
| Coup d'épée automatique | Voir [Attaque](#attaque). |
| Compétences | Voir [Compétences actives](#compétences-actives). |

### Coups critiques

Chaque coup, attaque de base ou compétence, a une chance d'être **critique** : ses dégâts sont alors multipliés par les dégâts critiques. Il s'affiche en orange, plus gros, suivi de « ! ».

### Subir des dégâts

- Chaque coup encaissé (ni esquivé, ni mortel) joue l'**animation de coup reçu** du héros pendant 0,3 s (`PLAYER_HIT_TIME`). Elle est seulement visuelle : le héros continue de bouger, de sauter et d'attaquer. Elle passe avant toute autre animation sauf la mort ; une attaque lancée pendant ce temps garde son minutage et reprend son animation à la fin du recul.
- Après un coup, une **invulnérabilité** propre au héros, avec clignotement (le héros passe à 35 % d'opacité une demi-période sur deux, `BLINK_ALPHA`, au lieu de disparaître) : 0,25 s pour l'épéiste, 0,5 s pour le mage et l'archère (`SWORDSMAN_INVULN_TIME`, `WIZARD_INVULN_TIME`, `ARCHER_INVULN_TIME`). Elle s'affiche dans le panneau de stats.
- Le nombre d'ennemis au contact ne change rien : au plus un coup par période d'invulnérabilité. Les dégâts du mob augmentent avec le temps (voir [Mobs](#mobs)).
- **Esquive** : le coup est ignoré, mais l'invulnérabilité se déclenche quand même.
- **Armure** : retire une part fixe de chaque coup reçu, après l'esquive. L'épéiste part à 20 % : les héros de mêlée combattent au contact.
- **Barrière** (Rampart, chevalier) : absorbe les dégâts restants après l'armure, avant les PV, jusqu'à épuisement ou 6 s.

## Attaque

### Coup d'épée (classe mêlée)

| Propriété | Valeur | Constante |
|---|---|---|
| Portée devant le joueur | 150 px pour l'épéiste, 90 px pour le chevalier (étape 59 : son épée ne va qu'à 81 px sur son sprite), plus 30 px derrière | `MELEE_REACH`, `KNIGHT_MELEE_REACH`, `MELEE_BACK` |
| Hauteur | 90 px au-dessus du centre, 60 px en dessous | `MELEE_TOP`, `MELEE_BOTTOM` |
| Recul infligé | 600 px/s qui s'amortissent (environ 75 px) | `MELEE_KNOCKBACK`, `KNOCKBACK_DAMPING` |
| Durée de l'animation | 0,2 s, raccourcie si l'on attaque plus vite | `MELEE_ANIM_TIME` |

- Part dès qu'un ennemi est à portée, d'un côté ou de l'autre. Le personnage **se tourne vers le plus proche**, même en fuyant.
- Touche **tous les ennemis** de ce côté et les repousse.
- Les dégâts sont appliqués au début du coup.

### Tir (classe distance : le mage et l'archère)

| Propriété | Valeur | Constante |
|---|---|---|
| Cible | L'ennemi le plus proche, à 700 px au plus | `ATTACK_RANGE` |
| Vitesse du projectile | 700 px/s | `PROJECTILE_SPEED` |
| Durée de vie | 1,2 s (840 px) | `PROJECTILE_LIFETIME` |
| Animation de tir | 0,3 s, raccourcie si l'on tire plus vite | `WIZARD_CAST_TIME`, `ARCHER_SHOT_TIME` |

- Le projectile va **tout droit** vers la position de la cible au moment du tir ; il touche **un seul ennemi**, sans recul.
- Le mage lance un orbe violet ; l'archère tire une flèche (sprite du pack, 3 fois sa taille, `ARROW_SCALE`), pointée dans le sens de sa course.
- Le héros se tourne vers sa cible en tirant, même en fuyant.
- Une flèche critique déclenche **Explosive Arrows** ; un orbe du mage qui touche lui rend du mana (voir Personnages).

### Animations des compétences

Chaque héros joue ses compétences avec ses propres animations. L'épéiste et le chevalier alternent leurs deux attaques. Les sorts de l'épéiste ont des **effets animés** du pack PVFX Foundry (CC0) : une tornade, une entaille de dégainé tirée le long de la ligne, et une danse de lames autour de son clone. Un ennemi étourdi porte des **étoiles** au-dessus de la tête. Le mage utilise son orbe et son geste de lancer. L'archère n'a qu'une animation de tir : elle la joue pour ses sorts, et court pendant le Dash.

Depuis l'étape 40, **chaque compétence a son effet animé**, pris dans le même pack : un rayon arcanique (Arcane Ray), trois météores tombés l'un après l'autre sur la zone (Fire Rain), des cristaux de glace qui sortent du sol (Frost Nova), une flèche qui file vers la zone puis s'y plante au cœur d'un vortex violet qui s'ouvre et tourne tant que le champ dure (Gravity Arrow, étape 49), des flammes dorées qui montent aux pieds de l'archère, derrière elle, tant qu'Eagle Eye dure, des flèches qui tombent sur la zone (Arrow Rain), une onde de rugissement (Taunt), un choc au sol puis une bulle qui entoure le chevalier tant que la barrière tient (Rampart), une gerbe rouge puis des flammes qui grandissent à ses pieds (Retribution), une carapace de pointes d'acier dessinée en code (épines de la Taunt), une horloge qui apparaît autour du mage puis se brise (Time Stop). Un effet joue jusqu'au bout, même quand la compétence a fini de toucher ; les effets au sol se posent sur les pieds du héros ou sur la hauteur de la zone visée. Les attaques ont aussi leur effet : l'orbe du mage devient un trait arcanique, et l'explosion d'Explosive Arrows une petite explosion de feu, montrée 0,5 s (`EXPLOSION_TIME`, affichage seulement).

## Compétences actives

Coûtent du **mana** et ont un **temps de recharge**. 3 emplacements (`ABILITY_SLOTS`). L'attaque automatique est suspendue pendant leur durée, sauf pour la tornade et le clone de l'épéiste et le champ de Gravity Arrow : le héros reprend ses attaques après les 0,3 s du lancer (`ABILITY_THROW_TIME`), pendant que son sort continue seul. **Les sorts s'enchaînent** (étape 51) : chaque emplacement joue le sien, et un sort peut être lancé pendant qu'un autre dure, par exemple Arrow Rain sur le champ de Gravity Arrow, ou Retribution juste après la Taunt. Seuls le mana et les recharges limitent.

Chaque héros a **sa propre réserve** : seules ses compétences lui sont proposées. Le Dash n'appartient plus à personne : le mage l'a échangé contre Time Stop à l'étape 43, l'archère contre Wings à l'étape 57 ; l'épéiste a l'Iaido, qui le fait aussi traverser. Le chevalier a perdu sa Charge à l'étape 53, au profit de Blade Dance.

Le **mage commence avec Arcane Ray** au niveau 1 (`LearnStartingAbility`) : il est lanceur de sorts, et ses orbes seuls ne retiennent pas une foule. Les autres héros commencent sans compétence. En simulation, ce sort de départ ne change pas la survie du mage (5:04 / 4:28 / 4:02 au lieu de 5:13 / 4:26 / 4:00, dans le bruit ; Fire Rain ou Frost Nova pareil) : il sert le plaisir de jeu dès la première minute, pas l'équilibrage.

Dans le HUD, les trois emplacements `A` `Z` `E` sont toujours affichés, à côté de la case Sprint, avec la barre de mana au-dessus. Un emplacement vide montre un **cadenas** jusqu'à ce qu'une compétence y soit apprise. **Un sort en cours brille** (étape 53) : tant que le sort dure, ou l'effet qu'il a laissé sur le héros (Eagle Eye, Retribution, les épines de la Taunt, la barrière de Rampart, le vol de vie de Crimson Moon, la garde de Counter Stance), son cadre devient doré, un halo doré pulse autour et deux étincelles en font le tour.

Formes de zone :
- **autour** du joueur, un cercle ;
- **rayon** : une ligne de 40 px de large (`ABILITY_BEAM_WIDTH`) qui traverse tous les ennemis alignés, tirée vers l'ennemi (dans les 700 px) qui en aligne le plus derrière lui ;
- **ciblée** : un cercle posé sur l'ennemi (dans les 700 px) qui a le plus d'ennemis autour de lui, et qui ne suit pas le joueur ;
- **projectile** : un cercle qui part du joueur et avance au sol, vers le côté de l'ennemi le plus proche ;
- **clone** : un double spectral du joueur fonce vers l'ennemi le plus proche et s'arrête au premier ennemi à 30 px (`CLONE_REACH`), ou à sa cible ; il ne frappe, autour de lui, qu'une fois arrêté ;
- **demi-cercle** (étape 56) : un cercle autour du joueur, limité au côté qui compte le plus d'ennemis ;
- **bande de sol** (étape 56) : une bande qui part du joueur vers le côté le plus chargé, sur toute la longueur du sort et 120 px au-dessus et au-dessous de son centre (`EARTHBREAKER_HEIGHT`).

Un rayon ou une zone vise donc là où il touche **le plus d'ennemis**, à égalité le plus proche : une chauve-souris isolée n'attire plus le sort loin d'un groupe. **Une flèche tenue** (gauche ou droite) au lancer limite la visée à ce côté. Sans ennemi à portée, un sort visé part devant le joueur. Le joueur se tourne vers sa cible.

**Épéiste**, un samouraï (cinq sorts depuis l'étape 56, sans Dash) :

| Compétence | Mana | Recharge | Zone | Dégâts | Effet |
|---|---|---|---|---|---|
| Wind Slash | 30 | 6 s | Projectile, cercle de 70 px | 100 % toutes les 0,2 s | Une **tornade** part au sol à 450 px/s pendant 1,2 s (environ 540 px), frappe et repousse ce qu'elle traverse |
| Phantom Dance | 40 | 9 s | Clone, cercle de 130 px | 60 % toutes les 0,15 s | Un **clone** fonce à 1 400 px/s sur l'ennemi le plus proche, puis enchaîne ses deux attaques jusqu'à la fin des 1,6 s, entouré de lames ; il s'efface ensuite |
| Iaido | 30 | 7 s | Rayon de 450 px | 300 % | **Dégainé** : une entaille d'un trait vers la ligne la plus chargée, et une ruée d'environ 300 px, invulnérable 0,3 s |
| Crimson Moon | 35 | 10 s | Demi-cercle de 260 px, du côté le plus chargé | 250 % | Étape 56. Une **entaille rouge** balaie le demi-cercle et repousse ; ensuite, pendant 5 s (`BLOOD_MOON_TIME`), son **vol de vie est doublé** (`BLOOD_MOON_STEAL`) : 1,7 % des dégâts infligés. Chaque niveau ajoute 40 % aux dégâts et à la durée. Une petite lune rouge flotte au-dessus de sa tête tant que dure le vol de vie. Effet `scythe-reap` (PVFX Foundry) teinté en rouge, icône 50 du pack |
| Counter Stance | 25 | 12 s | Sur lui, riposte sur 180 px | 150 % par riposte | Étape 56. Pendant 1,5 s (`COUNTER_TIME`), il **pare tous les coups** : aucun ne le blesse, et chacun déclenche une **riposte** qui frappe et repousse les ennemis à 180 px. Une parade lance son invulnérabilité comme un coup reçu (0,25 s), ce qui limite les ripostes. Un anneau d'acier tourne autour de lui pendant la garde, et des étincelles jaillissent à chaque parade (`parry`, PVFX Foundry). Icône 49 du pack |

Mesuré en jeu (40 dégâts) : Crimson Moon touche à 99 ; deux coups parés pendant la garde laissent la vie intacte et déclenchent chacun une riposte à 150 % (testé sur le mage) ; la tornade touche à 40, le clone s'arrête au premier ennemi en 0,08 à 0,14 s puis frappe à 24, l'Iaido frappe à 120 et fait traverser le héros de 307 à 23 px.

Le Dash qu'avait l'épéiste (ruée d'environ 330 px, invulnérable, 80 % × 3 impacts) est passé à l'archère, qui l'a échangé contre Wings à l'étape 57 (voir sa table).

**Chevalier** (cinq compétences de tank depuis l'étape 56, qui se combinent depuis l'étape 53) :

| Compétence | Mana | Recharge | Zone | Dégâts | Effet |
|---|---|---|---|---|---|
| Blade Dance | 30 | 12 s | Deux cercles de 75 px, à 75 px de chaque côté de lui | 12 % de la **robustesse** par impact, toutes les 0,4 s pendant 4 s | Étape 53, remplace Charge. Deux épées flottent à ses côtés (`BLADE_OFFSET`) et le suivent ; elles frappent en boucle vers l'extérieur, 10 impacts, 24 au départ, et repoussent un peu. Comme la Taunt, elles frappent selon la robustesse, PV max / (1 − armure). Il continue d'attaquer pendant qu'elles dansent. Épées d'Idylwild's Arsenal (CC0), arcs de coup `sword-combo` (PVFX Foundry), icône de deux épées croisées dessinée pour le jeu |
| Taunt | 30 | 12 s | Cercle de 420 px, autour | 30 % de la **robustesse** | Frappe selon la robustesse du chevalier, PV max / (1 − armure), au lieu de ses dégâts : 60 au départ (160 PV, 20 % d'armure). **Soigne** 1,5 % des PV max par ennemi attiré, 10 ennemis comptés au plus, soit 15 % (`TAUNT_HEAL`, `TAUNT_HEAL_ENEMIES`). **Attire** les ennemis touchés aux 4/5 du chemin vers lui (`TAUNT_PULL`) ; pendant 5 s, ils infligent **moitié moins** de dégâts, au contact comme par leurs tirs (`TAUNT_WEAKEN_TIME`, `TAUNT_WEAKEN_FACTOR`). Depuis l'étape 53, elle pose aussi des **épines** pendant 6 s (`THORNS_TIME`) : à chaque coup de l'aura, toutes les 0,5 s, chaque ennemi au contact du chevalier subit 10 % de sa robustesse (`THORNS_DAMAGE`), 20 au départ. Une **carapace d'épines** l'entoure tant qu'elles durent : une coque sombre translucide hérissée de pointes d'acier, une face claire et une face sombre, longues et courtes en alternance, aucune vers le sol. Elles jaillissent en 0,2 s, respirent, puis se rétractent |
| Rampart | 30 | 14 s | Cercle de 150 px, autour | 50 % | Repousse un peu et lève une **barrière** (une bulle animée autour du chevalier) qui absorbe 30 % des PV max en dégâts, pendant 6 s au plus (`RAMPART_BARRIER`, `RAMPART_TIME`). Tant qu'elle tient, elle **renvoie les spores** des champignons, dorées : chacune blesse le premier ennemi rencontré pour 20 % de la robustesse (`RAMPART_REFLECT`), 40 au départ |
| Retribution | 25 | 14 s | Sur lui | Aucun | Étape 53, remplace Pommel Strike. Pendant 6 s (`RETRIBUTION_TIME`), chaque coup encaissé, même absorbé par la barrière, ajoute **+10 % à tous ses dégâts** (`RETRIBUTION_PER_HIT`) : attaques, aura, épines et sorts, jusqu'à 10 coups, soit +100 % (`RETRIBUTION_MAX`). Une esquive ou un coup bloqué par l'objet Shield ne comptent pas. Son invulnérabilité de 0,5 s limite à deux coups par seconde. Le bonus disparaît à la fin. Chaque niveau l'allonge de 40 %, comme Eagle Eye. Au lancer, une gerbe rouge éclate sur lui (`blood-nova`) ; ensuite, des flammes rouges (`burning-aura`, PVFX Foundry) montent à ses pieds et grandissent à chaque coup, et dix losanges au-dessus de sa tête se remplissent, un par coup encaissé. Combo : Taunt attire la foule et pose les épines, Retribution transforme ses coups en dégâts |
| Earthbreaker | 30 | 12 s | Bande de sol de 450 px, du côté le plus chargé | 25 % de la **robustesse** | Étape 56. Il frappe le sol et **trois touffes de pics** jaillissent l'une après l'autre le long de la bande : les ennemis touchés sont **étourdis** 1,5 s (`EARTHBREAKER_STUN`), moins ceux qui résistent au recul ; mesuré : 1,5 s sur un ennemi à 320 px. Les ennemis à plus de 120 px au-dessus de lui y échappent. Effet `earth-spike` (PVFX Foundry), icône 51 du pack |

Pommel Strike (25 mana, 7 s, un coup de pommeau à 250 % sur 260 px qui étourdissait 2 s les ennemis touchés) a été remplacé par Retribution, et Charge (20 mana, 5 s, une ruée invulnérable d'environ 350 px à 100 % × 4) par Blade Dance, à l'étape 53.

La Taunt attire les ennemis dans l'aura du chevalier. Vérifié en jeu : un ennemi à 261 px se trouve à 29 px 0,6 s plus tard ; ses coups sont réduits de moitié (5,2) ; la barrière absorbe un coup entier de 4,1 ; un ennemi étourdi reste figé à −205 px pendant 2 s. Étape 41 : une Taunt qui attire 3 ennemis les frappe pour 60 et rend 7,2 PV ; des spores renvoyées par Rampart touchent les champignons pour 40.

**Mage** (cinq sorts depuis l'étape 55) :

| Compétence | Mana | Recharge | Zone | Dégâts | Effet |
|---|---|---|---|---|---|
| Arcane Ray | 30 | 6 s | Rayon de 700 px | 120 % × 3 impacts | Traverse tous les ennemis alignés |
| Fire Rain | 40 | 9 s | Cercle de 150 px, ciblé | 90 % × 5 impacts | Pluie de feu de 1,5 s sur le groupe le plus dense |
| Frost Nova | 30 | 10 s | Cercle de 280 px, autour | 60 % | Repousse et **ralentit** 3 s : vitesse × 0,4 (`ENEMY_SLOW_FACTOR`), ennemi teinté en bleu |
| Time Stop | 35 | 14 s | Cercle de 320 px, autour | 30 % | Sort défensif : **fige** 2,5 s les ennemis touchés (`TIME_STOP_STUN`, × la part du recul subie, 1 s pour une élite) et **efface les tirs ennemis** dans le cercle |
| Invisibility | 50 | 30 s | Sur lui | Aucun | Étape 55, à la place du Dash qu'il n'a plus. Pendant 3 s (`INVISIBILITY_TIME`), il est **invulnérable** et presque invisible (sprite à 30 % d'opacité, `INVISIBLE_ALPHA`) : les ennemis **le perdent** et vont, visent et tirent là où il a disparu (`lastSeen`), ce qui le laisse s'éloigner. Il continue d'attaquer. Chaque niveau l'allonge de 40 %, comme Eagle Eye. Au lancer, il s'efface dans un éclair violet (`blink-out`, PVFX Foundry). Icône 74 du pack |

Avec Arcane Mastery, ces dégâts sont **doublés** : Arcane Ray 240 % × 3 impacts, Fire Rain 180 % × 5, Frost Nova 120 %, Time Stop 60 %, sur la base de 100 dégâts, plus la Résonance.

**Archère** (Wings, plus quatre sorts depuis l'étape 52) :

| Compétence | Mana | Recharge | Zone | Dégâts | Effet |
|---|---|---|---|---|---|
| Wings | 35 | 15 s | Sur elle | Aucun | Étape 57, remplace le Dash. Des **ailes** s'ouvrent dans son dos et elle **monte à la verticale**, sans ruée, jusqu'à 240 px au-dessus du sol (`GLIDE_HEIGHT`, 700 px/s), invulnérable 0,3 s. Elle **vole** 3,5 s, montée comprise (`GLIDE_TIME`) : la gravité ne la tire plus, elle se déplace librement, **hors d'atteinte des ennemis au sol** (squelettes, champignons, charge du boss), pas des volants ni des spores. Pendant le vol, **chaque tir part sur les 3 ennemis les plus proches à la fois**, une flèche chacun (`FLIGHT_TARGETS`) ; avec moins d'ennemis à portée, moins de flèches. Chaque niveau allonge le vol de 40 %. Au décollage, un halo et des plumes dorées (`angel-feathers`, PVFX Foundry) ; ensuite deux ailes blanches battent sur son dos, celle du fond plus sombre (White wing de twiswist, CC0). Icône d'aile du pack, celle du Dash |
| Gravity Arrow | 25 | 10 s | Cercle de 170 px, ciblé | 30 % × 10 impacts | Une flèche plantée sur le groupe le plus dense ouvre un champ de 2,5 s qui **attire** les ennemis vers son centre : 35 % de la distance à chaque impact, toutes les 0,25 s (`GRAVITY_PULL`), et les **affaiblit** comme la Taunt (dégâts × 0,5 pendant 5 s). Une Taunt à distance, qui regroupe la foule pour Arrow Rain et les explosions. L'archère reprend ses tirs dès la flèche lancée |
| Arrow Rain | 32 | 9 s | Cercle de 170 px, ciblé | 80 % × 6 impacts | Pluie de flèches de 1,5 s sur le groupe le plus dense. Depuis l'étape 52, elle **déchire l'armure** : les ennemis touchés perdent la moitié de leur armure pendant 5 s, renouvelées à chaque impact (`SHRED_ARMOR`, `SHRED_TIME`), le premier impact compris. Ils sont teintés en orange. Le reste de l'archère en profite : flèches, explosions, Storm Arrow. Contre l'armure maximale des monstres (70 %), un ennemi déchiré n'en garde que 35 %, donc +117 % de dégâts |
| Storm Arrow | 25 | 7 s | Ennemi le plus proche, puis rebonds de 300 px au plus | 100 % par ennemi touché | Étape 52. Une flèche chargée de foudre **rebondit en chaîne** : elle frappe l'ennemi le plus proche, puis saute vers l'ennemi le plus proche du dernier touché, à 300 px au plus, sans toucher deux fois le même. Un rebond toutes les 0,08 s, 6 ennemis touchés au niveau 1, un de plus par niveau, 12 au plus (`STORM_LINKS`, `STORM_LINKS_PER_LEVEL`, `STORM_LINKS_MAX`). Seuls les ennemis à l'écran comptent. Elle s'arrête quand plus personne n'est à portée. L'archère reprend ses tirs dès la flèche lancée. Un éclair relie chaque cible, une étincelle (`lightning-bolt-impact`, PVFX Foundry) éclate sur chacune |
| Eagle Eye | 25 | 14 s | Sur elle | Aucun | Pendant 5 s (`FOCUS_TIME`), **+40 % de vitesse d'attaque** (`FOCUS_ATTACK_SPEED`) et **+50 points de dégâts critiques** (`FOCUS_CRIT_DAMAGE`), 250 % au départ. Chaque niveau l'allonge de 40 % au lieu d'ajouter des dégâts : 7 s au niveau 2, 9 s au niveau 3. Le panneau de stats n'affiche pas ce bonus |

Piercing Arrow (25 mana, 5 s, une flèche de 900 px à 300 % qui traversait tous les ennemis alignés) a été remplacée par Gravity Arrow à l'étape 49.

Les compétences peuvent être critiques : avec les 200 % de l'archère, un impact critique d'Arrow Rain fait 160 %. Elles ne déclenchent pas Explosive Arrows, réservé aux flèches automatiques.

Les dégâts sont en pourcentage de ceux de l'attaque. Chaque niveau de compétence ajoute 40 % (`ABILITY_LEVEL_BONUS`).

Tous les 10 niveaux (`ABILITY_LEVELS`), après l'amélioration habituelle, 3 compétences différentes sont proposées :
- **déjà possédée** : elle gagne un niveau ;
- **nouvelle, avec un emplacement libre** : elle s'y place ;
- **nouvelle, emplacements pleins** : elle remplace celle de votre choix et repart au niveau 1.

### Modèle pour une nouvelle compétence

Une ligne à ajouter au tableau `ABILITIES` de `src/ability.cpp` (forme, animation, couleur, mana, recharge, durée, intervalle, rayon, dégâts, recul, ralentissement, vitesse de la ruée, de la tornade ou du clone, invulnérabilité, effet : aucun, attirer et affaiblir, barrière, étourdir ou arrêt du temps, et effet animé : sa planche dans `src/vfx.cpp`), son icône dans `assets/icons/` et son nom de fichier dans `ICON_PATHS` **à la même position**, puis une ligne ci-dessus.

## Progression

### XP

- Un ennemi tué lâche un **cristal** de 1 à 3 XP selon son type (`*_XP`, voir [Mobs](#mobs)), qui tombe au sol à 300 px/s.
- Il est ramassé quand il entre dans le rayon de ramassage, mesuré depuis le centre du joueur.
- Un cristal ne disparaît jamais. Au-delà de 256 cristaux au sol, l'XP s'ajoute au cristal le plus proche : elle n'est jamais perdue.

Coût d'un niveau : `XP_BASE + XP_GROWTH × (niveau − 1)`, soit 2 de plus à chaque niveau.

| Niveau | 1→2 | 2→3 | 3→4 | 4→5 | 5→6 | 6→7 | 7→8 | 8→9 | 9→10 |
|---|---|---|---|---|---|---|---|---|---|
| XP requise | 5 | 7 | 9 | 11 | 13 | 15 | 17 | 19 | 21 |
| Total | 5 | 12 | 21 | 32 | 45 | 60 | 77 | 96 | 117 |

Le gain d'XP (Wisdom) multiplie l'XP de chaque cristal.

L'XP en trop est conservée. Si elle suffit pour plusieurs niveaux, les choix s'enchaînent.

### Améliorations

À chaque niveau, **3 améliorations différentes** sont tirées au hasard, toutes avec la même chance.

| Amélioration | Effet par niveau | Constante | Limite |
|---|---|---|---|
| Strength | +25 % de dégâts (+10) | `UPGRADE_DAMAGE` | Aucune |
| Attack Haste | Vitesse d'attaque ÷ 0,91, soit environ +10 % | `UPGRADE_ATTACK_FACTOR` | 10 coups/s, atteint à la 11ᵉ |
| Agility | +5 % de vitesse, +20 points d'esquive, recharge du sprint −0,6 s | `UPGRADE_SPEED`, `UPGRADE_DODGE` | Esquive au plafond du héros (40 / 20 / 80 / 0 %), vitesse sans limite, recharge du sprint 3 s |
| Vitality | +25 PV max (et soigne 25 PV), +0,4 PV/s (sans effet pour l’épéiste, qui ne régénère pas) | `UPGRADE_MAX_HEALTH`, `UPGRADE_REGEN` | Aucune |
| Wisdom | +30 % d'XP, +50 px de ramassage | `UPGRADE_XP_GAIN`, `UPGRADE_PICKUP_RADIUS` | Aucune |
| Ability Haste | Recharge × 0,88, soit environ +14 % de vitesse, +1,5 mana/s | `UPGRADE_COOLDOWN`, `UPGRADE_MANA_REGEN` | Recharge × 0,4 (`COOLDOWN_MIN`) |
| Precision | +10 points de chance de critique, +25 points de dégâts critiques | `UPGRADE_CRIT_CHANCE`, `UPGRADE_CRIT_DAMAGE` | Plafonds du héros : chance 60 / 75 / 90 / 60 %, dégâts 225 / 250 % / aucun / 225 % |
| Armor | +10 points d'armure | `UPGRADE_ARMOR` | 50 % (`ARMOR_MAX`), atteint en 3 choix par l'épéiste |

Ability Haste n'est proposée qu'à partir de la première compétence, donc dès le début pour le mage.

À l'écran, chaque amélioration prise est une **icône** en pixel art (×2) avec son niveau sur un fond sombre ; ×3 dans le menu de niveau. Le détail en pourcentage, par rapport au départ, n'apparaît que dans le menu de niveau.

Équilibrage (simulation, 7 améliorations, avant Armor, compétences et vol de vie compris) : renoncer à une amélioration change la survie de −13 % à +9 %, sauf Ability Haste (+36 % sans elle, mais le robot lance ses compétences au hasard : à vérifier en jouant). Tout miser sur une seule coûte de 8 à 18 %. **Varier paie.**

Une amélioration arrivée à sa limite n'est plus proposée.

### Coffres et objets

Chaque **élite** et chaque **boss** laisse un **coffre** en mourant, en plus de sa gemme : une boîte en bois cerclée d'or, de 48 px (`CHEST_SIZE`), avec un halo doré. Elle tombe au sol comme les cristaux et s'ouvre quand le héros passe à portée de ramassage (la même que pour les cristaux). Le jeu se fige et propose **3 objets**, touches `1`, `2` ou `3`. Plusieurs coffres touchés à la suite s'ouvrent l'un après l'autre, avant les passages de niveau en attente. Au plus 8 coffres au sol (`MAX_CHESTS`) : au-delà, le coffre s'ouvre tout de suite.

| Objet | Effet | Constante |
|---|---|---|
| Élixir (Elixir) | Immédiat : +15 % de PV max, et soigne d'autant, comme Vitality | `ELIXIR_HEALTH` |
| Bombe (Bomb) | Immédiat : frappe chaque ennemi à l'écran pour 10 × les dégâts d'attaque, armure et réduction finale comprises, avec un flash blanc de 0,3 s. Le boss y survit ; ses coups peuvent être critiques et soignent l'épéiste comme les autres | `BOMB_DAMAGE`, `BOMB_FLASH_TIME` |
| Bouclier (Shield) | Gardé toute la partie : bloque **entièrement** un coup, puis se recharge 20 s. Chaque bouclier en plus divise l'attente : 10 s avec deux, 6,7 s avec trois. Prêt, il entoure le héros d'une bulle bleue. Il passe avant l'esquive, et le coup bloqué déclenche l'invulnérabilité habituelle | `SHIELD_COOLDOWN` |
| Pierre à aiguiser (Whetstone) | Gardée toute la partie : +20 % de dégâts contre les élites et les boss, attaques et compétences. Chaque pierre en plus ajoute 20 points : +40 % avec deux | `WHETSTONE_DAMAGE` |
| Sablier (Hourglass) | Immédiat : recharges des compétences ×0,85, jusqu'au même plancher qu'Ability Haste (×0,4) : arrivées à ce plancher, Ability Haste n'est plus proposée | `HOURGLASS_COOLDOWN`, `COOLDOWN_MIN` |

Le menu tire 3 objets différents parmi les 5, au hasard. L'Aimant (ramasser tous les cristaux de la carte) a été retiré à l'étape 48.

Simulation à l'étape 36, avec l'Aimant (survie médiane bon / moyen / faible, objet pris au hasard) : épéiste 361 / 631 / 900 s (347 / 616 / 900 sans coffres), mage 563 / 416 / 357 s (514 / 381 / 330), archère 519 / 442 / 369 s (438 / 415 / 360).

### Succès

Étape 58. Quarante succès, chacun avec son icône, gardés d'un lancement à l'autre. Ils se débloquent **pendant la partie**, dès que la condition est atteinte, même si la run est ensuite abandonnée : une bannière glisse sous le chronomètre (icône, « Achievement unlocked », nom) pendant 3 s (`ACH_BANNER_TIME`) avec le son de montée de niveau ; plusieurs succès d'un coup passent l'un après l'autre.

Ils sont voulus **difficiles** : chaque seuil a été réglé au simulateur pour rester hors de portée de la plupart des parties. Sur 60 parties par héros et par robot (bon / moyen), en comptant chaque partie seule : pour l'épéiste, le mage et le chevalier, aucun succès ne dépasse 25 % des parties (Bloodthirsty 25 %, Warlord's Fall et Silence the Summoner 21 % pour le mage), la plupart restent à 0 %. L'archère, la plus forte aujourd'hui, en débloque plus : Archer Veteran, Slayer, Warlord's Fall, Silence the Summoner, Ascended et Timeless dans 65 à 73 % des parties, Transcendent dans 51 à 56 %, Archer Master dans 33 à 46 %. Aucun robot n'atteint Last Night, Purist, Ascetic ni Devastator (le robot lance ses sorts et ramasse les coffres sans choisir). **Depuis le rééquilibrage de l'étape 59** (parties visées à 12 min), ces mesures datent : les Veteran tombent dans 35 à 73 % des parties de leur héros, Bloodthirsty, Resonant, Timeless, Warlord's Fall et Silence the Summoner dans 40 à 78 % pour certains héros, les Master dans 15 à 31 %. Les seuils sont à revoir (feuille de route). Les seuils seront à revoir après le rééquilibrage des classes.

| Succès | Condition | Constante |
|---|---|---|
| Swordsman Veteran, Wizard Veteran, Archer Veteran, Knight Veteran | Survivre 10 min avec ce héros | `ACH_VETERAN_TIME` |
| Swordsman Master, Wizard Master, Archer Master, Knight Master | Survivre 15 min avec ce héros | `ACH_MASTER_TIME` |
| Last Night | Survivre 20 min avec n'importe quel héros | `ACH_LAST_NIGHT_TIME` |
| Untouchable | Survivre les 4 premières minutes sans perdre de PV | `ACH_UNTOUCHED_TIME` |
| Purist | Survivre les 5 premières minutes sans lancer de sort | `ACH_PURIST_TIME` |
| Ascetic | Survivre 10 min sans ouvrir de coffre | `ACH_ASCETIC_TIME` |
| Slayer | 2 000 ennemis tués dans une run | `ACH_RUN_KILLS` |
| Massacre | 4 000 ennemis tués dans une run | `ACH_MASSACRE_KILLS` |
| Exterminator | 25 000 ennemis tués, toutes runs cumulées | `ACH_TOTAL_KILLS` |
| Annihilator | 100 000 ennemis tués, toutes runs cumulées | `ACH_ALL_KILLS` |
| Warlord's Fall | Tuer le Goblin Warlord | |
| Warlord Slayer | Tuer 2 Goblin Warlords dans une run | `ACH_WARLORDS` |
| Silence the Summoner | Tuer 25 Evil Wizards dans une run | `ACH_RUN_SUMMONERS` |
| Witch Hunter | 1 000 Evil Wizards tués, toutes runs cumulées | `ACH_SUMMONERS` |
| Elite Hunter | 100 élites tuées, toutes runs cumulées | `ACH_ELITES` |
| Giant Slayer | 8 élites tuées dans une run | `ACH_RUN_ELITES` |
| Treasure Hunter | 50 coffres ouverts, toutes runs cumulées | `ACH_CHESTS` |
| Close Call | Tomber sous 10 % des PV, puis remonter à fond dans la même run | `ACH_CLOSE_CALL` |
| Bloodthirsty | Remplir la Rage de l'épéiste : 1 000 charges | `RAGE_MAX` |
| Resonant | 50 charges de Résonance avec le mage | `ACH_RESONANCE` |
| Sky Hunter | 1 000 ennemis tués pendant le vol de l'archère (Wings), toutes runs cumulées | `ACH_FLIGHT_KILLS` |
| Unbreakable | Remplir la Retribution du chevalier : 10 coups encaissés | `RETRIBUTION_MAX` |
| Ascended | Atteindre le niveau 50 | `ACH_LEVEL` |
| Transcendent | Atteindre le niveau 100 | `ACH_HIGH_LEVEL` |
| Spell Master | Un sort au niveau 5 | `ACH_SPELL_LEVEL` |
| Archmage | Un sort au niveau 8 | `ACH_ARCHMAGE_LEVEL` |
| Full Arsenal | Les trois sorts au niveau 3 ou plus en même temps | `ACH_ARSENAL_LEVEL` |
| Timeless | Descendre la recharge des sorts à son plancher (×0,4) | `COOLDOWN_MIN` |
| Bulwark | Garder 3 Boucliers en même temps | `ACH_KEPT_ITEMS` |
| Razor's Edge | Garder 3 Pierres à aiguiser en même temps | `ACH_KEPT_ITEMS` |
| Devastator | Infliger 10 000 dégâts en un seul coup | `ACH_BIG_HIT` |
| Devoted | Jouer 100 runs | `ACH_RUNS` |
| Night Owl | Survivre 600 min, toutes runs cumulées | `ACH_PLAY_MINUTES` |
| Collector | Débloquer les 39 autres | |

**Écran des succès** : ouvert par le bouton Achievements de l'écran titre ou de la pause, la partie reste figée derrière. Deux pages de vingt cartes (4 colonnes, 5 lignes, une ligne par thème), `←` `→` pour changer de page, avec le compte débloqué en haut à droite. Une carte débloquée montre son icône en couleur, un cadre doré et sa date ; une carte verrouillée montre l'icône grisée sous un cadenas. Les succès cumulés (Exterminator, Annihilator, Witch Hunter, Elite Hunter, Sky Hunter, Treasure Hunter, Devoted, Night Owl, Collector) ont une barre de progression, qui compte aussi la run en cours.

**Sauvegarde** : `achievements.txt`, à côté de l'exécutable, garde les compteurs cumulés (ennemis, élites, ennemis tués en vol, coffres, Evil Wizards, runs, secondes survécues) et la date de chaque succès débloqué. Les compteurs d'une run s'y ajoutent quand elle se termine : mort, `R`, `C` ou fermeture du jeu. Supprimer ce fichier remet les succès à zéro.

## Mobs

Quatre types, décrits par un tableau (`ENEMY_TYPES` dans `src/enemy.cpp`) et leurs constantes (`BAT_*`, `EYE_*`, `SKELETON_*`, `MUSHROOM_*`). Les nouveaux types arrivent au fil de la partie, puis se mêlent aux chauves-souris. S'y ajoutent des **élites** (copies renforcées d'un mob, toutes les 90 s) et un **boss**, le Goblin Warlord (toutes les 5 min).

### Règles communes
- **PV** : valeur de la fiche à l'apparition, ± 30 %, doublés toutes les 110 s de partie (`ENEMY_HEALTH_VARIATION`, `ENEMY_HEALTH_DOUBLING`).
- **Dégâts** (contact et spores) : valeur de la fiche, doublés toutes les 240 s de partie (`ENEMY_DAMAGE_DOUBLING`).
- **Vitesse** : valeur de la fiche ± 30 % (`ENEMY_SPEED_VARIATION`), tirée à l'apparition. Même l'œil le plus rapide reste plus lent que les héros : fuir est toujours possible.
- **Armure** : +10 points par minute de partie à l'apparition, jusqu'à 70 % à 7 min (`ENEMY_ARMOR_PER_MINUTE`, `ENEMY_ARMOR_MAX`). Elle réduit tous les dégâts reçus, coups critiques, compétences et explosions comprises, et donc aussi le vol de vie de l'épéiste. Les chiffres de dégâts affichés sont ceux après l'armure. Montée prudente : de futurs mini-boss et boss s'y ajouteront.
- **Réduction des dégâts finaux** : à partir de 5 min de partie, les nouveaux mobs bloquent en plus une part des dégâts qui passent l'armure. Elle comble la moitié de l'écart avec 95 % toutes les 5 min (`ENEMY_REDUCTION_START`, `ENEMY_REDUCTION_HALF_TIME`, `ENEMY_REDUCTION_MAX`). Elle freine le vol de vie de fin de partie et empêche les parties sans fin ; une future pénétration d'armure ne la traversera pas.

| Apparition à | Armure | Réduction finale | Part des dégâts qui passe |
|---|---|---|---|
| 3:00 | 30 % | 0 % | 70 % |
| 5:00 | 50 % | 0 % | 50 % |
| 7:00 | 70 % | 23 % | 23 % |
| 10:00 | 70 % | 48 % | 16 % |
| 15:00 | 70 % | 71 % | 8,6 % |
| 20:00 | 70 % | 83 % | 5,1 % |
| 25:00 | 70 % | 89 % | 3,3 % |
| 30:00 | 70 % | 92 % | 2,4 % |

- **Contact** : un mob blesse le joueur tant qu'il le touche, sans mourir.
- **Point visé** : chaque mob vise un point légèrement décalé du joueur (± 40 px, `ENEMY_AIM_SPREAD`), pour ne pas tous s'empiler.
- **Volants** : ils traversent les autres mobs, en ligne droite vers le joueur, et ne descendent pas sous le sol. **Marcheurs** (squelette, champignon, invocateur, boss) : ils restent au sol et n'avancent qu'à l'horizontale ; sauter par-dessus les évite. Ils se poussent entre eux pour ne pas s'empiler : deux marcheurs gardent au moins 80 % de la somme de leurs rayons entre leurs centres (`ENEMY_GROUND_SPACING`), le plus gros bouge moins. Face à un joueur immobile, ils forment une file au lieu d'un tas.
- Tous sont repoussés par l'épée et les compétences, ralentis par Frost Nova, teintés en rouge quand ils sont touchés, en orange quand Arrow Rain a déchiré leur armure.

### Apparition
Chaque apparition tire un type parmi ceux déjà arrivés, selon son poids (`*_UNLOCK`, `*_WEIGHT`).

| Type | Arrive à | Poids | Part des apparitions après 4:00 |
|---|---|---|---|
| Chauve-souris | 0:00 | 6 | 46 % |
| Œil volant | 1:00 | 3 | 23 % |
| Squelette | 2:00 | 2 | 15 % |
| Champignon | 3:00 | 1 | 8 % |
| Invocateur | 4:00 | 1 | 8 % |

Les chauves-souris invoquées s'ajoutent à ces apparitions.

### Fiche : chauve-souris

![Chauve-souris](assets/sprite-sheets/bat.png)

| Stat | Valeur | Constante |
|---|---|---|
| PV | 50 | `BAT_HEALTH` |
| Dégâts au contact | 10 | `BAT_DAMAGE` |
| Vitesse | 140 px/s (98 à 182) | `BAT_SPEED` |
| Hitbox | Cercle de 20 px | `BAT_RADIUS` |
| Butin | 1 XP | `BAT_XP` |

**Moveset**
- **Poursuite aérienne** : vole droit vers le joueur. Pas d'attaque à distance.

**Apparition** : dès le début. **Sprite** : `bat.png`, MoikMellah, CC0.

### Fiche : œil volant (rapide et fragile)

![Œil volant](assets/sprite-sheets/flying-eye.png)

| Stat | Valeur | Constante |
|---|---|---|
| PV | 25 | `EYE_HEALTH` |
| Dégâts au contact | 7 | `EYE_DAMAGE` |
| Vitesse | 220 px/s (154 à 286) | `EYE_SPEED` |
| Hitbox | Cercle de 20 px | `EYE_RADIUS` |
| Butin | 1 XP | `EYE_XP` |

**Moveset**
- **Poursuite aérienne** rapide, comme la chauve-souris : il rattrape un joueur qui s'arrête, meurt en un ou deux coups.

**Apparition** : à partir de 1:00. **Sprite** : `flying-eye.png`, Monsters Creatures Fantasy, LuizMelo, CC0.

### Fiche : squelette (lent et résistant)

![Squelette](assets/sprite-sheets/skeleton.png)

| Stat | Valeur | Constante |
|---|---|---|
| PV | 150 | `SKELETON_HEALTH` |
| Dégâts au contact | 12 | `SKELETON_DAMAGE` |
| Vitesse | 70 px/s (49 à 91) | `SKELETON_SPEED` |
| Hitbox | Cercle de 30 px | `SKELETON_RADIUS` |
| Butin | 3 XP | `SKELETON_XP` |

**Moveset**
- **Marche** vers le joueur, au sol. Se contourne en sautant ; bloque le passage quand ils sont plusieurs.

**Apparition** : à partir de 2:00. **Sprite** : `skeleton.png`, Monsters Creatures Fantasy, LuizMelo, CC0.

Plus d'XP le rend trop rentable : avec 4 XP, jusqu'à 42 % des parties simulées de l'épéiste deviennent sans fin.

### Fiche : champignon (tireur)

![Champignon](assets/sprite-sheets/mushroom.png)

| Stat | Valeur | Constante |
|---|---|---|
| PV | 75 | `MUSHROOM_HEALTH` |
| Dégâts au contact et par spore | 6 | `MUSHROOM_DAMAGE` |
| Vitesse | 100 px/s (70 à 130) | `MUSHROOM_SPEED` |
| Hitbox | Cercle de 24 px | `MUSHROOM_RADIUS` |
| Butin | 2 XP | `MUSHROOM_XP` |

**Moveset**
- **Garde ses distances** : marche au sol, recule quand le joueur est à moins de 300 px, se rapproche au-delà de 450 px, et s'arrête entre les deux (`SHOOTER_RANGE_MIN`, `SHOOTER_RANGE_MAX`).
- **Spore** : toutes les 3,5 s (`SHOOTER_RELOAD`), si le joueur est à moins de 650 px (`SHOOTER_FIRE_RANGE`), s'arrête et prend son élan : 0,5 s plus tard (`SHOOTER_WINDUP`), il lance une spore rouge droit vers la position du joueur à cet instant, à 320 px/s (`ENEMY_SHOT_SPEED`). Elle disparaît au premier contact, au sol ou après 3 s. **Pour l'esquiver** : sauter, ou s'écarter de sa trajectoire. Les attaques du joueur ne la détruisent pas.

**Apparition** : à partir de 3:00. **Sprite** : `mushroom.png`, Monsters Creatures Fantasy, LuizMelo, CC0.

### Fiche : élite

Un mob ordinaire tiré comme une apparition normale (chauve-souris comprise), en version renforcée : plus grand, teinté d'or, avec une petite barre de PV dorée au-dessus de lui.

| Stat | Valeur | Constante |
|---|---|---|
| PV | 12 × ceux du mob au même moment | `ELITE_HEALTH` |
| Dégâts (contact et spores) | 1,5 × | `ELITE_DAMAGE` |
| Taille (sprite et hitbox) | 1,5 × | `ELITE_SIZE` |
| Recul subi | 40 % | `ELITE_STAGGER` |
| Butin | 10 XP, grosse gemme dorée, et un [coffre](#coffres-et-objets) | `ELITE_XP` |

**Moveset** : celui de son type.

**Apparition** : une à 1:30, puis toutes les 90 s (`ELITE_FIRST`, `ELITE_INTERVAL`). Elle attend une place libre si 200 ennemis sont déjà là, et ne disparaît jamais en s'éloignant.

### Fiche : boss, Goblin Warlord

![Goblin Warlord](assets/sprite-sheets/goblin.png)

| Stat | Valeur | Constante |
|---|---|---|
| PV | 2500, avec les règles communes : environ 16 500 à 5:00 | `BOSS_HEALTH` |
| Dégâts au contact | 20, avec les règles communes : 48 à 5:00 | `BOSS_DAMAGE` |
| Vitesse | 90 px/s (63 à 117) | `BOSS_SPEED` |
| Hitbox | Cercle de 55 px, sprite deux fois plus haut que le héros | `BOSS_RADIUS` |
| Recul subi | 10 % | `BOSS_STAGGER` |
| Butin | 40 XP, grosse gemme dorée, et un [coffre](#coffres-et-objets) | `BOSS_XP` |

**Moveset**
- **Marche** vers le joueur, au sol.
- **Charge** : toutes les 6 s (la première 3 s après son arrivée), si le joueur est à moins de 700 px à l'horizontale (`BOSS_CHARGE_RELOAD`, `BOSS_CHARGE_RANGE`). Il s'arrête et clignote en orange pendant 0,8 s (`BOSS_CHARGE_WINDUP`), puis fonce 0,8 s à 700 px/s, environ 560 px, vers le côté où était le joueur (`BOSS_CHARGE_TIME`, `BOSS_CHARGE_SPEED`). Frost Nova ne ralentit pas la course. Elle blesse comme un contact. **Pour l'esquiver** : sauter par-dessus (le saut dépasse sa hitbox), courir ne suffit pas.

**Apparition** : à 5:00, puis toutes les 5 min (`BOSS_FIRST`, `BOSS_INTERVAL`). Un seul boss à la fois : le suivant attend la mort du précédent. À son arrivée, son nom s'affiche en grand pendant 3 s (`BOSS_BANNER_TIME`) ; tant qu'il vit, sa barre de PV et son nom restent en haut de l'écran. Il ne disparaît jamais en s'éloignant.

**Sprite** : `goblin.png`, Monsters Creatures Fantasy, LuizMelo, CC0.

**Simulation** (médiane de survie, robot bon / moyen / faible) : épéiste 5:52 / 11:46 / 18:39, mage 4:35 / 4:20 / 4:01. Élites et boss coûtent de 10 à 40 s ; la plupart des parties du mage finissent avant le boss.

### Fiche : invocateur (Evil Wizard)

![Invocateur](assets/sprite-sheets/evil-wizard.png)

| Stat | Valeur | Constante |
|---|---|---|
| PV | 120 | `SUMMONER_HEALTH` |
| Dégâts au contact | 10 | `SUMMONER_DAMAGE` |
| Vitesse | 90 px/s (63 à 117) | `SUMMONER_SPEED` |
| Hitbox | Cercle de 28 px | `SUMMONER_RADIUS` |
| Butin | 4 XP | `SUMMONER_XP` |

**Moveset**
- **Garde ses distances** comme le champignon : recule sous 300 px, se rapproche au-delà de 450 px, s'arrête entre les deux.
- **Invocation** : toutes les 6 s (`SUMMON_RELOAD`, la première 3 s après son arrivée), si le joueur est à moins de 650 px, il s'arrête et lève sa flamme : 0,4 s plus tard (`SUMMON_WINDUP`), 3 chauves-souris (`SUMMON_COUNT`) apparaissent autour de lui, jusqu'à 60 px de côté et au-dessus (`SUMMON_SPREAD`). Ce sont des chauves-souris normales, aux PV du moment, mais **sans XP ni cristal** : seul l'invocateur rapporte. **Pour s'en débarrasser** : aller le tuer, ses chauves-souris restent.
- Un invocateur élite invoque des chauves-souris normales.

**Apparition** : à partir de 4:00. **Sprite** : `evil-wizard.png`, Evil Wizard, LuizMelo, CC0.

**Simulation** (médiane de survie, robot bon / moyen / faible) : épéiste 5:47 / 10:16 / 15:00+, comme sans lui ; mage 5:13 / 4:26 / 4:00 contre 5:31 / 4:32 / 4:00 sans lui. Quand ses chauves-souris rapportaient de l'XP, il rendait le jeu plus facile (épéiste moyen 13:13 au lieu de 10:21).

### Animations
Les monstres du pack jouent cinq animations, la chauve-souris n'a que son vol :

| Animation | Quand |
|---|---|
| Déplacement | En mouvement (vol, marche, course) |
| Repos | Squelette, champignon ou invocateur arrêté |
| Attaque | Au contact du joueur ; lancer de spore pour le champignon (l'élan de 0,5 s, puis la fin du geste) ; invocation pour l'invocateur |
| Coup reçu | 0,25 s après chaque coup (`ENEMY_HURT_TIME`), en plus du flash rouge |
| Charge (boss) | Clignote en orange pendant l'élan, puis déplacement accéléré |
| Mort | 0,7 s (`ENEMY_DEATH_TIME`) : le corps joue sa chute, s'efface, et un volant tombe au sol. Un corps ne gêne plus rien et ne compte plus comme ennemi |

Les animations ne changent rien au jeu, sauf l'élan du champignon et de l'invocateur.

### Modèle pour un nouveau mob

```markdown
### Fiche : <nom>
| Stat | Valeur | Constante |
|---|---|---|
| PV | | |
| Dégâts | | |
| Vitesse | | |
| Hitbox | | |
| Butin | | |

**Moveset**
- **<attaque>** : déclenchement, portée, dégâts, temps de recharge, comment l'esquiver.

**Apparition** : à partir de quel moment, fréquence.
**Sprite** : fichier, auteur, licence (à ajouter aussi aux crédits du README).
```

## Vagues

- Les ennemis apparaissent **hors écran**, à 60 px du bord : à gauche, à droite ou en haut (volants seulement), à chances égales. Leur type est tiré à chaque apparition (voir [Mobs](#mobs)).
- Ils arrivent **un par un**, à un débit qui augmente sans palier et de plus en plus vite : `0,5 + 0,003 × t + 0,00002 × t²` ennemis par seconde (`t` en secondes).

| Temps | Ennemis par seconde |
|---|---|
| 0:00 | 0,5 |
| 1:00 | 0,8 |
| 2:00 | 1,1 |
| 3:00 | 1,7 |
| 5:00 | 3,2 |
| 8:00 | 6,5 |
| 10:00 | 9,5 |

- **Plafond** : 200 ennemis en même temps (`MAX_ENEMIES`). Au-delà, les apparitions sont ignorées jusqu'à ce qu'une place se libère.
- **Recyclage** : un ennemi à plus de 1500 px disparaît, sans donner d'XP. Pas les élites ni le boss.
- **Élites et boss** : en plus de ce débit, une élite toutes les 90 s et un boss toutes les 5 min (voir leurs fiches).

Réglages : constantes `SPAWN_*` et `ENEMY_DESPAWN_DISTANCE`.

## Monde et affichage

- Sol plat et infini, caméra centrée sur le joueur horizontalement. Décor : un **cimetière de nuit** sous une lune rose, en 4 couches de parallaxe : ciel et lune (5 % de la vitesse du joueur), montagnes (20 %), cimetière (50 %), et une bande d'herbe et de terre qui défile avec le sol (100 %). L'herbe est à la hauteur du sol du jeu. Voir `readme.md` pour l'auteur.
- **En haut à gauche** : barre de PV, badge du passif, barre d'XP, niveau, puis les icônes des améliorations choisies. **En bas au centre**, dès la première compétence : mana et 3 emplacements : icône de la compétence (grisée si le mana manque), niveau sur un fond sombre, nom, recharge qui se vide. Les icônes des compétences et des passifs sont des images en pixel art (étape 47, pack CC0 de frosty_rabbid, voir `readme.md`), agrandies ×2 dans les emplacements et sur le badge du passif, ×3 dans le menu des compétences, pour garder des pixels nets. À leur gauche, toujours affiché : la case du sprint (`Shift`, icône en pixel art, dorée pendant le sprint, grise et voilée pendant la recharge). Les améliorations, le sprint et les objets du coffre utilisent le même pack depuis l'étape 48. **En haut au centre** : chronomètre (mm:ss, puis h:mm:ss après une heure), suivi du **nombre d'ennemis tués**.
- **Dégâts** : un nombre s'envole de chaque ennemi touché. Les coups rapprochés (0,4 s) sur un même ennemi s'additionnent et le nombre grossit. **Seul le critique a une couleur** (orange, avec « ! ») ; un coup qui tue est un peu plus gros. 48 nombres au maximum, les plus anciens cèdent leur place (`MAX_POPUPS`, `POPUP_*`). Avant l'étape 11, l'orange signalait 3 coups fusionnés et le doré un coup fatal, ce qui ressemblait à des critiques.
- **Panneau de stats** : toutes les stats et la valeur du passif, en colonne à droite. Affiché pendant les choix (niveau, compétence, remplacement), sinon en maintenant `TAB`.
- **Ennemi touché** : teinté en rouge pendant 0,12 s (`ENEMY_FLASH_TIME`).
- Les rectangles vert, rouge et bleu sont des repères de débogage (sprite, hitbox, sol), masqués par défaut et affichés avec `F1`.
- Le décor revient à sa position de départ à chaque nouvelle partie.
- **Animations de l'interface** (étape 42, affichage seulement, réglages en tête de `src/ui.cpp`) :
  - Menus (niveau, compétence, remplacement, coffre, choix du héros, pause) : le fond s'assombrit en fondu (0,25 s), le titre apparaît en grossissant avec un léger rebond (0,35 s), les cartes montent de 70 px l'une après l'autre (0,07 s d'écart), sous un éclat blanc qui s'efface. Des **rayons dorés** tournent derrière « LEVEL UP », « NEW ABILITY » et « CHEST ». Des menus enchaînés gardent le fond sombre.
  - Après un choix, son nom monte sous le chronomètre et s'efface en 1,6 s : l'amélioration et son niveau en doré, la compétence en violet, l'objet en orange.
  - À chaque niveau, deux **anneaux dorés** s'élargissent autour du héros, « Level » grossit en doré et la barre d'XP repart de zéro.
  - **Barre de PV** : la vie perdue reste un instant en clair (0,4 s) puis se résorbe ; un **bouclier** (Arcane Ward du mage, barrière de Rampart du chevalier) s'ajoute en lavande à la suite de la vie, avec « +N » après les PV. Si vie et bouclier dépassent les PV max, la barre se resserre pour tout contenir ; le contour s'éclaire en vert après un soin d'au moins 0,5 % des PV max, et pulse en rouge sous 30 % des PV.
  - **Barre d'XP** : elle se remplit en douceur, parcourue d'un reflet.
  - **Récapitulatif de fin de partie** (étape 43), sous « Survived » et le record, ses lignes glissant l'une après l'autre : à gauche ennemis tués, tués par minute, dégâts infligés (sans ce qui dépasse les PV de l'ennemi), plus gros coup (tel qu'affiché), mana dépensé ; à droite dégâts encaissés, absorbés (barrière, bouclier), coups évités (esquive, objet Shield), puis les soins par source : régénération, vol de vie, aura, Taunt, montées de niveau (croissance et Vitality). Une ligne à zéro n'est pas affichée ; les grands nombres s'abrègent (123k, 1.2M).
  - **Fondus au noir** au lancement du jeu et au début de chaque partie. Le titre du jeu et « GAME OVER » apparaissent avec le même rebond. Depuis l'étape 50, les menus ont des **boutons** : celui en surbrillance est doré, marqué d'une flèche et luit doucement ; les boutons montent l'un après l'autre comme les cartes.

## Sons et musique

**Musique** : cinq morceaux chiptune de Juhani Junkala (CC0, voir `readme.md`), à 35 % du volume, sous les effets. Un seul joue à la fois, et chacun repart du début quand il commence.

| Moment | Morceau (`assets/music/`) | Durée | Boucle |
|---|---|---|---|
| Écran titre et choix du héros | « Title Screen » (`title.qoa`) | 11 s | oui |
| Partie, de 0:00 à 5:00 | « Level 1 » (`level1.qoa`) | 74 s | oui |
| Partie, à l'arrivée du premier boss (5:00) | « Level 2 » (`level2.qoa`) | 73 s | oui |
| Partie, à l'arrivée du deuxième boss (10:00) et jusqu'à la fin | « Level 3 » (`level3.qoa`) | 82 s | oui |
| Après la mort | « Ending » (`ending.qoa`) | 45 s | non, puis silence |

En pause, la musique de partie s'arrête et reprend au même endroit. Le passage d'un morceau de partie au suivant se fait en fondu enchaîné de 2 s : l'ancien baisse pendant que le nouveau monte (une pause fige aussi le fondu). Les autres changements (début de partie, mort, retour au titre) sont nets ; les moments viennent de `MUSIC_LEVEL2_TIME` et `MUSIC_LEVEL3_TIME`, calés sur `BOSS_FIRST` et `BOSS_INTERVAL`. Le chronomètre s'arrêtant pendant les choix, la musique change à 5:00 et 10:00 de partie, pas de temps réel.

Treize effets rétro 8 bits, un par événement (pack CC0 de Juhani Junkala, voir `readme.md`). Les sons fréquents sont plus faibles. Un son déjà en cours repart du début au lieu de s'empiler : dix ennemis touchés dans la même image ne font qu'un son. `M` coupe ou remet tout le son, effets et musique ; « Muted (M) » reste affiché en haut à droite tant qu'il est coupé. En pause, `←` et `→` règlent le volume général de 0 à 100 % par pas de 10 % (100 % au lancement, non sauvegardé) ; `M` le garde pour quand le son revient.

| Événement | Fichier (`assets/sounds/`) | Volume |
|---|---|---|
| Coup d'épée (épéiste) | `sfx_wpn_sword3.wav` | 50 % |
| Flèche (archère) | `sfx_weapon_singleshot2.wav` | 50 % |
| Orbe (mage) | `sfx_wpn_laser1.wav` | 40 % |
| Ennemi touché | `sfx_damage_hit2.wav` | 30 % |
| Ennemi tué | `sfx_exp_shortest_soft1.wav` | 40 % |
| Héros touché (pas sur une esquive) | `sfx_sounds_damage1.wav` | 80 % |
| Mort du héros | `sfx_deathscream_human4.wav` | 80 % |
| Saut | `sfx_movement_jump5.wav` | 50 % |
| Cristal d'XP ramassé | `sfx_coin_single3.wav` | 30 % |
| Niveau gagné (à l'ouverture du menu) | `sfx_sounds_powerup3.wav` | 60 % |
| Explosion d'une flèche critique | `sfx_exp_short_soft1.wav` | 50 % |
| Compétence lancée, Dash compris | `sfx_movement_portal5.wav` | 60 % |
| Choix dans un menu (héros, amélioration, compétence, emplacement, `R`) | `sfx_menu_select2.wav` | 50 % |

Changer un son ou la musique : remplacer le fichier, ou son nom et son volume dans `src/audio.cpp`.

## À venir

Rien de cette liste n'est dans le jeu.

- **Équilibrage** : remesurer l'utilité de chaque amélioration avec les compétences.
- **Personnages** : d'autres personnages, chacun avec son passif.
- **Joueur** : nouveaux mouvements.
- **Compétences** : beaucoup d'autres.
- Sauvegarde d'autre chose que le meilleur temps et les succès (le volume repart à 100 % à chaque lancement).

## Tenir ce document à jour

À chaque fonctionnalité, dans le même commit que le code :
1. Modifier la section concernée, ou ajouter une fiche avec le modèle de mob.
2. Vérifier chaque valeur dans `include/config.hpp`.
3. Retirer de « À venir » ce qui est fait.
4. Mettre à jour la ligne « Dernière mise à jour » et l'historique.

### Historique

| Étape | Gameplay ajouté |
|---|---|
| 1 | Sol infini, caméra, corrections de la physique |
| 2 | Run, chronomètre, redémarrage |
| 3 | PV, invulnérabilité, game over |
| 4 | Chauve-souris, vagues croissantes |
| 5 | Tir automatique, XP, niveaux, améliorations |
| 6 | Difficulté réduite et plus progressive, tir plus rapide, mobs plus lents, améliorations affichées |
| 7 | Coup d'épée avec recul, améliorations refondues, PV et dégâts des mobs croissants, XP plus rapide |
| 8 | Ennemis touchés en rouge, nombres de dégâts, icônes d'améliorations, Haste renommée Attack Haste |
| 9 | Structure des personnages, vol de vie de l'épéiste |
| 10 | Mana, 4 compétences actives, 3 emplacements, choix tous les 10 niveaux, Ability Haste |
| 11 | Coups critiques, amélioration Precision, nombres de dégâts plus lisibles, badge et description du passif |
| 12 | Icônes des compétences : flèche (Dash), tourbillon (Whirlwind), entailles (Flurry), ondes (Shockwave) |
| 13 | Le mage (tir magique, passif Arcane Burst), écran de sélection des personnages |
| 14 | Dash dans le sens de la flèche tenue ; vol de vie en part des dégâts (0,05 %, compétences comprises) ; armure (20 % pour l'épéiste) et amélioration Armor ; moins de critiques au départ (3 % et 8 %), Arcane Burst à 100 % ; panneau de stats |
| 15 | Stats de départ propres à chaque héros : épéiste solide (120 PV, 20 % d'armure), mage rapide et mortel mais fragile (70 PV, 50 dégâts, vitesse 330, 10 % d'esquive) ; profils sur les cartes de sélection ; vol de vie sur la totalité des dégâts |
| 16 | Croissance par niveau propre à chaque héros ; épéiste sans régénération ; vol de vie à 0,3 % ; mage plus offensif (55 dégâts, 10 % de critique) ; armure des monstres, +10 points par minute jusqu'à 70 % |
| 17 | Sorts du mage : Arcane Ray (rayon), Fire Rain (zone ciblée), Frost Nova (ralentissement) ; une réserve de compétences par héros |
| 18 | Trois nouveaux mobs : œil volant (rapide et fragile, 1:00), squelette (lent et résistant, au sol, 2:00), champignon (tireur de spores, 3:00) |
| 19 | Rééquilibrage : vol de vie à 0,66 %, mage à 65 dégâts, champignon à 6 dégâts ; invulnérabilité propre à chaque héros (épéiste 0,25 s) ; réduction des dégâts finaux des monstres, vers 95 % à partir de 5 min, étalée sur 20 à 30 min |
| 20 | Animations des mobs (repos, attaque, coup reçu, mort) ; élan de 0,5 s avant chaque spore ; chiffre vert du vol de vie ; croissance par niveau sur les cartes de sélection ; vol de vie à 1,25 % |
| 21 | Élites toutes les 90 s (×12 PV, ×1,5 dégâts et taille, 10 XP) ; boss Goblin Warlord toutes les 5 min, avec une charge à esquiver en sautant, une barre de PV et son nom à l'écran |
| 22 | Les mobs au sol se poussent entre eux et forment une file au lieu de s'empiler |
| 23 | Corrections : gauche et droite ensemble s'annulent, pieds jamais dans le sol à l'atterrissage, décor remis à zéro au redémarrage, repères de débogage sur `F1`, chronomètre avec les heures |
| 24 | Nouvelle héroïne, l'archère : flèches, critiques à 200 %, passif Explosive Arrows (repris du mage), sorts Piercing Arrow et Arrow Rain. Le mage devient lanceur de sorts : passif Arcane Mastery (sorts ×3, mana rendu par ses orbes), 90 PV, 80 dégâts |
| 25 | Sprint sur `Maj gauche` pour tous les héros (×1,6 pendant 1,5 s, recharge de 8 s réduite par Agility, 3 s au minimum) et sa case dans le HUD ; animation de mort jouée avant l'écran de game over |
| 26 | Animation de coup reçu des trois héros (0,3 s, visuelle seulement) ; le clignotement d'invulnérabilité atténue le héros au lieu de le cacher |
| 27 | Sons : treize effets rétro (attaques des trois héros, coups et morts, saut, ramassage, niveau, explosion, compétences, menus) et une musique chiptune en boucle pendant la partie |
| 28 | Nouveau décor : cimetière de nuit en 4 couches de parallaxe, plus en accord avec les chauves-souris, squelettes et gobelins et avec la musique |
| 29 | Pause (`Échap` : reprendre, recommencer, changer de héros, quitter) au lieu de fermer la fenêtre ; `M` coupe ou remet le son |
| 30 | Meilleur temps de chaque héros, conservé entre les lancements : affiché sur l'écran de choix et au game over (« New record! ») |
| 31 | Écran titre « Last Night » au lancement ; musiques du titre (titre et choix du héros) et de fin (après la mort) |
| 32 | La musique de partie change avec les deux premiers boss, en fondu enchaîné de 2 s : « Level 2 » à 5:00, « Level 3 » à 10:00 |
| 33 | Nouveau mob, l'invocateur (Evil Wizard, 4:00) : garde ses distances et appelle 3 chauves-souris sans XP toutes les 6 s |
| 34 | Le mage commence la partie avec Arcane Ray, régénère 2 PV/s et frappe à 100 (au lieu de 0 et 80) ; emplacements de compétence toujours affichés, cadenas sur les vides |
| 35 | L'archère régénère 2 PV/s, comme le mage ; l'écran de choix du héros ne montre plus le HUD de la partie précédente |
| 36 | Coffres : chaque élite et chaque boss en laisse un, qui propose 3 objets (Aimant, Bombe, Bouclier) |
| 37 | Nouveau héros, le chevalier (tank) : passif Bastion, +1 % d'armure par niveau et une aura de dégâts qui grandit avec les PV max ; compétences de l'épéiste ; écran de choix à 4 cartes |
| 38 | Compétences propres au chevalier : Charge, Taunt (attire et affaiblit), Rampart (barrière), Shield Bash (étourdit, renommé Pommel Strike à l'étape 39). Nouveau sprite de l'épéiste, Martial Hero (LuizMelo, CC0), dans le style des autres héros ; sa hitbox passe de 96 × 96 à 79 × 114 px |
| 39 | Samouraï : l'épéiste remplace Dash, Whirlwind, Flurry et Shockwave par Wind Slash (tornade), Phantom Dance (clone) et Iaido (dégainé), avec des effets animés (PVFX Foundry, CC0) ; son attaque reprend pendant la tornade et le clone. Chevalier : Shield Bash devient Pommel Strike, nouvelles icônes (épée pour la Charge, garde pour le Pommel Strike), étoiles sur les étourdis. Les noms longs tiennent dans les cases du HUD |
| 40 | Effets animés (PVFX Foundry, CC0) pour toutes les compétences du mage, de l'archère et du chevalier, l'orbe du mage, l'explosion d'Explosive Arrows et la barrière de Rampart. Un effet joue jusqu'à sa fin après la compétence. Aucun chiffre de jeu ne change |
| 41 | Mage : Résonance (+0,5 % de dégâts par 100 mana dépensés, le sort qui franchit le palier est critique à chaque coup), sorts ×2 au lieu de ×3. Rayons et zones visent là où ils touchent le plus d'ennemis ; une flèche tenue choisit le côté. Chevalier : l'aura soigne par ennemi dedans, la Taunt frappe selon la robustesse et soigne par ennemi attiré, Rampart renvoie les spores. Simulation, survie médiane (robot bon / moyen / faible) : mage 663 / 622 / 573 s, archère 584 / 481 / 443 s, chevalier 467 / 509 / 191 s, samouraï 503 / 734 / 900 s |
| 42 | Interface animée : fondus, titres qui apparaissent avec un rebond, cartes qui montent l'une après l'autre, rayons dorés derrière les récompenses, nom du choix qui monte sous le chronomètre, anneaux dorés à chaque niveau, vie perdue qui reste en clair, XP qui se remplit en douceur. Aucun chiffre de jeu ne change |
| 43 | Compteur de kills sous le chronomètre et récapitulatif de fin de partie (dégâts, soins par source, etc.). Mage : Time Stop (fige et efface les tirs autour de lui) remplace le Dash ; Arcane Ward, un bouclier par ennemi touché × niveau (plafond 10 % des PV max) ; régénération 0,5 PV/s au lieu de 2. Le bouclier (Arcane Ward ou Rampart) s'affiche dans la barre de PV. Un héros à 0 PV ne régénère plus avant que sa mort soit constatée. Simulation, survie médiane (robot bon / moyen / faible) : mage 776 / 611 / 818 s ; vers 10 min, environ 1 000 kills pour le samouraï, 1 900 pour le mage |
| 44 | Épéiste : le passif devient Bloodthirst, vol de vie à 0,85 % (1,25 % avant) et Rage, une charge par kill jusqu'à 1 000 : +25 % de dégâts, +15 % de vitesse d'attaque, +10 % de vitesse à 1 000, avec sa jauge à côté du badge. Archère : +0,5 point d'esquive par niveau. Simulation, survie médiane (robot bon / moyen / faible) : épéiste 454 / 765 / 900 s (503 / 734 / 900 avant), archère 598 / 561 / 538 s (584 / 481 / 443 avant). Une Rage à +50 % de dégâts, avec 1,25 % de vol de vie, rendait l'épéiste presque sans fin (666 / 900 / 900 s) |
| 45 | Régénération de départ affichée sur les cartes de choix du héros (mage 0,5 PV/s, archère 2 PV/s) ; volume réglable en pause avec `←` `→`, par pas de 10 %, et `M` qui coupe le son sans perdre ce réglage. Épéiste : la Rage abaisse le plafond d'esquive, de 80 % à 60 % à 1 000 charges. Simulation, survie médiane de l'épéiste (robot bon / moyen / faible) : 427 / 532 / 769 s (454 / 765 / 900 avant) ; parties à 900 s : 1 / 20 / 42 % (8 / 37 / 57 % avant). Un plafond à 70 % donnait 438 / 640 / 900 s |
| 46 | Archère : pénétration d'armure, 1 % de l'armure des monstres ignorée par niveau, jusqu'à 15 % (sans traverser la réduction des dégâts finaux). Simulation, survie médiane (robot bon / moyen / faible) : 642 / 652 / 638 s (598 / 561 / 538 avant). Essayés aussi : 1 % par niveau jusqu'à 30 %, 706 / 705 / 695 s et 17 à 20 % de parties à 900 s ; 2 % jusqu'à 50 %, 864 / 843 / 734 s |
| 47 | Icônes des 14 compétences et des 4 passifs refaites en pixel art, avec le pack CC0 RPG Ability Icons Collection de frosty_rabbid, au lieu de formes dessinées en code. Le niveau d'une compétence s'affiche sur un fond sombre. Aucun chiffre de jeu ne change |
| 48 | Icônes des 8 améliorations, du sprint et des objets en pixel art (même pack CC0). L'Aimant quitte les coffres, remplacé par l'Élixir (+15 % de PV max, soignés), la Pierre à aiguiser (+20 % de dégâts contre élites et boss, cumulable) et le Sablier (recharges des compétences ×0,85). Simulation, survie médiane (robot bon / moyen / faible) : épéiste 414 / 565 / 578 s, mage 756 / 754 / 380 s, archère 665 / 587 / 552 s, chevalier 471 / 549 / 199 s, dans le bruit des mesures précédentes |
| 49 | Archère : Gravity Arrow remplace Piercing Arrow (champ de 2,5 s qui attire et affaiblit les ennemis, une Taunt à distance) ; nouveau sort Eagle Eye (+40 % de vitesse d'attaque, +50 points de dégâts critiques pendant 5 s) ; chaque flèche critique raccourcit de 0,2 s la recharge de ses sorts. Effets animés du même pack PVFX Foundry (vortex et flammes dorées). Icône d'Armor : un bouclier d'acier à croix dorée, dessiné pour le jeu dans le cadre du pack d'icônes. Simulation, survie médiane de l'archère (robot bon / moyen / faible) : 691 / 651 / 647 s (665 / 587 / 552 avant). Quand le champ retenait ses tirs comme Arrow Rain : 583 / 585 / 607 s |
| 50 | Menus refaits : boutons à parcourir avec les flèches et `Entrée` (les touches gardent leur effet) sur l'écran titre (Play, Quit), en pause (Resume, Restart, Change hero, Quit) et au game over (Restart, Change hero, Quit ; `Q` y quitte aussi). La pause montre une barre de volume et le résumé de la partie (héros, niveau, temps, kills, sorts, améliorations, objets gardés). Au choix du héros, une carte en surbrillance se choisit avec `←` `→` et `Entrée`. Aucun chiffre de jeu ne change |
| 51 | Sorts enchaînables : chaque emplacement joue son sort, un autre peut partir pendant qu'il dure. Plafonds propres à chaque héros : esquive 40 / 20 / 80 / 0 % (épéiste, mage, archère, chevalier), chance de critique 60 / 75 / 90 / 60 %, dégâts critiques 225 / 250 % / sans limite / 225 % ; la Rage abaisse le plafond de l'épéiste à 20 %. Archère : pénétration d'armure étalée (0,6 % par niveau jusqu'à 30 % au niveau 50), sorts environ 20 % moins chers (Dash 16, Gravity Arrow 25, Arrow Rain 32, Eagle Eye 25). Simulation, survie médiane (robot bon / moyen / faible) : épéiste 309 / 273 / 208 s (414 / 565 / 578 à l'étape 48), mage 323 / 289 / 250 s (756 / 754 / 380), archère 811 / 806 / 853 s et 30 à 38 % de parties à 900 s (691 / 651 / 647 à l'étape 49), chevalier 253 / 188 / 143 s (471 / 549 / 199). Le robot prend ses améliorations au hasard : l'esquive à 80 % portait beaucoup le mage. Équilibrage reporté à la fin |
| 52 | Archère : nouveau sort Storm Arrow (25 mana, 7 s), une flèche qui rebondit en chaîne sur l'ennemi le plus proche du dernier touché, à 300 px au plus et à l'écran, 100 % par ennemi, 6 ennemis plus un par niveau. Arrow Rain déchire l'armure : les ennemis touchés perdent la moitié de leur armure pendant 5 s, teintés en orange. Effet `lightning-bolt-impact` de PVFX Foundry, icône du pack RPG Ability Icons. Simulation, survie médiane de l'archère (robot bon / moyen / faible) : 740 / 699 / 735 s, 25 à 29 % de parties à 900 s (811 / 806 / 853 s et 30 à 38 % à l'étape 51) : le cinquième sort dilue les choix du robot |
| 53 | Chevalier, des sorts qui se combinent : Blade Dance remplace Charge (30 mana, 12 s ; deux épées à ses côtés frappent 10 fois en 4 s, 12 % de sa robustesse chacune) ; Retribution remplace Pommel Strike (25 mana, 14 s ; pendant 6 s, chaque coup encaissé ajoute +10 % à tous ses dégâts, jusqu'à +100 %, gerbe rouge au lancer, flammes à ses pieds, dix losanges qui comptent les coups) ; la Taunt pose des épines 6 s (chaque ennemi au contact subit 10 % de sa robustesse toutes les 0,5 s, une carapace de pointes d'acier l'entoure). Effets `burning-aura` et `blood-nova` de PVFX Foundry, icône du pack RPG Ability Icons ; l'effet et l'icône de Pommel Strike quittent le jeu, comme l'icône de Charge. Le cadre d'un sort en cours brille dans le HUD. Simulation, survie médiane du chevalier (robot bon / moyen / faible) : 259 / 187 / 146 s avec Blade Dance (251 / 187 / 145 avec Charge, 253 / 188 / 143 à l'étape 51) : le robot meurt en général avant son deuxième sort |
| 54 | Codex : une page de l'écran titre et de la pause qui détaille, héros par héros, le passif (avec les plafonds d'esquive et de critique) et chaque sort (mana, recharge, dégâts, zone, effet, gain par niveau), chiffres tirés du code. La pause a cinq boutons. Pas de changement de gameplay |
| 55 | Mobilité : le Dash de l'archère la soulève à 160 px et la fait planer 3 s, hors d'atteinte des ennemis au sol (35 mana, 15 s au lieu de 16 et 4) ; le mage gagne Invisibility (50 mana, 30 s ; invulnérable 3 s, les ennemis visent là où il a disparu). Effets `blink-out` et `updraft` de PVFX Foundry, icône 74 du pack. Le Codex les décrit. Simulation, survie médiane (robot bon / moyen / faible) : mage 320 / 287 / 259 s (323 / 289 / 250 à l'étape 51), archère 786 / 731 / 709 s (740 / 699 / 735 à l'étape 52), dans le bruit ; le robot ne profite ni du vol ni de la fuite |
| 56 | Nouveaux sorts, cinq par héros : l'épéiste gagne Crimson Moon (35 mana, 10 s ; une entaille rouge à 250 % sur un demi-cercle de 260 px, puis vol de vie doublé 5 s) et Counter Stance (25 mana, 12 s ; 1,5 s de garde qui pare tous les coups, chacun rendu par une riposte à 150 % sur 180 px) ; le chevalier gagne Earthbreaker (30 mana, 12 s ; trois touffes de pics sur 450 px de sol, 25 % de sa robustesse, étourdissement de 1,5 s). Deux nouvelles formes de zone, le demi-cercle et la bande de sol. Effets `scythe-reap`, `parry` et `earth-spike` de PVFX Foundry, icônes 49 à 51 du pack. Le Codex les décrit. Simulation, survie médiane (robot bon / moyen / faible) : épéiste 321 / 353 / 231 s (309 / 273 / 208 à l'étape 51), chevalier 241 / 188 / 144 s (259 / 187 / 146 à l'étape 53) ; la variance de l'épéiste est forte (10 % à 90 % : 165 à 889 s pour le robot faible), le chevalier ne bouge pas. Équilibrage reporté à la fin |
| 57 | Archère : Wings remplace le Dash (35 mana, 15 s). Plus de ruée : elle monte à la verticale à 240 px (160 avec l'ancien Dash) et vole 3,5 s, et pendant le vol chaque tir part sur les 3 ennemis les plus proches, une flèche chacun. Deux ailes battent sur son dos (White wing de twiswist, CC0, animée par rotation), halo et plumes au décollage (`angel-feathers`, PVFX Foundry) ; la colonne de vent `updraft` et les traînées `speed-lines`, plus utilisées, quittent le jeu. Vérifié en jeu : pendant le vol, chacun des 11 tirs d'une partie test lance 3 flèches, au sol une seule. Simulation, survie médiane de l'archère (robot bon / moyen / faible) : 819 / 851 / 880 s, 31 à 45 % de parties à 900 s (786 / 731 / 709 à l'étape 55) : un peu mieux, à revoir avec le rééquilibrage |
| 58 | Succès : quarante succès avec une icône chacun (icônes du pack RPG Ability Icons), débloqués en partie avec une bannière sous le chronomètre, et un écran Achievements de deux pages ouvert depuis l'écran titre et la pause (6 boutons en pause, 4 à l'écran titre). Survie par héros (10 et 15 min) et toutes classes, défis (sans dégâts, sans sort, sans coffre, remonter de 10 % des PV), ennemis, boss, invocateurs et élites dans une run et cumulés, passif de chaque héros au maximum, niveaux 50 et 100, sorts montés, recharge au plancher, objets gardés, gros coup, runs et temps joués. Seuils réglés au simulateur pour être difficiles. Sauvegarde dans `achievements.txt` (compteurs cumulés et date de chaque succès). Pas de changement de gameplay |
| 59 | Rééquilibrage des classes, visé à environ 12 min de survie médiane pour le robot moyen (choix de l'auteur). Épéiste : 65 dégâts (40), vol de vie 1,2 % (0,85 %). Mage : chaque point de mana dépensé en sort le soigne de 0,4 % de ses PV max. Archère : régénération 1 PV/s (2), plafond d'esquive 75 % (80 %). Chevalier : portée de l'attaque automatique ramenée à 90 px (150, partagée avec l'épéiste ; son épée va à 81 px sur le sprite), compensée par 70 dégâts (30), +6 PV par niveau (+4) et un soin d'aura de 0,45 % des PV max par ennemi et par seconde (0,08 %). Simulation, survie médiane (robot bon / moyen / faible), avant → après : épéiste 321 / 353 / 231 → 463 / 687 / 879 s ; mage 320 / 287 / 259 → 721 / 749 / 889 s ; archère 855 / 840 / 862 → 753 / 684 / 733 s ; chevalier 241 / 188 / 144 → 539 / 682 / 900 s. Sur d'autres graines, robot moyen : 672, 631, 701 et 651 s. Les héros de mêlée restent bimodaux : le robot faible, qui reste dans la foule, atteint souvent la limite de 15 min |
| 60 | Écran Credits, ouvert depuis l'écran titre (5 boutons) : le jeu (SamiLumine & Claude), puis les auteurs de chaque ressource et leur licence, en deux colonnes, comme dans le readme. L'écran titre est signé « Made by SamiLumine & Claude » en bas à droite. Sur les cartes de choix du héros, un passif trop long réduit sa police jusqu'à tenir au-dessus des stats (ceux du mage et de l'archère débordaient). Pas de changement de gameplay |
