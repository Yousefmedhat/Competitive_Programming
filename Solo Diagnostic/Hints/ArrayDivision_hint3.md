# Array Division Hint 3 (bounds + trap)

Invariant: check(lo) = false, check(hi) = true. The answer is hi.

- hi = sum of the whole array (one piece is always <= that, and k pieces are fine).
- lo = max element - 1 (some single element would already be too big).

Trap: n = 2e5 and values up to 1e9, so the sum reaches 2e14. Which type?
