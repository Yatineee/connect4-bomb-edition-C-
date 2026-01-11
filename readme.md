# 🎮 Connect-4: Bomb Edition — C++ (OO + Imperative)

> MMU · 6G6Z0036 Programming Languages and Paradigms  
> Assessment 1CWK100 – **Language 1**  
> Author: **Qian Huang**

---

## 0) Task Summary

This project extends the traditional **Connect-4** game by introducing a *bomb rule*: when a connect-4 is formed, there is a probability that the four tokens **explode and vanish**. If an explosion occurs, the cells above fall due to **gravity**, and play continues. If the connect-4 is **not bombed**, the current player wins.

After each bomb check, the **next bomb probability is re-randomised**, introducing controlled randomness while preserving deterministic turn-based gameplay.

Additional features include:
- **Configurable board size** (not limited to 6×7)
- **Policy-based bomb logic**, allowing deterministic or random behaviour

---

## 1) Architecture Overview (Clean Architecture)

```
include/
 ├─ app/
 │   ├─ Game.hpp              // Use-case orchestration (turns, win logic, bomb resolution)
 │   ├─ GameApp.hpp           // Application runner (composition root)
 │   ├─ IGameObserver.hpp     // Observer interface (UI decoupling)
 │   └─ ConsoleObserver.hpp   // Console UI + HUD
 └─ domain/
     ├─ Board.hpp             // Core domain model (grid, gravity, connect-4 detection)
     ├─ Player.hpp            // Entity (colour, identity)
     ├─ Color.hpp             // enum class Color
     ├─ IBombPolicy.hpp       // Strategy interface (bomb abstraction)
     └─ RandomBombPolicy.hpp  // Probabilistic bomb strategy

src/
 ├─ app/Game.cpp
 ├─ app/GameApp.cpp
 ├─ app/ConsoleObserver.cpp
 ├─ domain/Board.cpp
 ├─ domain/Player.cpp
 ├─ domain/RandomBombPolicy.cpp
 └─ main.cpp
```

### Key design patterns

- **Strategy Pattern**  
  Bomb behaviour is abstracted behind `IBombPolicy`, enabling interchangeable strategies.

- **Observer Pattern**  
  Game logic emits events without depending on presentation logic.

- **Clean Architecture Dependency Rule**  
  Application layer depends on domain abstractions; the domain layer is independent of I/O.

- **Composition Root**  
  `GameApp` centralises object creation and runtime configuration, keeping `main()` minimal.

---

## 2) Game Flow

1. Players alternate turns and place a token using `Board::drop`.
2. After each move, the board is scanned for connect-4 formations.
3. If one or more connect-4 lines exist for the **current player**:
   - The bomb policy is **rolled once per move**.
   - If the result is **bombed**:
     - All connect-4 cells are removed.
     - Gravity is applied.
     - The next bomb probability is refreshed internally.
     - The game continues.
   - If the result is **safe**:
     - The current player wins immediately.
4. If the board becomes full, the game ends in a draw.

Only **meaningful events** (e.g. an actual bomb explosion) are reported to the user, avoiding redundant output on normal win paths.

---

## 3) Core Classes and Responsibilities

### `Board` — Imperative Domain Model
- Maintains mutable grid state.
- Implements gravity and explosion mechanics.
- Detects connect-4 formations.

### `IBombPolicy` / `RandomBombPolicy`
- Encapsulates probabilistic behaviour.
- Uses a Bernoulli trial with a mutable probability.
- Probability is refreshed after each roll.

### `Game`
- Coordinates turn order, rule evaluation, and observer notifications.
- Owns the bomb policy via `std::unique_ptr` (RAII-safe).
- Acts as the primary **use-case interactor**.

### `ConsoleObserver`
- Handles all presentation logic.
- Displays board state and contextual HUD information.
- Suppresses irrelevant output after terminal states (win/draw).

---

