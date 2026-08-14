# Factory Machines Hint 3 (the trap)

Binary search on the answer T. You need lo, hi, and a check(T).

- What is a safe hi? (One machine alone, the fastest one, making all t products.)
- hi can reach 1e18. Your sum in check(T) can overflow long long. How do you stop it early?
