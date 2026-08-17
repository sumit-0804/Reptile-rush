# Smell report — code as received (`main`)

Commit audited: `021cd1d` (branch `main`)
Skill: `detect-code-smells`, with confidence assigned per `review-accuracy-calibration` (C4→C1).
C1 findings are not listed — per the calibration skill they are investigated or dropped, not reported.

Scope: the six C++ translation units at `main`. `Snake_game_final_code.cpp` (311 lines) is the
only one that compiles; that is itself a finding.

## Evidence gathered before reporting

Rather than eyeballing, each structural claim below was checked against the compiler:

```
$ g++ -std=c++17 -fsyntax-only -Wall -IC:/SFML/include Snake_game_final_code.cpp
(clean, no warnings)

$ g++ -std=c++17 -fsyntax-only -IC:/SFML/include main.cpp
main.cpp:62:46: error: expected '}' at end of input
main.cpp:16:12: note: to match this '{'

$ g++ -std=c++17 -fsyntax-only -IC:/SFML/include food.cpp
food.hpp:9:77: error: stray '\240' in program
food.cpp:21:1: error: stray '\240' in program

$ g++ -std=c++17 -fsyntax-only -IC:/SFML/include ui.cpp
ui.hpp:10:50: error: stray '\240' in program
```

## Findings

| # | Smell | Site | Conf. | Sev. | Why it holds |
|---|---|---|---|---|---|
| 1 | Long Method | `Snake_game_final_code.cpp:13` | C4 | HIGH | `main()` runs 13→310, 298 lines. Measured, not estimated. It performs window setup, input polling, movement, collision, scoring, rendering and UI in one scope. |
| 2 | Duplicate Code | `Snake_game_final_code.cpp:103` | C4 | HIGH | Snake spawn loop is byte-identical to the one at `Snake_game_final_code.cpp:33`. Two copies of "what a new snake is". |
| 3 | Duplicate Code | `Snake_game_final_code.cpp:112` | C4 | HIGH | Obstacle-generation loop duplicates `Snake_game_final_code.cpp:54` exactly. Same constant `10`, same colour triple. |
| 4 | Primitive Obsession | `Snake_game_final_code.cpp:33` | C3 | MEDIUM | A snake is a bare `std::vector<sf::RectangleShape>`. Its other state lives in unrelated scalars — score at `Snake_game_final_code.cpp:18`, direction at `Snake_game_final_code.cpp:83`. No type says "snake". |
| 5 | Data Clumps | `Snake_game_final_code.cpp:18` | C3 | MEDIUM | `score`, `snake` and `dir` are always read and reset together — see the restart handler at `Snake_game_final_code.cpp:119`. Three names for one concept. |
| 6 | Divergent Change | `Snake_game_final_code.cpp:13` | C3 | MEDIUM | `main()` must be edited for unrelated reasons: a rendering tweak, an input change, or a rule change all land in the same function. |
| 7 | Dead Code | `main.cpp:62` | C4 | MEDIUM | File is truncated mid-function; brace opened at `main.cpp:16` is never closed. This is the build target the README documents, and it cannot compile. |
| 8 | Dead Code | `food.hpp:9` | C4 | LOW | Two raw `0xA0` (non-breaking space) bytes inside the parameter list break the parse. Confirmed by compiler, not by eye. |
| 9 | Dead Code | `ui.hpp:10` | C4 | LOW | Same `0xA0` corruption between `UIElements&` and `ui`. |
| 10 | Dead Code | `food.cpp:21` | C4 | LOW | Four stray `0xA0` bytes before the closing brace. |
| 11 | Dead Code | `snake.cpp:13` | C3 | LOW | `moveSnake` accepts `blockSize` and `dir` and uses neither; it shifts the body and returns. The parameters are decoration. |
| 12 | Dead Code | `snake_terminal.cpp:6` | C3 | LOW | Includes `unistd.h`, `termios.h`, `sys/ioctl.h`. Cannot build on the platform this repo targets; it is a parallel implementation nothing references. |
| 13 | Temporary Field | `Snake_game_final_code.cpp:50` | C2 | NIT | `bonusActive` and the `bonusClock` at `Snake_game_final_code.cpp:51` are only meaningful while a bonus is live. Reported conditionally — this is a common and defensible pattern for a timed pickup. |

## Counts

- C4 (provable): 7 — items 1, 2, 3, 7, 8, 9, 10
- C3 (high): 5 — items 4, 5, 6, 11, 12
- C2 (conditional, NIT): 1 — item 13
- **Total reported: 13**

## Note on the single-snake assumption

The thing that matters most for this lab is not on the list above as its own entry, because it is
not one smell — it is the *shape* of items 1, 4 and 5 together. There is no place in this file
that states how many snakes exist. The number is implied by singular names, by scalar types, and
by the idiom `snake[0]` meaning "the head segment" rather than "the first player". A reader
cannot find the fact because it was never written down anywhere.
