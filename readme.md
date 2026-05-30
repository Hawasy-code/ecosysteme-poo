# Simulation d'Écosystème — Projet POO C++

> Projet de Programmation Orientée Objet — L2 Informatique  
> Université Paris 8 Vincennes - Saint-Denis  
> Auteure : Hawa SY | Enseignant : Évariste Ntaryamira

---

## Description

Simulation d'un écosystème sur une grille 2D composé de :
- 🐑 **Moutons** — mangent l'herbe, vivent 50 tours
- 🐺 **Loups** — mangent les moutons, vivent 60 tours
- 🌿 **Herbe** — présente sur toutes les cases au départ, repousse via les sels
- 🪨 **Sels minéraux** — déposés à la mort d'un animal, deviennent de l'herbe au tour suivant

---

## Compilation et exécution

```bash
g++ -o ecosysteme main.cpp ecosysteme.cpp -std=c++17
./ecosysteme
```

---

## Organisation des fichiers

```
ecosysteme.h    → Déclarations des classes et constantes
ecosysteme.cpp  → Implémentation des méthodes
main.cpp        → Point d'entrée du programme
```

---

## Hiérarchie de classes

```
Entite  (x, y privés — getX(), getY(), setX(), setY())
├── Herbe
├── SelsMinéraux
└── Animal  (age, faim, sexe, vivant privés — getters/setters)
    ├── Mouton  (durée de vie : 50 tours, faim max : 5 tours)
    └── Loup    (durée de vie : 60 tours, faim max : 10 tours)

Univers  (gère la grille et la simulation)
```

---

## Concepts POO utilisés

| Concept | Où |
|---|---|
| **Encapsulation** | Attributs `private` + getters/setters dans Entite et Animal |
| **Héritage** | Mouton et Loup héritent d'Animal, qui hérite d'Entite |
| **Polymorphisme** | `symbole()` virtuelle redéfinie dans chaque classe |
| **Abstraction** | Entite et Animal sont abstraites (`= 0`) |
| **Destructeur** | `~Univers()` libère toute la mémoire allouée |

---

## Règles de simulation

- Un mouton mange toute l'herbe d'une case
- Un mouton meurt après **5 tours** sans herbe ou à **50 tours** d'âge
- Un loup mange un mouton adjacent
- Un loup meurt après **10 tours** sans mouton ou à **60 tours** d'âge
- Deux animaux de **sexe opposé adjacents** peuvent se reproduire
- À la mort, un animal dépose des **sels minéraux**
- Les sels deviennent de l'**herbe** au tour suivant
- L'univers est **mort** quand il n'y a plus aucun animal vivant

---

## Exemple d'exécution

```
=== Simulation Ecosysteme ===
Grille : 10 x 7
Nombre de moutons : 10
Nombre de loups   : 3
Nombre de tours   : 20
```

---

## Cas limites

- Si `nbMoutons + nbLoups > 70` (taille de la grille), le programme s'arrête avec un message d'erreur
- Si tous les animaux meurent avant la fin des tours, la simulation s'arrête automatiquement