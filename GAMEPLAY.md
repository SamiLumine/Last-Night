# MyGame : document de gameplay

Survivors-like 2D en vue de côté. Le joueur survit le plus longtemps possible à des vagues d'ennemis croissantes, attaque automatiquement et devient plus fort à chaque niveau.

**Ce document décrit ce qui est dans le jeu.** Il est mis à jour avec chaque fonctionnalité (voir [Tenir ce document à jour](#tenir-ce-document-à-jour)). Les valeurs viennent de `include/config.hpp` ; le nom de la constante est indiqué pour les retrouver.

Dernière mise à jour : étape 5 (combat et progression).

## Sommaire
1. [Règles du jeu](#règles-du-jeu)
2. [Contrôles](#contrôles)
3. [Joueur](#joueur)
4. [Attaque](#attaque)
5. [Progression](#progression)
6. [Mobs](#mobs)
7. [Vagues](#vagues)
8. [Monde et affichage](#monde-et-affichage)
9. [À venir](#à-venir)

## Règles du jeu

- Une **run** commence avec 100 PV, au niveau 1, sans ennemi. Elle n'a pas de fin : le but est de tenir longtemps.
- Le **chronomètre** tourne tant que la partie est en cours. Il s'arrête pendant un choix d'amélioration et au game over.
- **Défaite** : les PV tombent à 0. Le temps survécu s'affiche, `R` relance une run.
- **Rien n'est conservé** entre deux runs : niveau, stats, ennemis et cristaux repartent de zéro.
- Pendant un choix d'amélioration, **tout est figé** : joueur, ennemis, projectiles, cristaux, chronomètre.

| État | Ce qui se passe | Sortie |
|---|---|---|
| Partie en cours | Tout bouge | PV à 0 → game over ; XP suffisante → choix |
| Choix d'amélioration | Jeu figé, 3 propositions | Touche `1`, `2` ou `3` |
| Game over | Jeu figé, temps affiché | Touche `R` |

Si le joueur meurt et gagne un niveau dans la même image, c'est le game over qui l'emporte.

## Contrôles

| Touche | Action |
|---|---|
| `←` `→` | Se déplacer |
| `Espace` | Sauter (au sol uniquement) |
| `1` `2` `3` | Choisir une amélioration (touches du haut du clavier) |
| `R` | Recommencer, après un game over |
| `Maj gauche` | Animation de course seulement, sans effet sur la vitesse pour l'instant |
| `Échap` | Quitter |

L'attaque est automatique, il n'y a pas de touche.

## Joueur

### Stats

| Stat | Départ | Constante | Améliorable |
|---|---|---|---|
| PV max | 100 | `PLAYER_MAX_HEALTH` | Oui |
| Vitesse | 300 px/s | `PLAYER_SPEED` | Oui |
| Dégâts par tir | 20 | `PLAYER_DAMAGE` | Oui |
| Intervalle entre deux tirs | 0,35 s | `ATTACK_INTERVAL` | Oui (minimum 0,1 s) |
| Rayon de ramassage | 90 px | `PICKUP_RADIUS` | Oui |
| Défense | 10 | en dur dans `main.cpp` | Non, **aucun effet pour l'instant** |

Il n'y a pas de soin, sauf en prenant l'amélioration « PV max ».

### Moveset actuel

| Action | Détail |
|---|---|
| Marche | Vitesse identique au sol et en l'air. Gauche + droite : va à gauche. |
| Saut | Impulsion de 800 px/s, gravité 2000 px/s². Hauteur ≈ 153 px, durée ≈ 0,78 s. Pas de double saut. |
| Tir automatique | Voir [Attaque](#attaque). |

### Subir des dégâts

- Après un coup, **0,5 s d'invulnérabilité** (`INVULN_TIME`) avec clignotement.
- Le nombre d'ennemis au contact ne change rien : au plus un coup toutes les 0,5 s, soit 20 PV/s avec le mob actuel.
- À 100 PV, le joueur meurt donc environ 4,5 s après le premier coup s'il reste au contact.

### Moveset disponible dans la spritesheet, non utilisé

Ces animations existent déjà et peuvent servir à de futures mécaniques :

| Ligne | Animation | Images |
|---|---|---|
| 5 | Ruée (dash) | 5 |
| 8 | Atterrissage | 7 |
| 9 | Glissade | 8 |
| 11 | Saut (en l'air) | 4 |
| 13 / 14 | Glissade murale / saut mural | 4 / 4 |
| 15 / 16 | S'agripper / grimper | 7 / 11 |
| 17-18 | Attaque 1 et fin | 3 / 4 |
| 19-20 | Attaque 2 et fin | 6 / 4 |
| 21-22 | Attaque 3 et fin | 12 / 6 |
| 23 | Coup reçu | 6 |
| 24 | Mort | 23 |

## Attaque

### Tir de base

| Propriété | Valeur | Constante |
|---|---|---|
| Cible | L'ennemi le plus proche du joueur | |
| Portée de ciblage | 700 px | `ATTACK_RANGE` |
| Vitesse du projectile | 700 px/s | `PROJECTILE_SPEED` |
| Durée de vie | 1,2 s (840 px) | `PROJECTILE_LIFETIME` |
| Rayon | 8 px | `PROJECTILE_RADIUS` |

- Le projectile va **tout droit** vers la position de la cible au moment du tir. Il peut donc rater une cible qui bouge, ou en toucher une autre.
- Il touche **un seul ennemi**, puis disparaît.
- Les dégâts appliqués sont ceux du joueur au moment de l'impact.
- Sans cible à portée, l'attaque reste prête et part dès qu'un ennemi approche.

### Coups nécessaires pour tuer une chauve-souris (50 PV)

| Dégâts | Coups |
|---|---|
| 20 (départ) | 3 |
| 30 | 2 |
| 40 | 2 (aucun gain par rapport à 30) |
| 50 et plus | 1 |

## Progression

### XP

- Un ennemi tué lâche un **cristal de 1 XP** (`ENEMY_XP`), qui tombe au sol à 300 px/s.
- Il est ramassé quand il entre dans le rayon de ramassage, mesuré depuis le centre du joueur.
- Un cristal ne disparaît jamais. Au-delà de 256 cristaux au sol, l'XP s'ajoute au cristal le plus proche : elle n'est jamais perdue.

Coût d'un niveau : `XP_BASE + XP_GROWTH × (niveau − 1)`, soit 5 de plus à chaque niveau.

| Niveau | 1→2 | 2→3 | 3→4 | 4→5 | 5→6 | 6→7 | 7→8 | 8→9 | 9→10 |
|---|---|---|---|---|---|---|---|---|---|
| XP requise | 5 | 10 | 15 | 20 | 25 | 30 | 35 | 40 | 45 |
| Total | 5 | 15 | 30 | 50 | 75 | 105 | 140 | 180 | 225 |

L'XP en trop est conservée. Si elle suffit pour plusieurs niveaux, les choix s'enchaînent.

### Améliorations

À chaque niveau, **3 améliorations différentes** sont tirées au hasard, toutes avec la même chance.

| Amélioration | Effet | Constante | Limite |
|---|---|---|---|
| Damage | +10 dégâts | `UPGRADE_DAMAGE` | Aucune |
| Attack interval | Intervalle × 0,85 | `UPGRADE_ATTACK_FACTOR` | 0,1 s, atteint à la 8ᵉ |
| Move speed | +30 px/s | `UPGRADE_SPEED` | Aucune |
| Max health | +20 PV max, et soigne 20 PV | `UPGRADE_MAX_HEALTH` | Aucune |
| Pickup radius | +30 px | `UPGRADE_PICKUP_RADIUS` | Aucune |

Une amélioration arrivée à sa limite n'est plus proposée.

## Mobs

### Fiche : chauve-souris

![Chauve-souris](assets/sprite-sheets/bat.png)

| Stat | Valeur | Constante |
|---|---|---|
| PV | 50 | `ENEMY_HEALTH` |
| Dégâts au contact | 10 | `ENEMY_DAMAGE` |
| Vitesse | 112 à 208 px/s (160 ± 30 %) | `ENEMY_SPEED`, `ENEMY_SPEED_VARIATION` |
| Hitbox | Cercle de 20 px | `ENEMY_RADIUS` |
| Butin | 1 cristal de 1 XP | `ENEMY_XP` |

**Moveset**
- **Poursuite aérienne** : vole en ligne droite vers le joueur, à travers les autres ennemis. Sa vitesse est tirée à l'apparition et ne change plus.
- **Point visé** : chaque chauve-souris vise un point légèrement décalé (± 40 px, `ENEMY_AIM_SPREAD`), pour ne pas toutes s'empiler au même endroit.
- **Contact** : blesse le joueur tant qu'elle le touche, sans mourir ni reculer.
- **Limites** : ne descend pas sous le sol, n'a pas d'attaque à distance, n'est pas repoussée par les tirs.

**Conseil de jeu** : même la plus rapide est plus lente que le joueur. Fuir est toujours possible, mais sans ramasser les cristaux on ne progresse pas.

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

- Les ennemis apparaissent **hors écran**, à 60 px du bord : à gauche, à droite ou en haut, à chances égales.
- **Intervalle** entre deux groupes : 1,5 s au départ, 0,01 s de moins par seconde de jeu, minimum 0,25 s (atteint à 2:05).
- **Taille du groupe** : 1 ennemi, plus 1 toutes les 30 s.

| Temps | Intervalle | Groupe | Ennemis par seconde |
|---|---|---|---|
| 0:00 | 1,50 s | 1 | 0,7 |
| 0:30 | 1,20 s | 2 | 1,7 |
| 1:00 | 0,90 s | 3 | 3,3 |
| 1:30 | 0,60 s | 4 | 6,7 |
| 2:00 | 0,30 s | 5 | 16,7 |
| 3:00 | 0,25 s | 7 | 28 |
| 5:00 | 0,25 s | 11 | 44 |

- **Plafond** : 200 ennemis en même temps (`MAX_ENEMIES`). Au-delà, les apparitions sont ignorées jusqu'à ce qu'une place se libère.
- **Recyclage** : un ennemi à plus de 1500 px disparaît, sans donner d'XP.

Réglages : constantes `SPAWN_*` et `ENEMY_DESPAWN_DISTANCE`.

## Monde et affichage

- Sol plat et infini, caméra centrée sur le joueur horizontalement, décor à 7 couches en parallaxe.
- **En haut à gauche** : barre de PV, barre d'XP, niveau. **En haut au centre** : chronomètre (mm:ss).
- Les rectangles vert, rouge et bleu sont des repères de débogage (sprite, hitbox, sol).

## À venir

Rien de cette liste n'est dans le jeu.

- **Équilibrage** : 30 → 40 dégâts ne change rien ; difficulté à ajuster en jouant.
- **Joueur** : effet de la défense, course avec Maj, animation de mort, nouveaux mouvements.
- **Mana et compétences**.
- **Nouveaux mobs** : rapide et fragile, lent et résistant, tireur à distance.
- Menus, sons, sauvegarde.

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
