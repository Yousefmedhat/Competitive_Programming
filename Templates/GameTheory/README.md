# Game Theory Templates

Same house rules as `Templates/Strings/`: explicit includes (no `bits/stdc++.h`),
a `main()` demo in every file, and every claim verified against brute force.

```bash
g++ -std=c++17 -O2 -Wall GrundyPatternFinder.cpp -o gpf && ./gpf
```

---

## 1. The entire theory you need (read once, ~45 min)

**P/N positions.** A position is **LOSING** if *every* move leads to a winning
position for the opponent. It is **WINNING** if *some* move leads to a losing
position. A position with no moves is LOSING. That's all "both play optimally"
means — no lookahead, no plan. (See `CP/game_theory_intro.cpp` for this worked
out with a narrated game.)

**Grundy value / mex.**
```
grundy(s) = mex{ grundy(t) : s -> t }        mex = smallest non-negative integer not in the set
grundy(s) == 0  <=>  s is LOSING
```

**Why a number instead of just win/lose:** when a game splits into **independent
sub-games** played side by side, the whole position's Grundy value is the **XOR**
of the parts. Win/lose cannot be combined; Grundy values can. That is the only
reason Grundy theory exists.

**Nim** is then a one-liner: a pile of `n` has grundy `n`, so first player wins
iff the XOR of all piles is non-zero.

That's the whole body of theory. Everything else is pattern-finding.

---

## 2. The contest workflow — this is the actual skill

> 1. Write down the legal moves. ← **the only thinking step**
> 2. Brute-force the Grundy table for `n = 0..60`.
> 3. Print it and stare until a pattern appears.
> 4. Verify the guess against the table.
> 5. Code the one-liner.

Steps 2 and 4 are mechanical and this folder does them for you. You are not
expected to *derive* anything — Wythoff's game in `WinLoseDP.cpp` produces the
golden ratio from a brute force, and nobody derives that at a keyboard.

---

## 3. Which file

| Situation | File |
|---|---|
| Position is **one integer**, fixed move set | `GrundyPatternFinder.cpp` |
| It's Nim or a **named variant** (misère, Bash, staircase, Moore) | `Nim.cpp` |
| Position is a **pair/tuple/graph node/string** | `WinLoseDP.cpp` |
| Players **cut edges of a tree** | `TreeGrundy.cpp` |

### What each gives you

**`GrundyPatternFinder.cpp`** — the workhorse. Supply a `moves(n)` lambda, get
the table, `findPeriod()` for automatic periodicity detection, `verify()` to
check a guessed losing-condition, `verifyGrundy()` to check a closed form.

**`Nim.cpp`** — normal Nim, misère Nim, Bash game, staircase Nim, limited Nim,
Moore's Nim_k, plus `nimWinningMove()`. Recognize these and skip the brute force.
Both main rules verified exhaustively against brute force.

**`WinLoseDP.cpp`** — `GameSolver<T>` templated on any state type with `operator<`.
Memoized Grundy over arbitrary state graphs. **State graph must be acyclic.**

**`TreeGrundy.cpp`** — the colon principle, `grundy(v) = XOR (grundy(c) + 1)`.
Recursive and iterative versions; confirmed on 200 random trees.

---

## 4. Traps

1. **Normal vs misère.** Everything here assumes *last to move WINS*. If the
   statement says the last player to move loses, only Nim has a clean answer
   (`misereNimFirstWins`) — general misère games are genuinely hard and Grundy
   theory does **not** carry over. Read that sentence in the statement twice.
2. **Acyclicity.** `WinLoseDP` recurses forever if a move can return to an
   earlier state. Every move must strictly decrease something.
3. **A pattern verified to n=60 is a strong hint, not a proof.** Normally enough
   for a contest. If the judge disagrees, raise N and look again.
4. **Patterns often start late.** `findPeriod()` reports a start offset for that
   reason — don't assume the cycle holds from n=0. (`GrundyPatternFinder` demo
   Game 3 shows `n=0` being the lone exception.)
5. **Grundy values are only needed when games are summed.** One game, never
   combined? `winning()` is enough.
6. **Tree games: the root matters.** Re-rooting changes the answer.

---

## 5. The ECPC problems these target

| Set | Problem | Solvers | Lvl | File |
|---|---|---|---|---|
| Q6 | F Firas Market's Binary Game | 215 | **3** | `GrundyPatternFinder.cpp` |
| Q1 | D Temporal Paradox | 126 | **3** | `Nim.cpp` / pattern finder |
| Q8 | B The Tree of Baghdad | 80 | 4 | `TreeGrundy.cpp` |
| Q3 | J Hagras Game | 72 | 4 | `WinLoseDP.cpp` (2-coordinate) |
| 2026 D1 | A Astra Colony | 40 | 4 | `WinLoseDP.cpp` + combinatorics |

Game theory appears in 4 of 9 ECPC sets and — unlike strings — has **no Level 5
problems at all**. Every one sits in the band that's actually reachable.
