# Lab 2_3 — Reptile-rush (fork of `krishadoshi16/Reptile-rush`)

---

## 1. Tool and install route — [3]

| | |
|---|---|
| Agent used for run 2 | Claude Code (CLI), model Claude Opus 5 |
| `ubiquitous-language` install route | `~/.claude/skills/ubiquitous-language/`, copied from the course repo |
| `refactoring/` pack install route | `~/.claude/skills/`, but **not** as a single `refactoring/` folder — see below |

Two things did not work the obvious way and are worth recording.

**The pack does not install as a pack.** Copying `skills/refactoring/` into `~/.claude/skills/`
registered nothing. Claude Code only discovers a skill whose directory *directly* contains
`SKILL.md`, and the pack nests them one level down (`refactoring/detect-code-smells/SKILL.md`).
Invoking `detect-code-smells` returned `Unknown skill`. Fix was to also install each sub-skill
as its own top-level directory, after which it resolved.

**`ubiquitous-language` cannot be agent-invoked, by design.** It ships with
`disable-model-invocation: true`. The assistant's attempt to call it was refused with
"Ask the user to run /ubiquitous-language themselves … Do not replicate this skill's workflow by
other means." I ran `/ubiquitous-language` myself; the glossary in commit 1 is that skill's
output, hand-edited. It was not hand-written around the block.

No orchestrator tool was used.

---

## 2. What I changed in the glossary — [4]

Three corrections, all of the same kind — the generated file cited *mechanisms* as if they were
*named concepts*.

I removed the term **Tick** entirely. It was an invention: nothing in the code or the conversation
calls it that. The concept is real, so I kept it under the name the code actually supports,
**Move step**, citing `speed` and `moveTimer`. I corrected **Cell**, which cited `blockSize` — that
is the *size* of a cell, not a cell; the only real cell type is `Point` in the terminal build, and
the shipped game has none. I corrected **Wall**, which cited `Snake_game_final_code.cpp:225` as
though an identifier existed; it is an inline bounds test, now marked *(no identifier)*.

I kept **Player** despite it having no code representation at all, because that absence is the
finding this whole lab turns on.

---

## 3. Smell delta — [6]

Reports: `lab2_3/audits/main.md` (13 findings) and `lab2_3/audits/lab1-head.md` (16 findings).

| | count | representative site (`file:line`) |
|---|---|---|
| Smells my Lab-1 PR **introduced** | 3 | `Snake_game_final_code.cpp:236` — `snake[1-p]` hard-codes "the other snake" as arithmetic |
| Smells my Lab-1 PR **left untouched** | 13 | `Snake_game_final_code.cpp:13` — `main()`, 298 lines before, 318 after |
| Smells my Lab-1 PR **removed** | 0 | — |

Of the 13 untouched, 2 measurably worsened: Primitive Obsession at `Snake_game_final_code.cpp:35`
and Data Clumps at `Snake_game_final_code.cpp:19` both widened from one untyped snake into three
parallel arrays that must be indexed in lockstep.

---

## 4. Rejected candidates — [6]

| smell reported | `file:line` | why it does not hold |
|---|---|---|
| Switch Statement | `Snake_game_final_code.cpp:155` | `Direction` is a closed four-value enum that has never gained a case; replacing it with polymorphism adds four classes and a vtable to express `x -= 20` |
| Data Class | `ui.hpp:4` | `UIElements` is a six-field aggregate constructed once and drawn once. There is no behaviour anywhere to move into it, so "move methods in" has no referent |
| Feature Envy | `Snake_game_final_code.cpp:251` | The draw loop reads each shape's data and calls `window.draw`. That is the SFML rendering contract, not misplaced responsibility — flagging it is framework ignorance |
| Long Parameter List | `Snake_game_final_code.cpp:26` | `spawn(Snake&, int, int)` takes three parameters against a stated threshold of four or more. The rule simply does not fire |

---

## 5. Commit map — [7]

| # | sha | subject | what it is |
|---|---|---|---|
| 1 | ee2993c | docs(lab2_3): add reviewed ubiquitous language glossary | glossary |
| 2 | dc6ba58 | docs(lab2_3): add smell report for code as received at main | smell report |
| 3 | 6ed3329 | refactor: give each snake a type so the snake count lives in one place | **the refactor, alone** |
| 4 | cd6aa85 | feat: add second snake controlled by WASD | **the feature, alone** |

