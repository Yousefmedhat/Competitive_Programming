# Dice Combinations Hint 3 (transition + base)

The last throw d can be 1..6, and what comes before it makes sum i - d:

    dp[i] = dp[i-1] + dp[i-2] + ... + dp[i-6]   (only terms with i - d >= 0)

Base case: dp[0] = 1. Why 1 and not 0? (Think: how many ways to throw nothing, and check dp[1] comes out right.)

Fill dp from small i to large i, because each value needs the smaller ones first.
