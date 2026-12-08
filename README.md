# EED461: Design and Analysis of Algorithms — Group Project (2026/2027)

Ain Shams University · Faculty of Engineering · Computer Engineering and Software Systems Program

## Overview

Group project implementing **all eight algorithmic tasks**, strictly following each task's assigned algorithmic paradigm as specified in the EED461 Project Requirements.

## Tasks & Team Assignments

| # | Task | Required Function Signature | Required Technique | Owner |
|---|---|---|---|---|
| 1 | **Coin Removal** | `removeCoins(n: int, coins: char[]) -> (possible: bool, flips: int[])` | Greedy | Mark |
| 2 | **Domino Tiling** | `tileDominoes(n: int, missing1: (row, col), missing2: (row, col)) -> (possible: bool, dominoes: (row, col)[])` | Brute Force | Mena |
| 3 | **Security Switches** | `turnOffSwitches(n: int) -> (minMoves: int, toggles: int[])` | Decrease and Conquer | Manuel |
| 4 | **Point Coloring** | `colorPoints(n: int, points: (x, y)[]) -> colors: char[]` | Iterative Improvement | Verina |
| 5 | **King Arthur's Round Table** | `seatKnights(n: int, friends: bool[][]) -> seating: int[]` | Dynamic Programming | Mariam |
| 6 | **Killing Squares** | `breakAllSquares(n: int) -> removedToothpicks: (row, col)[]` | Dynamic Programming | Maria |
| 7 | **Poisoned Wine** | `designWineTests(testers: int) -> (possible: bool, schedule, decoder)` | Divide and Conquer | Manuel |
| 8 | **Colored Tromino Tiling** | `tileTromino(n: int, missingRow: int, missingCol: int) -> tiles: Tromino[]` | Divide and Conquer | Beshoy |

## Cross-Cutting Responsibilities

| Member | Responsibility |
|---|---|
| **Mark** | Overall project coordination |
| **Mena** | GitHub repository organization |
| **Manuel** | Code integration and testing |
| **Verina** | PowerPoint design and diagrams |
| **Mariam** | Reviewing algorithm correctness & paradigm compliance |
| **Maria** | Final report compilation and PDF formatting |
| **Beshoy** | Presentation recording and demo coordination |

## Repository Structure

```text
EED461-Algorithms-Project/
├── src/        # Task implementations (Tasks 1–8)
├── inputs/     # Test inputs (at least 3 test cases per task)
└── README.md
```

## Contribution Guidelines

1. **Required Technique:** Every task must strictly use its assigned algorithmic technique, even when another approach would be shorter or faster.
2. **Meaningful Commits:** Every team member must push meaningful commits from their own GitHub-linked Git identity (`git config user.name` and `git config user.email`).
3. **Per-Task Deliverables:** Source code, assumptions, algorithm explanation, at least 3 test cases with inputs and output screenshots, and time/space complexity analysis.
