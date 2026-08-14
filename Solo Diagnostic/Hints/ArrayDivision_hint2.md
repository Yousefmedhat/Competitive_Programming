# Array Division Hint 2

check(X) = "can I cut the array into at most k pieces, each with sum <= X?"

Greedy check: walk left to right and keep adding to the current piece while its sum stays <= X.
When the next element would push it over X, close the piece and start a new one. Count the pieces.

Why is "at most k" enough when the problem says exactly k? (Hint: can you always cut a piece further?)
What if a single element is already > X?
