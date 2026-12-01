# Feuille de route

État du travail et décisions prises. À lire en premier en reprenant le projet, et à tenir à jour. Ce qui est **dans** le jeu est décrit dans `GAMEPLAY.md`.

## Fait
- [x] Run, chronomètre, PV, chauves-souris, XP, niveaux
- [x] Corps à corps de l'épéiste (épée automatique, recul), tir conservé pour la classe distance
- [x] Refonte des stats (validée en jouant) : Strength, Haste, Agility, Vitality, Wisdom

## A. Ressenti et interface
- [ ] Ennemis teintés en rouge quand ils sont touchés
- [ ] Valeurs de dégâts qui s'affichent sur les mobs : effet gratifiant, mais ne doit pas noyer l'écran (pool fixe, regroupement des coups rapprochés sur un même ennemi)
- [ ] Améliorations affichées par **icônes** avec leur niveau, au lieu de longues lignes de pourcentages. Le détail chiffré reste dans le menu de niveau
- [ ] Séparer Haste en deux : vitesse des attaques automatiques (mêlée **et** distance), et recharge des compétences. Noms à valider : **Attack Haste** / **Ability Haste**. La seconde n'est proposée qu'une fois les compétences en place, sinon elle n'aurait aucun effet

## B. Personnages
- [ ] Plusieurs personnages, choisis au lancement. Première différence : la classe, **mêlée** ou **distance**
- [ ] Un **passif unique** par personnage. Épéiste : **vol de vie** (chaque ennemi tué rend des PV)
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
- survie médiane simulée avec l'épée : environ 5:20 / 4:30 / 3:25 (bon / moyen / faible).

## À vérifier ou corriger
- [ ] 60 FPS au plafond de 200 ennemis : à remesurer depuis l'épée
- [ ] Image isolée de 85 à 170 ms vers 30 s de jeu, cause inconnue
- [ ] Ennemis superposés quand le joueur est immobile
- [ ] Auteurs du personnage et du décor à créditer dans `readme.md`
- [ ] Build Linux non testé
