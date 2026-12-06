# Feuille de route

État du travail et décisions prises. À lire en premier en reprenant le projet, et à tenir à jour. Ce qui est **dans** le jeu est décrit dans `GAMEPLAY.md`.

## Reprendre ici
Tout le travail jusqu'à l'étape 54 est fusionné dans `main` (pull request #36, 6 décembre 2026). L'étape 55 (mobilité : le Dash de l'archère la fait planer, le mage gagne Invisibility) est validée en jeu et poussée sur la branche `mobility` (6 décembre 2026) ; sa pull request #37 est ouverte, pas encore fusionnée. L'étape 56 (nouveaux sorts : Crimson Moon et Counter Stance pour l'épéiste, Earthbreaker pour le chevalier, cinq sorts par héros) et l'étape 57 (Wings : le Dash de l'archère devient un vol vertical à 240 px avec des ailes, chaque tir en vol touche 3 ennemis) sont validées en jeu et poussées sur la branche `new-spells`, partie de `mobility` (6 décembre 2026). **Prochaine session : les succès** (décidé par l'auteur le 6 décembre 2026, point 3), puis le rééquilibrage des classes (point 4), qui lève le report de l'équilibrage (point 9). Prochaines étapes, dans l'ordre :
1. Fusion de la pull request #37 (`mobility` vers `main`).
2. Pull request de `new-spells` vers `main`, après la fusion de #37.
3. **Succès** (prochaine session, demandés le 6 décembre 2026) : une nouvelle fonctionnalité, avec sa **sauvegarde** sur disque (aujourd'hui seul le meilleur temps est gardé) et une **icône** par succès. La liste des succès et leur affichage sont à proposer à l'auteur avant de coder.
4. **Rééquilibrage des classes** (après les succès) : épéiste, mage, archère et chevalier, avec le simulateur (`.claude/tools/sim`) et les points « À rejouer » ; les points 6 (mage), 7 (soin du Knight) et 10 en font partie.
5. Codex, pistes non faites : montrer en partie le niveau des sorts appris, ajouter les stats de départ et la croissance (déjà sur les cartes de sélection).
6. **Buff du mage** (décidé le 6 décembre 2026, à faire avec le rééquilibrage) : lui donner un moyen de se régénérer. Sa régénération de départ est tombée à 0,5 PV/s à l'étape 43, en échange d'Arcane Ward. Pistes à proposer : soin lié au mana dépensé, à la Résonance ou aux ennemis touchés par ses sorts.
7. Soin du Knight : à rejuger en jouant. Pas de nerf pour l'instant (aura environ 1,05 PV/s, Taunt 1,0, régén 0,8, niveaux 0,4 ; runs bimodales).
8. **Portée de l'attaque automatique du Knight** (demandée le 6 décembre 2026) : la réduire pour qu'elle colle au coup d'épée de son sprite animé. Aujourd'hui il partage la zone de l'épéiste (`MELEE_REACH` 150 px devant, `MELEE_BACK`, `MELEE_TOP`, `MELEE_BOTTOM` dans `config.hpp`), réglée sur le sprite de l'épéiste : lui donner sa propre portée, mesurée sur `knight.png`.
9. **Priorité aux fonctionnalités et aux refontes** (décision du 5 décembre 2026), levée le 6 décembre 2026 : l'équilibrage vient juste après les succès, y compris les points « À rejouer » et « À juger en jouant ».
10. Rejouer les trois héros sur la durée, jusqu'à 20 à 30 min, pour juger la réduction des dégâts finaux et le boss (section B).

Façon de travailler : une branche par fonctionnalité, une étape à la fois, essayée en jouant avant la suivante. `GAMEPLAY.md` et cette feuille se mettent à jour avec le code.

## Fait
- [x] Run, chronomètre, PV, chauves-souris, XP, niveaux
- [x] Corps à corps de l'épéiste (épée automatique, recul), tir conservé pour la classe distance
- [x] Refonte des stats (validée en jouant) : Strength, Attack Haste, Agility, Vitality, Wisdom, Ability Haste
- [x] Compétences, flash rouge et nombres de dégâts (validés en jouant le 1er décembre 2026)

## A. Ressenti et interface
- [x] Ennemis teintés en rouge quand ils sont touchés
- [x] Valeurs de dégâts qui s'affichent sur les mobs : effet gratifiant, mais ne doit pas noyer l'écran (pool fixe, regroupement des coups rapprochés sur un même ennemi)
- [x] Améliorations affichées par **icônes** avec leur niveau, au lieu de longues lignes de pourcentages. Le détail chiffré reste dans le menu de niveau
- [x] Haste séparée en **Attack Haste** (attaques automatiques, mêlée et distance) et **Ability Haste** (recharge et mana des compétences)

## Notes de l'auteur (2 décembre 2026)
- [x] Un passif unique par personnage, avec un **élément visuel** : badge à côté de la barre de vie, description au survol de la souris
- [x] Mise à l'échelle du vol de vie : d'abord fixe par ennemi tué, puis (étape 14) 0,05 % de tous les dégâts infligés, compétences comprises, sans plafond. Proportionnel aux PV max essayé puis écarté : parties sans fin avec Vitality
- [x] « Coups critiques » observés : ce n'en était pas. L'orange signalait 3 coups fusionnés et le doré un coup fatal ; un « 40 orange » était un coup fatal en doré. Désormais, seul le vrai critique est coloré
- [x] Vrais critiques : 5 % de chance, ×1,5 au départ, nouvelle amélioration **Precision** (+12 points de chance, plafonnée à 75 %, +25 points de dégâts)
- [ ] Passifs liés aux critiques pour de futurs personnages (le tirage est centralisé dans `DamageEnemy`)

## B. Personnages
- [x] Plusieurs personnages, choisis au lancement (touche `1`, `2` ou `3`) et après un game over (touche `C`)
- [x] Structure `Character` : nom, classe, passif, feuille de sprite, stats de départ (`src/character.cpp`)
- [x] Feuilles de sprite décrites par des données (`SpriteSheet` : taille d'image, échelle, hitbox, table d'animations)
- [x] Épéiste : **vol de vie** (voir étape 14 pour sa forme actuelle)
- [x] Mage, sprite [Wizard Pack](https://luizmelo.itch.io/wizard-pack) de LuizMelo (CC0, gratuit). Passif **Arcane Burst** : un projectile critique explose autour de sa cible
- [x] Équilibré en simulation : même durée de survie que l'épéiste
- [x] Essayé en jouant (2 décembre 2026). Retours traités :
  - Dash parfois dans le mauvais sens : il suivait le regard, verrouillé vers la cible de l'attaque automatique. Il suit maintenant la flèche tenue
  - Vol de vie fixe, trop faible face au mage qui progresse avec Precision. Second retour : l'épéiste restait plus faible. Le vol de vie rend maintenant 0,05 % de tous les dégâts, compétences comprises, sans plafond (à la demande) ; l'épéiste a 20 % d'armure, et l'amélioration Armor (+10 points, 50 % au plus) est ouverte à tous. Un plafond de 2 PV/s a été essayé puis retiré à la demande
  - Trop de critiques au départ : 3 % (épéiste) et 8 % (mage, contre 15 %), Precision +10 points ; Arcane Burst monte à 100 % pour compenser
  - Stats invisibles : panneau de stats (TAB, et pendant les choix)
- [ ] **À rejouer** pour valider ces réglages
- [x] Patch d'équilibrage (étape 16) : vol de vie à 0,3 %, mage plus offensif (55 dégâts, 10 % de critique), croissance par niveau propre à chaque héros (épéiste : PV, armure ; mage : dégâts, critique), épéiste sans régénération, armure des monstres croissante (+10 points par minute, jusqu'à 70 %)
- [ ] **À rejouer** : ressenti de la croissance et des monstres après 7 min
- [x] Vol de vie à 1 % essayé en jouant : bien en début de partie, trop fort en fin de partie. Ramené à 0,66 % (étape 19), avec une invulnérabilité de l'épéiste divisée par deux (0,25 s) et une **réduction des dégâts finaux** des monstres (0 avant 5 min, puis vers 95 %, demi-vie 5 min, à la demande pour l'étaler sur 20 à 30 min ; une première version à 97 % et 2 min coupait les parties vers 12 à 15 min). Simulation : aucune partie n'atteint 30 min, les 10 % les plus longues finissent vers 17 à 20 min (23 à 25 min sans la réduction)
- [x] Rééquilibrage de l'étape 19 validé en jouant le 3 décembre 2026
- [x] Élites et boss (étape 21) : PV et attaques propres plutôt que plus d'armure. Élite toutes les 90 s (×12 PV, ×1,5 dégâts et taille), Goblin Warlord toutes les 5 min (charge à sauter). Simulation : ils coûtent 10 à 40 s de survie, le mage meurt en général avant le boss
- [ ] **À rejouer** : lisibilité de l'élan du boss, difficulté de la charge, PV du boss à 5 et 10 min
- [x] Pénétration d'armure de l'archère (étape 46) : 1 % de l'armure des monstres ignorée par niveau, 15 % au plus, sans traverser la réduction finale. Simulation : 598 / 561 / 538 s → 642 / 652 / 638 s ; à 30 % au plus, 17 à 20 % de parties sans fin
- [x] Plafonds propres à chaque héros (étape 51, à la demande : le mage et le chevalier pouvaient beaucoup esquiver, et les critiques des autres approchaient ceux de l'archère). Esquive : épéiste 40 %, mage 20 %, archère 80 %, chevalier 0 %. Chance de critique : 60 / 75 / 90 / 60 %. Dégâts critiques : 225 / 250 % / aucun / 225 %. Les chiffres de critique sont un choix par défaut, l'auteur ayant demandé « un peu réduire les autres (sauf mage) ». Pénétration d'armure de l'archère étalée : 0,6 % par niveau jusqu'à 30 % au niveau 50 (1 % jusqu'à 15 % avant). Sorts de l'archère environ 20 % moins chers
- [x] Croissance par niveau affichée sur les cartes de sélection (étape 20)
- [x] Soin du vol de vie visible : chiffre vert cumulé au-dessus de l'épéiste (étape 20)
- [ ] Armor reste un choix faible pour le robot (−5 % de survie à toujours la prendre, −9 % pour le mage). Plus fort (+15 ou +20 points, 60 %), il se cumule avec le vol de vie et rend jusqu'à 27 % des parties sans fin. Piste : un plafond commun esquive + armure, d'autres stats défensives pour une future classe tank
- [x] Stats de départ propres à chaque héros (étape 15) : épéiste solide, mage rapide et mortel mais fragile. Une constante par stat et par héros (`SWORDSMAN_*`, `WIZARD_*`), profils affichés à la sélection. Une nouvelle classe = une ligne de `CHARACTERS` et son bloc de constantes
- [ ] **À rejouer** : ressenti des deux profils
- [x] Sorts propres au mage (étape 17) : Arcane Ray, Fire Rain, Frost Nova, plus le Dash commun
- [x] Archère et mage lanceur de sorts (étape 24, à la demande) : le mage jouait surtout sur ses attaques automatiques, ce qui va mieux à un archer. L'archère reprend son profil (70 PV, 65 dégâts, 10 % de critique) et son explosion sur critique (**Explosive Arrows**), avec des critiques à 200 % ; sorts Piercing Arrow et Arrow Rain ; sprite [Huntress 2](https://luizmelo.itch.io/huntress-2) (CC0). Le mage prend **Arcane Mastery** : sorts ×3, 1,5 mana par orbe qui touche, et 90 PV, 80 dégâts pour compenser la perte de l'explosion. Simulation : mage 5:31 / 4:32 / 4:00, archère 5:42 / 4:57 / 4:21 (ancien mage 4:51 / 4:25 / 4:02). Le mana rendu ne change presque rien en simulation (3 au lieu de 1,5 : mêmes chiffres) : le robot n'a qu'un ou deux sorts avant de mourir, limités par leur recharge ; commencer avec un sort non plus
- [x] Premier sort du mage (étape 34) : il commence avec Arcane Ray, pour avoir un sort dès la première minute. Simulation : survie inchangée (5:04 / 4:28 / 4:02 contre 5:13 / 4:26 / 4:00 ; Fire Rain ou Frost Nova au départ pareil). **À juger en jouant** : le plaisir de jeu, pas l'équilibrage
- [x] Mage renforcé (étape 34, à la demande) : il restait le plus faible (vers 4:30 en simulation, l'épéiste vers 10 min). Leviers essayés en simulation (médianes bon / moyen / faible, avant : 304 / 268 / 242 s) : 120 PV 312 / 274 / 252, 200 PV 343 / 310 / 273, 10 % d'armure 322 / 277 / 253, sorts ×5 313 / 280 / 242, 140 dégâts 369 / 318 / 278, 2 PV/s 441 / 394 / 280. Retenu : **2 PV/s de régénération et 100 dégâts**, 514 / 381 / 330 s (épéiste 347 / 616 / 900, archère 318 / 283 / 265). **À juger en jouant**
- [x] Archère renforcée (étape 35) : elle butait sur le même mur vers 4:30. Simulation (bon / moyen / faible, avant 318 / 283 / 265 s) : 80 dégâts 334 / 312 / 273, 2 PV/s 438 / 415 / 360, 2 PV/s et 80 dégâts 526 / 449 / 352. Retenu : **2 PV/s seulement**, au niveau du mage (514 / 381 / 330) sans le dépasser nettement. **À juger en jouant**
- [x] Régénération de départ affichée sur les cartes de choix du héros (étape 45)
- [x] Chevalier tank (étape 37, à la demande) : sprite [Hero Knight](https://luizmelo.itch.io/hero-knight) de LuizMelo (CC0). 160 PV, 20 % d'armure, lent (270), 30 dégâts. Passif **Bastion** (idée de l'auteur) : +1 % d'armure par niveau, et une aura qui frappe toutes les 0,5 s, dont le rayon et les dégâts grandissent avec les PV max. Il partage les compétences de l'épéiste. Écran de choix à 4 cartes plus étroites, textes coupés à la largeur
- [ ] **Équilibrage du chevalier** (reporté à la fin) : c'est le plus faible en simulation, 266 / 204 / 167 s de survie médiane (épéiste 361 / 631 / 900). Un tank qui meurt le premier contredit son rôle. Pistes : régénération de départ comme le mage et l'archère, aura plus forte, plus de PV par niveau
- [x] Compétences propres au chevalier (étape 38) : Charge (ruée), Taunt (attire, ennemis affaiblis 5 s), Rampart (barrière de 30 % des PV max), Shield Bash (étourdit 2 s, renommé Pommel Strike à l'étape 39 : le chevalier n'a pas de bouclier). Simulation : 301 / 211 / 168 s (avant : 266 / 204 / 167). **À juger en jouant**
- [x] Épéiste au style des autres héros (étape 38, à la demande : il était le seul en chibi). Sprite [Martial Hero](https://luizmelo.itch.io/martial-hero) de LuizMelo (CC0), qui remplace Fantasy Character (licence non commerciale). Tout passer en chibi a été écarté : il aurait fallu trouver trois héros et cinq monstres chibi CC0 du même style
- [x] Style : tous les héros sont maintenant de LuizMelo, aux mêmes proportions (étape 38). Autres sprites CC0 du même auteur à garder en tête : [Huntress](https://luizmelo.itch.io/huntress), [Hero Knight](https://luizmelo.itch.io/hero-knight), [Martial Hero](https://luizmelo.itch.io/martial-hero), [Evil Wizard](https://luizmelo.itch.io/evil-wizard) (ennemi possible)

## C. Mana et compétences actives
- [x] Mana, 3 emplacements A / Z / E, choix tous les 10 niveaux : apprendre, améliorer, remplacer
- [x] 4 compétences : Dash, Whirlwind, Flurry, Shockwave (une ligne de tableau chacune dans `src/ability.cpp`)
- [x] Ressenti et puissance validés en jouant (en simulation, elles ajoutent 6 à 13 % de survie)
- [x] Icônes de compétences dessinées en code, comme celles des améliorations
- [x] Icônes des compétences et des passifs remplacées par des images en pixel art (étape 47) : [RPG Ability Icons Collection](https://frosty-rabbid.itch.io/rpg-ability-icons) de frosty_rabbid (CC0, 100 icônes 24×24, 18 utilisées). **À juger en jouant** : le choix de chaque icône
- [x] Menus refaits (étape 50, à la demande : « poursuivre sur les menus visuellement, notamment le menu pause ») : boutons au clavier (flèches et `Entrée`, touches gardées) sur l'écran titre, la pause et le game over ; pause en deux panneaux, volume en barre et résumé de la partie ; carte en surbrillance au choix du héros. Mise en page choisie par l'auteur. **À juger en jouant** : lisibilité, place du résumé. Pas de souris pour l'instant
- [x] Refonte des sorts de l'archère (étape 49, à la demande) : Gravity Arrow remplace Piercing Arrow (champ qui attire les ennemis, « un taunt à distance »), Eagle Eye (+40 % de vitesse d'attaque, +50 points de dégâts critiques, 5 s), et un passif de critique propre à elle : chaque flèche critique raccourcit ses recharges de 0,2 s. Forces choisies par l'auteur. Effets animés PVFX Foundry : vortex `gravity-well`, flammes `power-up-aura` dessinées derrière l'archère. Icône d'Armor dessinée pour le jeu (bouclier d'acier à croix dorée), aucune image du pack ne convenant. **À juger en jouant** : le champ se pose aussi en l'air quand il vise une chauve-souris seule, comme Arrow Rain ; la force de l'attraction, l'intérêt d'Eagle Eye, la règle d'un seul sort à la fois (Eagle Eye ne peut pas être lancé pendant le champ de 2,5 s)
- [x] Mobilité (étape 55, à la demande : « les dash ne sont pas vraiment efficaces ») : le Dash de l'archère la soulève à 160 px et la fait planer 3 s, hors d'atteinte des ennemis au sol (35 mana, 15 s) ; le mage gagne Invisibility (50 mana, 30 s : invulnérable 3 s, sprite fantôme, les ennemis visent là où il a disparu). **À juger en jouant** : la durée du vol, la hauteur face aux grands ennemis au sol, l'Invisibility comme fuite
- [x] Codex (étape 54, à la demande) : bouton Codex à l'écran titre et en pause ; un onglet par héros, son passif en entier et ses plafonds, puis chaque sort : mana, recharge, dégâts et impacts, zone, effet et gain par niveau. Textes en anglais, chiffres lus dans la table des compétences et `config.hpp`
- [x] Sorts du chevalier qui se combinent (étape 53, à la demande) : Blade Dance remplace Charge (deux épées spectrales à ses côtés frappent en boucle 4 s, 12 % de sa robustesse par impact, épées d'Idylwild's Arsenal (CC0) et arcs `sword-combo`, icône de deux épées croisées dessinée pour le jeu) ; Retribution remplace Pommel Strike (6 s, chaque coup encaissé ajoute +10 % à tous ses dégâts, jusqu'à +100 %, gerbe `blood-nova` au lancer, flammes `burning-aura`, dix losanges au-dessus de lui qui comptent les coups, icône 13 du pack) ; la Taunt pose des épines 6 s (chaque ennemi au contact subit 10 % de sa robustesse toutes les 0,5 s, carapace de pointes d'acier dessinée en code autour de lui, à la demande : des ronces PVFX `thorn-wall`, essayées entre-temps, faisaient trop végétal). Les épines suivent la robustesse, comme la Taunt et le renvoi de Rampart : un renvoi des dégâts reçus aurait décroché, la vie des monstres doublant en 110 s et leurs dégâts en 240 s. **À juger en jouant** : la force du combo, la lisibilité des pointes
- [x] Storm Arrow et Arrow Rain renforcée (étape 52, à la demande, « comme la flèche fulminante de Dofus ») : une flèche qui rebondit en chaîne sur l'ennemi le plus proche du dernier touché (300 px au plus, ennemis à l'écran, 6 cibles plus une par niveau), éclair et étincelle PVFX Foundry, icône 17 du pack. Arrow Rain gardée, elle déchire la moitié de l'armure des ennemis touchés pendant 5 s (teinte orange). Option écartée pour l'instant : remplacer Arrow Rain. **À juger en jouant** : lisibilité des rebonds quand la foule est collée à l'archère, force de la déchirure
- [x] Sort en cours visible dans le HUD (étape 53, à la demande, « un peu comme dans LoL ») : cadre doré, halo qui pulse et deux étincelles qui font le tour, tant que le sort dure ou que son effet reste sur le héros (Eagle Eye, Retribution, épines, barrière de Rampart)
- [x] Sorts enchaînables (étape 51, à la demande : « les sorts pour la plupart se combotent bien ») : chaque emplacement joue son sort, un deuxième peut partir pendant que le premier dure. Seuls le mana et les recharges limitent. **À juger en jouant** : puissance des combos, lisibilité quand trois effets se superposent, l'animation du héros prise par le dernier sort lancé
- [x] Icônes des améliorations, du sprint et des objets du coffre en pixel art, même pack (étape 48, 32 icônes utilisées en tout). Le Sablier utilise un cadran runique : le seul sablier du pack sert déjà à Time Stop
- [x] Une réserve de compétences par héros (champ `heroes`), trois formes de zone (autour, rayon, ciblée) et le ralentissement
- [x] Sorts du mage essayés en jouant et validés le 3 décembre 2026 (le simulateur ne les départage pas : son robot ne lance ses sorts qu'au hasard)
- [x] Sorts du samouraï (étape 39, à la demande) : Wind Slash (tornade, nouvelle forme projectile), Phantom Dance (clone, nouvelle forme), Iaido (dégainé avec ruée). Ils remplacent Dash, Whirlwind, Flurry et Shockwave. Effets animés de [PVFX Foundry](https://nerijs.itch.io/pvfx-foundry) (CC0, 353 effets, étiqueté « AI Assisted » par son auteur). Simulation : 496 / 654 / 900 s (avant 399 / 671 / 900). **À juger en jouant**
- [x] Effets animés pour le mage, l'archère et le chevalier, avec le même pack (étape 40) : chaque compétence, l'orbe du mage, l'explosion d'Explosive Arrows et la barrière. Les effets au sol se posent sur le point d'ancrage donné par le pack. Sorts inchangés. **À juger en jouant**
- [x] Mage trop faible face à l'archère, sorts de zone lancés sur une chauve-souris isolée, chevalier qui ne tient plus (retour de jeu, étape 41). Mage : **Résonance**, +0,5 % de dégâts par 100 mana dépensés, sort critique à chaque palier ; sorts ×2 au lieu de ×3. Visée : rayons et zones là où ils touchent le plus d'ennemis, une flèche tenue choisit le côté. Chevalier : aura qui soigne par ennemi, Taunt selon la robustesse et soin par ennemi attiré, Rampart renvoie les spores. Simulation, survie médiane (robot bon / moyen / faible) : mage 563 / 416 / 357 s → 663 / 622 / 573 s, chevalier 301 / 211 / 168 s → 467 / 509 / 191 s (aura 0,08 %/s par ennemi, soin de la Taunt plafonné à 10 ennemis ; c'est ce soin qui fait durer 15 à 36 % des parties jusqu'à 900 s, comme le samouraï), archère 519 / 442 / 369 s → 584 / 481 / 443 s (visée), samouraï 496 / 654 / 900 s → 503 / 734 / 900 s. **À juger en jouant**
- [x] Interface plus vivante (étape 42, à la demande) : menus en fondu, titres qui apparaissent avec un rebond, cartes qui montent l'une après l'autre, rayons dorés derrière les récompenses, nom du choix qui monte sous le chronomètre, anneaux dorés au niveau, vie perdue qui reste en clair, XP qui se remplit en douceur, fondus au noir. Affichage seulement. **À juger en jouant**
- [x] Récap de fin de partie et compteur de kills ; mage : Time Stop à la place du Dash, bouclier Arcane Ward (0,01 × niveau par ennemi touché au premier coup d'un sort, plafond 10 % des PV, régén 2 → 0,5 PV/s ; médianes 776 / 611 / 818 s), affiché dans la barre de PV ; régénération coupée à 0 PV (étape 43)
- [x] Épéiste : passif Bloodthirst, vol de vie 0,85 % et Rage (une charge par kill, jusqu'à 1 000 : +25 % de dégâts, +15 % de vitesse d'attaque, +10 % de vitesse, jauge à côté du badge) ; archère : +0,5 point d'esquive par niveau (étape 44). Contrepartie de la Rage (étape 45) : le plafond d'esquive de l'épéiste descend de 80 % à 60 % à 1 000 charges ; médianes 454 / 765 / 900 s → 427 / 532 / 769 s, parties à 900 s 8 / 37 / 57 % → 1 / 20 / 42 %
- [ ] D'autres compétences, sur le long terme : soin, invocation demanderont encore du code
- [ ] Vérifier les 60 FPS avec les compétences au plafond d'ennemis

## Équilibrage
Réglé avec un simulateur (vrai code du jeu, robot de trois niveaux, centaines de parties), puis confirmé en jouant. Objectifs :
- aucune partie infinie ;
- renoncer à n'importe quelle amélioration ne doit pas rapporter, et tout miser sur une seule doit coûter ;
- survie médiane simulée avec l'épée : environ 5:05 / 4:40 / 4:00, compétences et critiques comprises (bon / moyen / faible).

## Plus tard
- [x] Nouveaux mobs (étape 18) : œil volant (rapide et fragile, 1:00), squelette (lent et résistant, au sol, 2:00), champignon (tireur de spores, 3:00), sprites CC0 de LuizMelo. Un tableau `ENEMY_TYPES`, une ligne par type
- [x] Nouveaux mobs essayés en jouant (3 décembre 2026) : jeu jugé plus difficile, d'où l'étape 19 (vol de vie, mage 65 dégâts, champignon 6 dégâts). Mage simulé : 4:55 / 4:34 / 4:03, comme avant les nouveaux mobs
- [x] Étape 19 validée en jouant le 3 décembre 2026. Avant elle, survie médiane épéiste 4:31 / 3:52 / 3:39, mage 4:10 / 4:00 / 3:40 ; le robot ne saute pas par-dessus les spores. Squelette et champignon coûtent chacun 20 à 40 s de survie ; l'XP du squelette relance vite les parties sans fin (4 XP : 22 à 42 %)
- [x] Invocateur (étape 33) : [Evil Wizard](https://luizmelo.itch.io/evil-wizard) de LuizMelo, CC0, à 4:00. Garde ses distances comme le champignon et appelle 3 chauves-souris toutes les 6 s. Ses chauves-souris ne rapportent rien : avec de l'XP, il rendait le jeu plus facile en simulation (épéiste moyen 13:13 au lieu de 10:21). **À juger en jouant** : fréquence et nombre des chauves-souris, lisibilité de l'invocation
- [x] Animations des mobs : repos, attaque, coup reçu, mort (étape 20). Le champignon prend un élan de 0,5 s avant chaque spore
- [x] Animations des mobs et chiffre de soin validés le 4 décembre 2026 (branche `feedback-animations`)
- [ ] Vol de vie à 1,25 % (étape 20, à la demande) : sorts vérifiés en jeu, ils soignent au même taux, même lancés pendant une attaque automatique. Simulation : épéiste 6:27 / 10:18 / 20:12 de survie médiane contre 4:56 / 4:29 / 4:10 pour le mage ; aucune partie n'atteint 30 min grâce à la réduction finale. **À juger en jouant** : l'épéiste survit bien plus longtemps que le mage
- [x] Mobs au sol séparés (étape 22) : ils se poussent le long du sol, 80 % de la somme des rayons au minimum. Les volants se superposent toujours, comme voulu. Simulation : mage 4:51 / 4:25 / 4:02 (4:35 / 4:20 / 4:01 sans), épéiste 5:44 / 10:21 / 15:00+ (5:42 / 11:36 / 15:00+ sans), à 15 min de limite
- [x] Sons (étape 27, à la demande) : treize effets du pack CC0 [512 Sound Effects (8-bit style)](https://opengameart.org/content/512-sound-effects-8-bit-style) de Juhani Junkala, choisis sur leur nom et leur durée (courts pour les sons fréquents), sans les avoir écoutés. **À écouter en jouant** : choix et volumes, surtout la flèche (un « single shot » d'arme à feu rétro) et le sort (un son de portail de 0,9 s). Le reste du pack (512 sons) peut fournir des remplaçants. Sons validés en jouant
- [x] Musique (étape 27, à la demande) : « Level 1 » de [5 Chiptunes (Action)](https://opengameart.org/content/5-chiptunes-action), même auteur, CC0, réencodée en QOA (2,6 Mo au lieu de 13). Les quatre autres morceaux du pack (dont un écran titre de 11 s et une fin) pourront servir à des menus
- [x] Écran titre (étape 31) : le jeu s'appelle **Last Night** (choix de l'auteur, 4 décembre 2026). Nom sur le décor qui défile, `Entrée` pour commencer, `Échap` pour quitter ; « Title Screen » boucle sur le titre et le choix du héros, « Ending » joue une fois après la mort. L'exécutable garde le nom `MyGame.exe`. Restent dans le pack : « Level 2 » et « Level 3 »
- [x] Musiques de niveau (étape 32) : « Level 2 » à l'arrivée du premier boss (5:00), « Level 3 » au deuxième (10:00) et jusqu'à la fin. Fondu enchaîné de 2 s, ajouté à la demande après un premier essai sans fondu. Tout le pack est maintenant utilisé (9,8 Mo de musique)
- [x] Décor de cimetière de nuit (étape 28, à la demande : la plaine de jour ne collait ni aux chauves-souris et squelettes ni à la musique). [GothicVania Cemetery](https://opengameart.org/content/gothicvania-cemetery-pack) d'ansimuz : ciel, montagnes et cimetière du pack, plus une bande d'herbe découpée dans sa planche de tuiles, calée sur le sol du jeu. **À juger en jouant** : lisibilité des ennemis bruns (chauve-souris, gobelin) sur le fond sombre
- [x] Pause et coupure du son (étape 29) : `Échap` met en pause (reprendre, `R` recommencer, `C` changer de héros, `Q` quitter) au lieu de fermer la fenêtre, et quitte depuis le choix du héros ; `M` coupe ou remet tout le son. Touches aux positions AZERTY, comme `A Z E`
- [x] Meilleur temps par héros (étape 30) : enregistré à la mort dans `records.txt` à côté de l'exécutable, affiché sur l'écran de choix et au game over. Une run abandonnée ne compte pas
- [x] Volume réglable en pause, `←` `→` par pas de 10 % (étape 45)
- [ ] Sauvegarde d'autre chose que le meilleur temps (volume compris)
- [x] Coffres et objets (étape 36, à la demande) : chaque élite et chaque boss laisse un coffre ; le toucher fige le jeu et propose 3 objets. Aimant (tous les cristaux), Bombe (10 × les dégâts à tout l'écran), Bouclier (bloque un coup toutes les 20 s, divisées par le nombre de boucliers). Choix des objets et du menu par l'auteur. **À juger en jouant** : visibilité du coffre, intérêt de chaque objet
- [x] D'autres objets (étape 48, à la demande : « remplacer l'aimant par autre chose de plus utile ») : l'Aimant part ; Élixir (+15 % de PV max, soignés), Pierre à aiguiser (+20 % de dégâts contre élites et boss, cumulable), Sablier (recharges ×0,85). Le menu tire 3 objets parmi 5. **À juger en jouant** : l'intérêt de chaque objet
- [ ] Une icône des objets gardés (Bouclier, Pierre à aiguiser) dans le HUD
- [x] Sprint et animation de mort (étape 25, à la demande : « une compétence que tout le monde a, avec un cooldown réduit par Agility »). `Maj gauche` : ×1,6 pendant 1,5 s, recharge de 8 s, −0,6 s par Agility, 3 s au minimum ; case dans le HUD. À la mort, l'animation dure 1,2 s avant l'écran de game over, qui s'assombrit progressivement. **À juger en jouant** : durée et recharge du sprint. Le pilote de test ne peut pas envoyer `Maj` (voir le README des outils)
- [x] Animation de coup reçu (étape 26) pour les trois héros, 0,3 s, visuelle seulement. Le clignotement cachait la moitié de l'animation : il atténue maintenant le héros (35 % d'opacité). **À juger en jouant** : lisibilité au milieu des ennemis
- [ ] Séparer les ennemis entre eux, si leur nombre augmente : grille spatiale (voir les pistes du document technique)

## À vérifier ou corriger
- [x] 60 FPS au plafond : remesuré, 59,97 avec 200 ennemis et 48 nombres de dégâts (hors à-coup ci-dessous)
- [ ] Image isolée de 85 à 185 ms vers 30 s de jeu, cause inconnue : phase de dessin, avec ou sans ennemis, vue dès l'étape 3
- [x] Utilité des sept améliorations remesurée avec compétences, vol de vie et critiques : de −13 % à +9 % de survie sans chacune
- [ ] Ability Haste sort dispensable en simulation (+36 % sans elle), mais le robot lance ses compétences au hasard : à juger en jouant
- [x] Ennemis au sol superposés quand le joueur est immobile (étape 22) ; les volants se superposent encore
- [x] Pieds enfoncés de quelques pixels pendant une image à l'atterrissage : la collision avec le sol se fait maintenant après le déplacement (étape 23)
- [x] Gauche et droite ensemble : elles s'annulent (étape 23)
- [x] Le décor garde son défilement après un redémarrage (étape 23)
- [ ] Deux sauts manquants sur 23 lors d'un essai de l'étape 1, jamais reproduits ensuite (48 sur 48)
- [x] Rectangles de débogage : masqués par défaut, `F1` pour les afficher (étape 23)
- [x] Gravité et saut dans `config.hpp` (`GRAVITY`, `JUMP_SPEED`), avec un `static_assert` : le saut doit passer au-dessus du boss (étape 23)
- [x] Chronomètre avec les heures au-delà de 60:00 (étape 23)
- [x] Épéiste crédité dans `readme.md` : Fantasy Character d'Ozzbit Games (bebocipriano), version gratuite, remplacé à l'étape 38 par Martial Hero (CC0)
- [ ] Build Linux non testé

## Décisions à ne pas rediscuter
- Vue de côté, sol infini, attaque de base automatique.
- Assets **gratuits et libres de droit uniquement** (CC0) : ni payant, ni licence à attribution obligatoire. Licence vérifiée sur la page, auteur crédité dans `readme.md`. Meshy abandonné (payant). Exception acceptée le 4 décembre 2026 : le décor GothicVania Cemetery, CC0 sur sa page mais CC-BY 3.0 dans le fichier du pack ; le crédit dans `readme.md` couvre les deux. L'exception de l'épéiste (Fantasy Character, non commercial) a pris fin à l'étape 38 : son sprite est remplacé par Martial Hero (CC0).
- Pourcentages réservés au menu de niveau, icônes à l'écran.
- Les ennemis se renforcent par doublement : une croissance linéaire rendait le joueur immortel.
