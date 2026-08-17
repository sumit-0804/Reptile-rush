# Ubiquitous Language

Sources: this conversation (Lab 1 and Lab 2_3 discussion) and the repository at `main`.

Generated with the `ubiquitous-language` skill, then hand-edited. What was removed and why is
recorded in section 2 of `lab2_3/REPORT.md`.

## The playfield

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Grid** | The bounded square board play happens on | board, map, arena | `gridSize` — `Snake_game_final_code.cpp:17`; `rows`/`cols` — `snake_terminal.cpp:94` |
| **Cell** | One grid position; the unit of movement and collision | tile, square, pixel | `Point` — `snake_terminal.cpp:44`. *No cell type in the shipped game* — positions are float pixels, sized by `blockSize` at `Snake_game_final_code.cpp:16` ⚠ |
| **Wall** | The grid boundary; leaving it ends the game | edge, border | *(no identifier)* — an inline bounds test at `Snake_game_final_code.cpp:225` |
| **Obstacle** | A fixed blocking cell placed at random on spawn | rock, block, barrier | `obstacles` — `Snake_game_final_code.cpp:54` |

## The snake

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Snake** | A chain of cells that advances each move step and dies on collision | worm, player, entity | `class Snake` — `snake_terminal.cpp:49`; *no type* — `Snake_game_final_code.cpp:33` ⚠ |
| **Segment** | One cell of a snake's body | block, part, piece | `seg` — `Snake_game_final_code.cpp:35`; `body` — `snake_terminal.cpp:51` |
| **Head** | The leading segment; the only one that initiates a collision | front, first | `head()` — `snake_terminal.cpp:64`; `snake[0]` — `Snake_game_final_code.cpp:154` ⚠ |
| **Direction** | The heading a snake advances in on the next move step | heading, facing, dir | `enum Direction` — `Snake_game_final_code.cpp:82`; `enum class Dir` — `snake_terminal.cpp:42` ⚠ |
| **Player** | A human controlling one snake through one key set | user, participant | *(absent — domain term with no code representation at `main`)* ⚠ |

## Food and scoring

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Food** | A cell that grows the snake that reaches it and then respawns | fruit, apple, pellet | `food` — `Snake_game_final_code.cpp:42`; `class Food` — `snake_terminal.cpp:86` |
| **Bonus Food** | A short-lived, higher-value food appearing every fifth food eaten | powerup, special | `bonusFood` — `Snake_game_final_code.cpp:47`; spawn rule at `Snake_game_final_code.cpp:183` |
| **Score** | Points accumulated by one snake in the current game | points, total | `score` — `Snake_game_final_code.cpp:18` |
| **High Score** | The best score persisted across games | record, best | `highScore` — `snake_terminal.cpp:99` ⚠ |

## Game lifecycle

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Move step** | One advance of every snake by one cell | tick, frame, update | `speed` — `Snake_game_final_code.cpp:20`; accumulator `moveTimer` — `Snake_game_final_code.cpp:27` |
| **Game Over** | The terminal state entered when a snake collides | death, end, lose | `isGameOver` — `Snake_game_final_code.cpp:22` |
| **Pause** | A suspended state where movement stops but the game persists | freeze, halt | `isPaused` — `Snake_game_final_code.cpp:21` |
| **Restart** | Discarding all game state and respawning from initial conditions | reset, replay, new game | `restartButton` — `Snake_game_final_code.cpp:101` |

## Relationships

- A **Player** controls exactly one **Snake**. At `main` this is a one-to-one that exists only in the reader's head — see Code drift.
- A **Snake** is an ordered chain of one or more **Segments**; the first is its **Head**.
- A **Snake** advances one **Cell** per **Move step** in its current **Direction**. The interval shortens as **Food** is eaten, at `Snake_game_final_code.cpp:196`.
- Exactly one **Food** exists on the **Grid** at a time; eating it appends a **Segment** and adds to that snake's **Score**.
- A **Snake** whose **Head** enters a **Wall**, an **Obstacle**, or any **Segment** triggers **Game Over**.

## Example dialogue

> **Dev:** "When two snakes are on the board, whose **Score** goes up when the **Food** is eaten?"

> **Domain expert:** "The **Player** whose **Snake**'s **Head** reaches the **Cell** first. **Score** belongs to the **Snake**, not to the game."

> **Dev:** "The code has one `score` variable though. Is that a **Score** or a game total?"

> **Domain expert:** "That's the drift. It reads as a game total because there has only ever been one **Snake**. The domain always meant per-**Snake**."

> **Dev:** "And if a **Head** hits the other snake's **Segment** — is that **Game Over** for both?"

> **Domain expert:** "**Game Over** is a property of the game, but *who lost* is a property of the **Player**. The code records the first and not the second."

## Flagged ambiguities

- **"snake" is overloaded.** It names the domain entity, and it also names the specific `std::vector` at `Snake_game_final_code.cpp:33`. Once there are two snakes the word cannot do both jobs. Recommendation: keep **Snake** for the entity.
- **The `[0]` subscript is already taken.** `snake[0]` at `Snake_game_final_code.cpp:154` means *head segment*, not *first player*. Any second-player work that reuses the subscript for players collides with an established meaning.
- **"food" versus "fruit".** The assignment brief and every human in this conversation said *fruit*; all code says `food` — `Snake_game_final_code.cpp:42`. Both are in active use.
- **Two names for one heading concept.** `Direction` at `Snake_game_final_code.cpp:82` and `Dir` at `snake_terminal.cpp:42` are the same idea in two files.
- **Two incompatible ideas of what a snake is.** `snake_terminal.cpp:49` models it as a class with behaviour; `Snake_game_final_code.cpp:33` has no type at all. The repository disagrees with itself.

## Code drift

Places where the code's name for a concept is not the canonical term. Reported, not renamed.

| Canonical term | Called in code | Location | Note |
| --- | --- | --- | --- |
| **Snake** | *(no type)* | `Snake_game_final_code.cpp:33` | A raw `std::vector<sf::RectangleShape>`; its direction and score sit in unrelated scalars at `:83` and `:18` |
| **Player** | *(absent)* | — | Named constantly by humans, modelled nowhere. How many snakes exist is never written down; it is implied by singular names |
| **Food** | `food` | `Snake_game_final_code.cpp:42` | Humans say *fruit*. Code is consistent internally, so the drift is human→code, not code→code |
| **High Score** | `highScore` | `snake_terminal.cpp:99` | Exists only in the terminal build. The shipped SFML game has no persistence |
| **Direction** | `Dir` | `snake_terminal.cpp:42` | Same concept, shorter name, different file |
| **Snake** | `class Snake` | `snake_terminal.cpp:49` | The repository already contains the right abstraction — `body`, `dir`, `head()`, `collides_with_self()` — in the file nobody builds |
