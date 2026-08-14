# Dice Combinations Hint 1 (a method, not the answer)

Don't think about n = 10^6. Think about tiny n.

On paper, LIST every sequence of throws for n = 1, 2, 3, 4.
Example, n = 2: (1,1) and (2). So 2 ways.

Write the counts in a row:  n=1: ?, n=2: 2, n=3: ?, n=4: ?

While listing n = 4, group the sequences by their LAST throw. Write each group separately.
1 : 1, 2:2,3:4,4:8,5:16
n = 1, 1
n = 2, 1 1, 2
n = 3, 1 1 1, 2 1, 1 2, 3
n=4, 1 1 1 1, 1 1 2,  1 2 1, 2 1 1 ,2, 1 3,3 1 ,4
1:(1111,121,211,31),2:(112,22),3:(13),4:(4)
5: (1111,211,31,22,4,121,112,13),(1112,32,212,122,113,23),(14),(5)
6: 8