## 4) Paradigm Justification — OO + Imperative

This solution intentionally combines **imperative programming** with **object-oriented design**.

The imperative paradigm models the evolving game state: token placement, gravity resolution, and cell removal are expressed through explicit state-mutating operations, making control flow transparent and easy to reason about.

The object-oriented paradigm provides structure and extensibility: state and behaviour are encapsulated within domain entities (`Board`, `Player`); polymorphism enables interchangeable bomb strategies via `IBombPolicy`; and high-level game rules are coordinated through a dedicated use-case class (`Game`).

By separating orchestration, domain logic, and presentation concerns, the design achieves clarity, modularity, and testability while remaining faithful to the paradigms studied in this module.

---

## 5) Build & Run

```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/connect4.exe
```

Optional board size:
```bash
./build/connect4.exe 4 4
```

**Requirements**
- C++20
- Standard library `<random>`
- MinGW / Ninja on Windows


---

## 6) Testing Scenarios (Deterministic Demo Runner)

This project uses a **deterministic demo runner** (`DemoRunner`) instead of a full automated test framework.
Each scenario is **fully reproducible** and designed to visually demonstrate core rule behaviour.

All demos are executed via predefined move sequences and a
`SequenceBombPolicy`, ensuring **no randomness during testing**.

### How to Run the Demo Scenarios

After building the project, a specific demo scenario can be executed by
passing its name as a command-line argument:

```bash
./build/connect4.exe <scenario_name>
```

Available scenarios:

```bash

./build/connect4.exe s1_safe_win_4x4
./build/connect4.exe s2_bomb_then_continue_6x7
```
Each command runs a single, deterministic test scenario and prints
the full board evolution, bomb events, and terminal conditions
directly to the console.

### Scenario A — Safe Win on Custom Board (`s1_safe_win_4x4`)

**Purpose**
- Verify **non-standard board size** support (4×4).
- Verify **standard Connect-4 win path** when no bomb occurs.

**Configuration**
- Board size: **4 × 4**
- Bomb sequence: `{ false }` (first connect-4 is safe)
- Probability sequence: `{ 0.50 }` (display only)

**Expected Behaviour**
- Red forms a vertical connect-4.
- Bomb check resolves as **SAFE**.
- Game terminates immediately with a win.
- No explosion or gravity logic is triggered.

---

### Scenario B — Bomb Explosion with Game Continuation (`s2_bomb_then_continue_6x7`)

**Purpose**
- Verify **bomb-triggered explosion logic**.
- Verify **gravity resolution** after cell removal.
- Verify that the game **continues after a bombed connect-4**.

**Configuration**
- Board size: **6 × 7**
- Bomb sequence: `{ true }` (first connect-4 explodes)
- Probability sequence: `{ 1.00, 1.00 }` (display only)

**Expected Behaviour**
- A connect-4 is formed during play.
- Bomb check resolves as **BOOM**.
- All connect-4 cells are removed.
- Gravity is applied to remaining tokens.
- The game continues with subsequent moves.
- No immediate win is declared after the explosion.

---

### Testing Philosophy

- Tests are **scenario-driven**, not assertion-heavy.
- Focus is on **rule correctness and state transitions**, not unit isolation.
- Deterministic policies eliminate flakiness and make behaviour inspectable.
- Console output acts as a **traceable execution log** for assessment review.

This approach prioritises **clarity, reproducibility, and architectural alignment**
over exhaustive automated testing, which is appropriate for the scope and
paradigm focus of this assessment.


## 7) Assessment Mapping

- **Code Design (15%)**  
  Clean Architecture, design patterns, clear separation of concerns.

- **Implementation (60%)**  
  Correct imperative logic, safe memory management, robust OO structure.

- **Analysis (25%)**  
  Paradigm justification grounded in concrete implementation decisions.

---

© 2026 Qian Huang — Manchester Metropolitan University  
Educational Use Only

