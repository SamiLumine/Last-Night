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
- [ ] (Attack Haste renommée, reste Ability Haste) Séparer Haste en deux : vitesse des attaques automatiques (mêlée **et** distance), et recharge des compétences. Noms à valider : **Attack Haste** / **Ability Haste**. La seconde n'est proposée qu'une fois les compétences en place, sinon elle n'aurait aucun effet

## B. Personnages
- [ ] Plusieurs personnages, choisis au lancement. Première différence : la classe, **mêlée** ou **distance**
- [x] Structure `Character` (nom, classe, passif) dans `include/character.hpp`
- [x] Passif de l'épéiste : **vol de vie**, 0,3 PV par ennemi tué (1 PV rendait le joueur presque immortel en simulation)
- [ ] Deuxième personnage, à distance, avec un sprite CC0. **Montrer une planche avant de l'intégrer** ; les sprites se choisissent au fur et à mesure
- [ ] Passif du personnage à distance : à décider

## C. Mana et compétences actives
- [ ] Mana : réserve et régénération, barre à l'écran
- [ ] **3 emplacements**, touches physiques **A / Z / E** d'un clavier AZERTY (dans Raylib : `KEY_Q`, `KEY_W`, `KEY_E`)
- [ ] Aux niveaux **10, 20, 30...** : choisir une nouvelle compétence, en remplacer une, ou améliorer une déjà possédée
- [ ] Premières compétences, à partir des animations existantes : ruée (ligne 5), attaque 2 (ligne 19), attaque 3 (ligne 21). Beaucoup d'autres viendront sur le long terme
- [ ] Coût en mana et temps de recharge, réduit par Ability Haste
- [ ] XP déjà accélérée : en simulation, le niveau médian est de 15 à 18

## Équilibrage
Réglé avec un simulateur (vrai code du jeu, robot de trois niveaux, centaines de parties), puis confirmé en jouant. Objectifs :
- aucune partie infinie ;
- renoncer à n'importe quelle amélioration ne doit pas rapporter, et tout miser sur une seule doit coûter ;
- survie médiane simulée avec l'épée : environ 5:25 / 5:20 / 4:15 (bon / moyen / faible).

## À vérifier ou corriger
- [x] 60 FPS au plafond : remesuré, 59,97 avec 200 ennemis et 48 nombres de dégâts (hors à-coup ci-dessous)
- [ ] Image isolée de 85 à 185 ms vers 30 s de jeu, cause inconnue
- [ ] Ennemis superposés quand le joueur est immobile
- [ ] Auteurs du personnage et du décor à créditer dans `readme.md`
- [ ] Build Linux non testé
