# Feuille de route

État du travail et décisions prises. À lire en premier en reprenant le projet, et à tenir à jour. Ce qui est **dans** le jeu est décrit dans `GAMEPLAY.md`.

## Fait
- [x] Run, chronomètre, PV, chauves-souris, XP, niveaux
- [x] Corps à corps de l'épéiste (épée automatique, recul), tir conservé pour la classe distance
- [x] Refonte des stats (validée en jouant) : Strength, Haste, Agility, Vitality, Wisdom

## A. Ressenti et interface
- [x] Ennemis teintés en rouge quand ils sont touchés (un peu sombre sur le brun de la chauve-souris : à juger en jouant)
- [x] Valeurs de dégâts qui s'affichent sur les mobs : effet gratifiant, mais ne doit pas noyer l'écran (pool fixe, regroupement des coups rapprochés sur un même ennemi)
- [x] Améliorations affichées par **icônes** avec leur niveau, au lieu de longues lignes de pourcentages. Le détail chiffré reste dans le menu de niveau
- [x] Haste séparée en **Attack Haste** (attaques automatiques, mêlée et distance) et **Ability Haste** (recharge et mana des compétences)

## B. Personnages
- [ ] Plusieurs personnages, choisis au lancement. Première différence : la classe, **mêlée** ou **distance**
- [x] Structure `Character` (nom, classe, passif) dans `include/character.hpp`
- [x] Passif de l'épéiste : **vol de vie**, 0,3 PV par ennemi tué (1 PV rendait le joueur presque immortel en simulation)
- [ ] Deuxième personnage, à distance, avec un sprite CC0. **Montrer une planche avant de l'intégrer** ; les sprites se choisissent au fur et à mesure
  - Recherche du 1er décembre 2026 : [2D animated Archer](https://opengameart.org/content/2d-animated-archer-spritesheet) (CC0) est un dessin lissé, pas du pixel art : écarté. [Mage Sprites](https://opengameart.org/content/mage-sprites-idle-and-walking) (CC0) n'a que repos et marche. Continuer à chercher, ou faire redessiner
  - Le code du tir est prêt (`AttackClass::RANGED`). Il manque : le sprite, sa table d'animations, l'écran de sélection
- [ ] Passif du personnage à distance : à décider

## C. Mana et compétences actives
- [x] Mana, 3 emplacements A / Z / E, choix tous les 10 niveaux : apprendre, améliorer, remplacer
- [x] 4 compétences : Dash, Whirlwind, Flurry, Shockwave (une ligne de tableau chacune dans `src/ability.cpp`)
- [ ] **À essayer en jouant** : ressenti, puissance, lisibilité. En simulation elles ajoutent 6 à 13 % de survie ; les renforcer si elles paraissent faibles
- [ ] Vraies icônes de compétences (cercles colorés pour l'instant)
- [ ] D'autres compétences, sur le long terme
- [ ] Vérifier les 60 FPS avec les compétences au plafond d'ennemis

## Équilibrage
Réglé avec un simulateur (vrai code du jeu, robot de trois niveaux, centaines de parties), puis confirmé en jouant. Objectifs :
- aucune partie infinie ;
- renoncer à n'importe quelle amélioration ne doit pas rapporter, et tout miser sur une seule doit coûter ;
- survie médiane simulée avec l'épée : environ 5:20 / 5:10 / 4:05, compétences comprises (bon / moyen / faible).

## À vérifier ou corriger
- [x] 60 FPS au plafond : remesuré, 59,97 avec 200 ennemis et 48 nombres de dégâts (hors à-coup ci-dessous)
- [ ] Image isolée de 85 à 185 ms vers 30 s de jeu, cause inconnue
- [ ] Ennemis superposés quand le joueur est immobile
- [ ] Auteurs du personnage et du décor à créditer dans `readme.md`
- [ ] Build Linux non testé
