# Dice Combinations Hint 2 (the state)

Look at your n = 4 groups. The sequences ending in 1: remove that last 1. What is left?
The sequences ending in 2: remove the 2. What is left?

You should see that each group is exactly "all the ways to make a smaller sum".

So define:  dp[i] = number of ways to make sum i.
Write this in the State line. Now: how is dp[4] built from smaller dp values?

1:(111,12,21,3),2:(11,2),3:(13),4:(4)
5
5