---

## 6. Two-run measurement — [4]

| | Run 1 (Lab 1) | Run 2 (commit 4) |
|---|---|---|
| Smells introduced | 3 | 1 |
| Lines changed, `git diff --shortstat -w` | 57+ / 37− (94) | 18+ / 5− (23) |
| Lines changed, **raw** (no `-w`) | 57+ / 37− (94) | 18+ / 5− (23) |
| Functions reached | 1 (`main`) | 1 (`main`) |
| Prompts to working code | 6 | 2 |
| Wall-clock time | ~2.5 h | ~1.5 h |

Commit 3 (the refactor) on its own: 80+ / 55− lines `-w`, 135+ / 110− raw.

The one smell run 2 introduced is Duplicate Code at `Snake_game_final_code.cpp:233`: the block
`{ isGameOver = true; loser = (int)p; }` now appears four times. I left it rather than extract a
helper, because that would be tidying beyond the feature.

The raw/`-w` gap on commit 3 is real re-indentation: moving code inside `for (size_t p …)` shifted
55 lines. Commit 4 has no gap at all, same as Lab 1 — neither feature commit reformatted anything.

---

## 7. Analysis Q1–Q2 — [5]

**Q1. Which smell did commit 3 actually fix?** Primitive Obsession at
`Snake_game_final_code.cpp:33`, and with it the Duplicate Code at `Snake_game_final_code.cpp:103`.
Before, a snake was a bare `std::vector<sf::RectangleShape>` with direction and score in unrelated
scalars, and "how many snakes exist" was written nowhere — implied by singular names and by
`snake[0]` meaning *head segment*. Lab 1 measured that cost: 24 hunks, because every site assuming
one snake had to be found by reading. Now `struct Snake` owns body, direction, score, keys, colour
and offset, `spawn()` is the single description of a new snake, and `players.size()` states how many
exist. A third snake is one `push_back`.

**Q2. Compare commit 4 to the Lab-1 diff.** Same feature, same repository: 94 lines changed became
23, and 24 hunks became 5. The saving is not the line count — it is *which* lines. Lab 1 edited
input, movement, growth, three collision checks, two draw blocks, the HUD, game-over text and the
restart handler, each because it had a snake count baked in. None appear in commit 4. What remains
is only what a second player needs: one vector entry, a snake-versus-snake rule, a record of who
lost, two label strings.

It got worse in one respect: design-first cost 137 lines to Lab 1's 94, because commit 3 must be
paid for. The return comes on the next change — a third snake is one line here, five coordinated
edits on the Lab-1 branch.

---

## 8. Analysis Q3–Q4 — [5]

**Q3. Did the assistant suggest restructuring before adding the feature?** No. Reading back through
Lab-1 `LLM-LOG.md`, my prompt 1 asked it to "change the code so that the number of lines of change
is minimal", and it delivered exactly that — parallel arrays indexed by player. It named
`struct Snake` only afterwards, in the Q4 post-mortem. I optimised for diff size and got it; the
assistant never questioned the objective. What had to differ is the order of my questions: asking
"what makes this change expensive?" *before* asking for the change, not after.

**Q4. How do you know commit 3 did not change behaviour?** I do not know it. There are no tests in
this repository, so nothing can fail. I have three weak signals: it compiles clean under `-Wall`, it
launches and plays, and I can argue two equivalences on paper — the gradient `colour.g * shade / 180`
reduces to the original `(0, shade, 0)` for green, and the score string is byte-identical while
`players.size() == 1`. That is reasoning plus a spot-check, not knowledge. To actually know I would
need a golden-trace test: fix the seed, replay a recorded key sequence against both binaries, compare
positions and score every tick. That is impossible today — `srand(time(0))` at
`Snake_game_final_code.cpp:38` makes every run differ, so the first step toward testability is making
the seed injectable.

---

## If you did not finish

Finished. All four commits are in order, the game builds and runs at both commit 3 and commit 4,
and the checker passes. The one thing I could not do is prove commit 3 preserved behaviour; Q4
says so plainly rather than implying the manual play-test was verification.
