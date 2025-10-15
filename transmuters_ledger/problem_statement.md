# Transmuter’s Ledger

Time Limit: **2 seconds**

Memory Limit: **32 MB**

In the vaults of the Guild of Transmuters lie three kinds of reactive shards: alpha, beta, and gamma. When a technician bridges two unlike shards, energy flashes, one shard is consumed, and the other mutates into the third kind not involved in the bridge:
- alpha with beta yields gamma
- beta with gamma yields alpha
- gamma with alpha yields beta

Bridging two shards of the same kind is never performed. Each bridge reduces the total number of shards by exactly 1.

For safety, the Guild imposes budgets on how many bridges of each unlike pair may be made:
- at most $L_{ab}$ bridges between alpha and beta
- at most $L_{bc}$ bridges between beta and gamma
- at most $L_{ca}$ bridges between gamma and alpha

You are given the starting numbers $A$, $B$, $C$ of alpha, beta, and gamma shards. Determine whether it is possible to end with a uniform rack (all remaining shards of a single kind) without exceeding any budget, and if so, compute the minimum number of bridges needed. If it is impossible, output $-1$.

**Input Format:-**
- First line: three integers $A$ $B$ $C$
- Second line: three integers $L_{ab}$ $L_{bc}$ $L_{ca}$

**Output Format:-**
- One integer: the minimum number of bridges to reach a uniform rack without exceeding any budget, or $-1$ if it cannot be done.

**Constraints:-**
- $0 \le A, B, C \le 2^{31}$
- $A + B + C > 0$
- $0 \le L_{ab}, L_{bc}, L_{ca} \le 2^{31}$
**Examples:-**
 - **Input:**
```
1 2 0
1 1 0
```

 - **Output:**
```
2
```

**Explanation:**
In the first example, starting from $(A,B,C) = (1,2,0)$ with budgets $L_{ab}=1$, $L_{bc}=1$, $L_{ca}=0$, perform:
- Bridge alpha–beta once → $(0,1,1)$.
- Bridge beta–gamma once → $(1,0,0)$, uniform in alpha.
This uses exactly the available AB and BC budgets. One bridge cannot suffice (the only possible first move AB leaves two different types), so 2 is minimal.

 - **Input:**
```
1 2 1
0 2 0
```

 - **Output:**
```
-1
```

**Explanation:**
In the second example, only beta–gamma bridges are allowed $(L_{ab}=0, L_{ca}=0)$. Check each possible final type:
- All alpha would require exactly $(B+C)/2 = 1.5$ beta–gamma bridges (not an integer) → impossible by parity.
- All beta would require $(A+C)/2 = 1$ gamma–alpha bridge, but $L_{ca}=0$ → impossible.
- All gamma would require $(A+B)/2 = 1.5$ alpha–beta bridges (non-integer and $L_{ab}=0$) → impossible.
Hence no sequence can reach a uniform rack, so the answer is −1.