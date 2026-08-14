# Dice Combinations Hint 4 (the trap)

The answer is huge; the problem asks for it modulo 1e9+7.

Take the mod after EVERY addition, not once at the end.
If you add six values that are each < 1e9+7 into an int without the mod, can it overflow?
