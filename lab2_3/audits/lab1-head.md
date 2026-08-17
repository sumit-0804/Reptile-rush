# Smell report — after the Lab-1 PR (`feat/multiplayer` head)

Commit audited: `28a6b4f`
Skill: `detect-code-smells`, confidence per `review-accuracy-calibration` (C4→C1). C1 dropped.

`Snake_game_final_code.cpp` is 331 lines here, up from 311 at `main`. `main()` spans 13→330,
so **318 lines, up from 298**. Lab 1 added a second snake without adding any structure to hold it.

## Carried over from `main`, untouched

| # | Smell | Site | Conf. | Sev. | Change vs `main` |
| --- | --- | --- | --- | --- | --- |
| 1 | Long Method | `Snake_game_final_code.cpp:13` | C4 | HIGH | Worse — 318 lines, was 298 |
| 2 | Duplicate Code | `Snake_game_final_code.cpp:108` | C4 | HIGH | Unchanged — still a second copy of the spawn loop from `Snake_game_final_code.cpp:35` |
| 3 | Duplicate Code | `Snake_game_final_code.cpp:122` | C4 | HIGH | Unchanged — obstacle loop still duplicates `Snake_game_final_code.cpp:62` |
| 4 | Divergent Change | `Snake_game_final_code.cpp:13` | C3 | MEDIUM | Unchanged |
| 5 | Temporary Field | `Snake_game_final_code.cpp:53` | C2 | NIT | Unchanged |
| 6 | Dead Code | `main.cpp:62` | C4 | MEDIUM | Unchanged — still truncated |
| 7 | Dead Code | `food.hpp:9` | C4 | LOW | Unchanged — stray `0xA0` |
| 8 | Dead Code | `ui.hpp:10` | C4 | LOW | Unchanged |
| 9 | Dead Code | `food.cpp:21` | C4 | LOW | Unchanged |
| 10 | Dead Code | `snake.cpp:13` | C3 | LOW | Unchanged — `moveSnake` still ignores both parameters |
| 11 | Dead Code | `snake_terminal.cpp:6` | C3 | LOW | Unchanged — still POSIX-only |

## Worsened by the Lab-1 PR

| # | Smell | Site | Conf. | Sev. | Why |
| --- | --- | --- | --- | --- | --- |
| 12 | Primitive Obsession | `Snake_game_final_code.cpp:35` | C3 | MEDIUM | Was one untyped snake; now three parallel arrays — bodies at `Snake_game_final_code.cpp:35`, scores at `Snake_game_final_code.cpp:19`, directions at `Snake_game_final_code.cpp:86` — that must all be indexed by the same `p` to stay consistent |
| 13 | Data Clumps | `Snake_game_final_code.cpp:19` | C3 | MEDIUM | The clump got wider. Nothing binds `score[p]`, `snake[p]` and `dir[p]` together except the discipline of the person editing |

## Introduced by the Lab-1 PR

| # | Smell | Site | Conf. | Sev. | Why |
| --- | --- | --- | --- | --- | --- |
| 14 | Shotgun Surgery | `Snake_game_final_code.cpp:18` | C3 | HIGH | Adding a third snake now requires coordinated edits in five places: the count at `Snake_game_final_code.cpp:18`, direction seeding at `Snake_game_final_code.cpp:86`, the key map at `Snake_game_final_code.cpp:146`, the other-snake expression at `Snake_game_final_code.cpp:236`, and the colour choice at `Snake_game_final_code.cpp:272`. Miss one and it compiles but misbehaves |
| 15 | Primitive Obsession | `Snake_game_final_code.cpp:236` | C4 | MEDIUM | `snake[1-p]` encodes "the other snake" as integer arithmetic. Correct only for exactly two players; silently wrong for three |
| 16 | Duplicate Code | `Snake_game_final_code.cpp:233` | C4 | MEDIUM | `{ isGameOver = true; loser = p; }` appears four times — also at `Snake_game_final_code.cpp:238`, `Snake_game_final_code.cpp:242`, `Snake_game_final_code.cpp:247` |

## Counts

| | Count |
| --- | --- |
| Untouched | 11 |
| Worsened | 2 |
| **Introduced** | **3** |
| Removed | 0 |
| Total reported | 16 |

## Note

Lab 1 was measured a success on diff size: 57 insertions, 37 deletions, one function reached.
That measurement is accurate and it hides everything above. The feature was bought by spreading
the single-snake assumption into a two-snake assumption, which is the same defect with a larger
constant. `snake[1-p]` at `Snake_game_final_code.cpp:236` is the clearest evidence: it is not
a generalisation, it is a hard-coded pair wearing a loop.
