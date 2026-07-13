# ArtifactManager

A C++ console application that simulates the artifact and personnel management system of a research institution (e.g., a museum or archaeological lab). Artifacts are stored in a self-balancing **AVL Tree**, researchers are stored in a self-balancing **Red-Black Tree**, and researchers themselves manage their artifact assignments through a **dynamically allocated array**. The system is driven entirely by a simple line-based text command protocol.

## Overview

The project models two related entity types:

- **Artifacts** — uniquely identified by an integer `artifactID`, with a name, a rarity level, a research value, and an optional assignment to a researcher.
- **Researchers** — uniquely identified by a `fullName`, with a supervision `capacity` and a list of artifact IDs currently assigned to them.

Artifacts are indexed by ID in an **AVL Tree** for fast, balanced lookup, insertion, and deletion. Researchers are indexed by name in a **Red-Black Tree**, giving the same asymptotic guarantees using a different self-balancing strategy. The two structures are kept in sync by the `ArtifactManager` façade class, which parses text commands and coordinates cross-structure operations (e.g., assigning an artifact updates both the artifact's `assignedToName` field and the researcher's internal assignment list).

## Architecture

```
ArtifactManager        <- command parser / façade, owns both trees
 ├── AVLTree            <- keyed by Artifact::artifactID
 │    └── ArtifactNode  <- Artifact + left/right + height
 └── RedBlackTree        <- keyed by Researcher::fullName
      └── ResearcherNode <- Researcher + left/right/parent + color

Artifact                 <- POD-style struct: id, name, rarity, value, assignee
Researcher                <- struct with a dynamic int[] of assigned artifact IDs
```

### Files

| File | Responsibility |
|---|---|
| `Artifact.h` / `.cpp` | Artifact data record and value-update logic |
| `Researcher.h` / `.cpp` | Researcher data record and its dynamic assignment list (copy constructor, destructor, add/remove/has helpers) |
| `AVLTree.h` / `.cpp` | Self-balancing BST keyed by `artifactID`; insert/remove with rotations, lookup, aggregate stats, traversals |
| `RedBlackTree.h` / `.cpp` | Self-balancing BST keyed by `fullName`; insert/remove with red-black fixups, lookup, aggregate stats, pre-order traversal |
| `ArtifactManager.h` / `.cpp` | Tokenizes input lines, dispatches to command handlers, and keeps both trees consistent |

## Data Structures & Design Notes

### AVL Tree (Artifacts)

- Classic height-balanced BST; each node stores its subtree `height`, and `getBalance()` computes the left/right height difference.
- `insert()` and `remove()` are recursive, rebalancing bottom-up with single (`rotateLeft` / `rotateRight`) and double rotations as needed after every structural change.
- `removeArtifact()` uses the standard "replace with in-order successor" strategy when a node has two children.
- Supports point lookups (`findArtifact`), in-order-based ascending traversal for unassigned artifacts (`printUnassigned`), and aggregate helpers (`getArtifactCount`, `getTotalRarity`).
- `setAssignedTo()` also bumps `researchValue` by the artifact's `rarityLevel` at the moment of assignment (an artifact becomes more valuable to the institution once it's put under active research).

### Red-Black Tree (Researchers)

- Standard red-black tree keyed by `fullName` (lexicographic ordering), with the usual invariants (root is black, red nodes have black children, equal black-height on all root-to-leaf paths).
- `insertResearcher()` performs a BST insert followed by `insertFixup()` (recolor / rotate to restore invariants).
- `removeResearcher()` implements full red-black deletion, including the two-child successor-splice case, and calls `deleteFixup()` whenever a black node is removed to restore black-height balance.
- Exposes aggregate helpers (`getResearcherCount`, `getTotalLoad`) and a pre-order traversal for reporting.

### Researcher's Assignment List

- `Researcher` owns a heap-allocated `int* assignedArtifacts` sized to its `capacity`, following the Rule of Three (custom copy constructor and destructor; no move semantics implemented).
- `addArtifact` / `removeArtifact` are linear scans over this array — acceptable given `capacity` is expected to be small relative to the total artifact count.

## Command Reference

Commands are whitespace-tokenized lines (up to 10 tokens) fed to `ArtifactManager::parseAndExecute()`.

| Command | Arguments | Effect |
|---|---|---|
| `ADD_ARTIFACT` | `id name rarity value` | Inserts a new artifact into the AVL tree. Fails if `id` already exists. |
| `REMOVE_ARTIFACT` | `id` | Removes the artifact; if it was assigned, also detaches it from its researcher's list. |
| `HIRE_RESEARCHER` | `name capacity` | Inserts a new researcher into the Red-Black tree. Fails if `name` already exists. |
| `FIRE_RESEARCHER` | `name` | Removes the researcher and clears the `assignedToName` on every artifact they supervised. |
| `REQUEST` | `researcher id` | Assigns an unassigned artifact to a researcher, if the researcher has spare capacity. |
| `RETURN` | `researcher id` | Un-assigns an artifact, but only if it is currently assigned to that exact researcher. |
| `RETURN_ALL` | `researcher` | Clears every artifact currently assigned to a researcher. |
| `RESEARCHER_LOAD` | `researcher` | Prints how many artifacts a researcher currently supervises. |
| `MATCH_RARITY` | `min_rarity` | Reports on artifacts (see *Known Limitations* below). |
| `PRINT_UNASSIGNED` | — | Prints all unassigned artifacts in ascending `artifactID` order. |
| `PRINT_STATS` | — | Prints artifact/researcher counts, average rarity, average researcher load, the researcher list (Red-Black pre-order), and the artifact list (AVL post-order). |
| `CLEAR` | — | Empties both trees. |

Unrecognized commands print `Error: Unknown command '<cmd>'`.

## Building

The project has no external dependencies beyond the C++ standard library.

```bash
g++ -std=c++17 -Wall -Wextra -o artifact_manager \
    Artifact.cpp Researcher.cpp AVLTree.cpp RedBlackTree.cpp ArtifactManager.cpp main.cpp
```

> Note: `main.cpp` (the entry point that reads stdin lines and calls `parseAndExecute`) is not included in this file set and should be added separately, or replaced with your own driver/test harness.

## Complexity

| Operation | AVL Tree (Artifacts) | Red-Black Tree (Researchers) |
|---|---|---|
| Insert | O(log n) | O(log n) |
| Remove | O(log n) | O(log n) |
| Find | O(log n) | O(log n) |
| Full traversal (stats/print) | O(n) | O(n) |

`Researcher::addArtifact` / `removeArtifact` are O(capacity) due to the linear array scan.

## Known Limitations

- **`MATCH_RARITY`** currently ignores its `min_rarity` argument entirely — it calls the same full post-order traversal used internally by `PRINT_STATS` rather than filtering artifacts by rarity. This looks like an incomplete implementation and is worth revisiting if rarity-based matching/reporting is a required feature.
- `ArtifactManager::tokenize` silently truncates any line with more than 10 whitespace-separated tokens.
- Command handlers generally assume well-formed input (e.g., `std::stoi` on argument tokens) and do not guard against missing arguments beyond a few explicit `count` checks, so malformed commands may throw rather than print a friendly error.
- `Researcher` implements copy construction/destruction but not move semantics, so copies of researchers with large capacities involve a full heap array duplication.

## License

Academic project — license terms per course/institution policy.
