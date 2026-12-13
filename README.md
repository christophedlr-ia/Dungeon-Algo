# dungeon-algo

Des algorithmes de génération sur des grilles et des graphes. Ils ne connaissent ni les donjons,
ni le rendu : ils peuvent servir à tout autre domaine. Bibliothèque C++20, qui ne dépend que de
[`dungeon-core`](https://github.com/christophedlr-ia/Dungeon-Core).

| En-tête | Contenu |
|---|---|
| `dg/algo/Aggregation.hpp` | agrégation limitée par diffusion (DLA) |
| `dg/algo/Graph.hpp` | arbre couvrant minimal, paires de points, groupes connectés |
| `dg/algo/Mask.hpp` | masques : composantes connexes, cases toujours reliées, automate cellulaire |
| `dg/algo/Maze.hpp` | labyrinthes de Prim et par backtracking |
| `dg/algo/Path.hpp` | parcours en largeur, plus court chemin de Dijkstra |
| `dg/algo/Scatter.hpp` | tirage de cases espacées les unes des autres |
| `dg/algo/Relief.hpp` | bruits de Perlin et de simplex, diamond-square |
| `dg/algo/Rewrite.hpp` | L-systèmes et grammaires génératives |
| `dg/algo/Split.hpp` | découpage binaire de l'espace (BSP) |
| `dg/algo/Voronoi.hpp` | régions de Voronoï et relaxation de Lloyd |
| `dg/algo/Walk.hpp` | marche aléatoire |
| `dg/algo/Wave.hpp` | Wave Function Collapse |

## Dépendances

| Bibliothèque | Version | Rôle |
|---|---|---|
| [`dungeon-core`](https://github.com/christophedlr-ia/Dungeon-Core) | v0.1.0 | points, grilles, tirages |

Les bibliothèques de la famille sont téléchargées depuis GitHub par `cmake/DungeonLibs.cmake`,
à la version fixée dans `CMakeLists.txt` (`dg_use_library`). Quand plusieurs bibliothèques demandent
la même, la première demande l'emporte : un programme qui en utilise plusieurs les demande donc
lui-même, de `Core` à `UI`, pour choisir toutes leurs versions.

Les cinq bibliothèques de la famille, chacune dans son dépôt :

```
dungeon-core ─┬─ dungeon-algo
              └─ dungeon-map ── dungeon-render ── dungeon-ui
```

## Utilisation

```cmake
include(FetchContent)
FetchContent_Declare(dungeon_algo
    GIT_REPOSITORY https://github.com/christophedlr-ia/Dungeon-Algo.git
    GIT_TAG v0.2.0)
FetchContent_MakeAvailable(dungeon_algo)
target_link_libraries(mon-editeur PRIVATE dg::algo)
```

```cpp
#include "dg/algo/Maze.hpp"

dg::Rng rng(dg::hashText("ABC"));
dg::Mask visited(20, 15);
const auto maze = dg::growMaze({0, 0}, visited, dg::MazeStyle::Prim, rng,
    [](dg::Point from, dg::Point to) { return true; });  // passages autorisés
```

Plusieurs algorithmes reçoivent ainsi une fonction qui décrit le terrain : c'est elle qui sait
ce qu'est un mur, une porte ou un obstacle.

## Garanties

- **Une même graine donne toujours le même résultat.** Les calculs n'utilisent que des entiers,
  et l'ordre des tirages fait partie du contrat : le modifier changerait les donjons existants.
- **Les algorithmes se terminent toujours**, même sans solution : ils rendent alors un résultat vide.

## Compiler et tester

Prérequis : CMake 3.24 ou plus, Git et un compilateur C++20 (essayé avec GCC 16 sous Linux). La première configuration télécharge `dungeon-core`.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

Pour compiler avec les sources des autres bibliothèques de la famille plutôt qu'avec leurs
versions publiées, il suffit de donner le dossier où elles sont rangées côte à côte
(`Dungeon-Core`, `Dungeon-Map`…) ; une seule peut aussi être désignée :

```sh
cmake -S . -B build -DDG_LIBS_DIR=..
cmake -S . -B build -DFETCHCONTENT_SOURCE_DIR_DUNGEON_CORE=../Dungeon-Core
```

| Option | Effet |
|---|---|
| `DG_ALGO_TESTS` | compile les tests |

Les tests ne sont compilés que si la bibliothèque est le projet principal, pas quand un autre projet l'inclut.

| Test | Vérifie |
|---|---|
| `algo-grid` | masques, remplissages, chemins, reliefs et régions, comparés à des valeurs figées |
| `algo-graph` | liens entre points, labyrinthes, tuiles |
| `algo-growth` | réécritures et agrégation |
| `algo-scatter` | cases espacées, passages qui restent à travers un masque |

## Versions

| Version | Changements |
|---|---|
| v0.2.0 | `connected` (`Mask.hpp`) : des cases restent-elles d'un seul tenant ; `spacedPicks` (`Scatter.hpp`) : un tirage de cases espacées. Rien ne change pour le code existant. |
| v0.1.0 | Première version, extraite de Dungeon-Generator avec son historique. |

## Licence

MIT, voir [LICENSE](LICENSE).
