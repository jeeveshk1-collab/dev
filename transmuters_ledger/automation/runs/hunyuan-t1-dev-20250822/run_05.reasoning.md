 We are going to model the problem as follows:

 Let:
   A, B, C be the initial counts of alpha, beta, gamma shards.

 We have three types of operations:
   Operation AB: bridge alpha and beta -> consumes one alpha and one beta, produces one gamma. (so A--, B--, C++)
   Operation BC: bridge beta and gamma -> consumes one beta and one gamma, produces one alpha. (so B--, C--, A++)
   Operation CA: bridge gamma and alpha -> consumes one gamma and one alpha, produces one beta. (so C--, A--, B++)

 However, note that the problem states:
   - alpha with beta yields gamma
   - beta with gamma yields alpha
   - gamma with alpha yields beta

 So we can also think of the operations as:

   AB: (A, B, C) -> (A-1, B-1, C+1)
   BC: (A, B, C) -> (A+1, B-1, C-1)
   CA: (A, B, C) -> (A-1, B+1, C-1)

 But note: the operation BC: we start with beta and gamma and get alpha. So we remove one beta and one gamma and add one alpha.

 However, observe that the total number of shards decreases by one each time.

 We wish to end with a uniform rack: meaning all shards are either alpha, or beta, or gamma.

 Therefore, we have three possible goals:
   Goal 1: (x, 0, 0) for some x>=1.
   Goal 2: (0, y, 0) for some y>=1.
   Goal 3: (0, 0, z) for some z>=1.

 How do we relate the operations to the goals?

 Note: Each operation changes the counts. We can also note that the operations are linear and we can express the state in terms of differences.

 Alternatively, we can use invariants.

 Let us define:
   Let x = A, y = B, z = C.

 Operation AB: 
   (x, y, z) -> (x-1, y-1, z+1)

 Operation BC:
   (x, y, z) -> (x+1, y-1, z-1)

 Operation CA:
   (x, y, z) -> (x-1, y+1, z-1)

 Notice that if we look at the residues modulo 2, we might get an invariant? Actually, we can also consider:

   Consider the differences: 
     d1 = x - y
     d2 = y - z
     d3 = z - x

 But note: d1 + d2 + d3 = 0.

 Alternatively, we can consider modulo 3? 

 However, note that the problem constraints are huge (up to 2^31) so we need a mathematical insight.

 Insight:

 Each operation is essentially a transfer of one shard from two types to the third. 

 We can also note that the entire process can be thought of as moving towards one of the goals.

 Let us denote:
   Let n = A+B+C (total shards initially). After k operations, we have n - k shards.

 For goal 1: we want (n-k, 0, 0). Similarly for the others.

 How do we get there?

 We can model the state by the counts and the constraints on the operations.

 However, note that we have three operations and three constraints (L_ab, L_bc, L_ca).

 We can also note that the operations are reversible? Actually not directly because we are consuming two and producing one.

 Alternate approach:

 We can consider the net effect of the operations on the counts.

 Let:
   Let u = number of AB operations.
   Let v = number of BC operations.
   Let w = number of CA operations.

 Then the final state is:

   A_final = A - u - w + v
   B_final = B - u + v - w
   C_final = C + u - v - w

 Why?
   Operation AB: subtracts one from A and one from B, adds one to C -> so for A: -u, for B: -u, for C: +u.
   Operation BC: subtracts one from B and one from C, adds one to A -> so for A: +v, for B: -v, for C: -v.
   Operation CA: subtracts one from C and one from A, adds one to B -> so for A: -w, for B: +w, for C: -w.

 Therefore:
   A_final = A - u - w + v
   B_final = B - u + v - w
   C_final = C + u - v - w

 Now, we wish to have one of:
   Case 1: A_final > 0 and B_final = 0 and C_final = 0.
   Case 2: A_final = 0 and B_final > 0 and C_final = 0.
   Case 3: A_final = 0 and B_final = 0 and C_final > 0.

 Also, we have the constraints:
   u <= L_ab, v <= L_bc, w <= L_ca.

 And note: the total operations k = u+v+w, and we want the minimum k.

 Additionally, we must have nonnegative counts at every step? But note: the problem does not require nonnegative intermediate states? 
 Actually, the problem says we start with nonnegative and we do operations that require two positive shards. So we must ensure that at every step we don't go negative? 
 However, note: we are only counting the total operations and the net effect. But the problem does not require to simulate step-by-step. 

 But caution: the operations are constrained by the current state. However, we are going to use the necessary conditions from the equations and then check feasibility.

 Conditions for Case 1: (A_final>0, B_final=0, C_final=0)
   B_final = B - u + v - w = 0
   C_final = C + u - v - w = 0

   And A_final = A - u - w + v > 0.

   We have two equations:
      (1) B - u + v - w = 0
      (2) C + u - v - w = 0

   Adding (1) and (2): 
        B + C - 2*w = 0  => w = (B+C)/2.

   Then from (1): 
        B - u + v - (B+C)/2 = 0
        => -u + v = (B+C)/2 - B = (C - B)/2.

        => v - u = (C - B)/2.

   Also, we have:
        u + v = (B + C)/2 + (C - B)/2? 
        Actually, we can solve for u and v:

        Let w = (B+C)/2. Then we require that (B+C) is even.

        Then from (1): 
            v - u = (C - B)/2.

        We can set:
            v = u + (C-B)/2.

        Then we have two equations? Actually we have one equation. We can express u and v in terms of one variable? But we have two variables.

        Alternatively, we can also note that we have:

            u + v = (B + C)/2 + (C - B)/2? Not exactly.

        Instead, let me write:

            From (1): v = u + (C-B)/2.

            Then we have no more equations? Actually we have two equations and two unknowns? But we have expressed w and then v in terms of u.

        However, we have two equations and two unknowns: u and v. But we have one equation for u and v: v = u + (C-B)/2.

        But we don't have another independent equation? Actually we have two equations that we used to get w and then the relation between u and v.

        So we have one free variable? Actually, we have:

            Equation (1): B - u + v - w = 0
            Equation (2): C + u - v - w = 0

        And we have expressed w and the relation between u and v. But note: we have two equations and two unknowns (u and v) and we have expressed w independently.

        Actually, we have two equations and two unknowns: u and v. We can solve:

            From (1): v = u + (B - C)/(-2) ??? Let me rearrange:

            Equation (1): -u + v = w - B = (B+C)/2 - B = (C-B)/2.

            So: v - u = (C-B)/2.

            Then we have one equation and two unknowns. So we have infinitely many solutions? 

        But note: we have two equations and two unknowns? Actually, we have two equations that must be satisfied simultaneously. However, we have already used both equations to get w and the relation between u and v. 

        Actually, we have:

            w = (B+C)/2   [from adding the two equations]

            and then from equation (1): 
                B - u + v - (B+C)/2 = 0  => v - u = (B+C)/2 - B = (C-B)/2.

        So we have one equation: v = u + (C-B)/2.

        But we have no constraint that determines u? 

        However, we also have the condition that A_final = A - u - w + v = A - u - (B+C)/2 + u + (C-B)/2 = A - (B+C)/2 + (C-B)/2 = A - (B+C - (C-B))/2 = A - (2B)/2 = A - B.

        So: A_final = A - B.

        And we require A_final>0 => A>B.

        But wait: let me recalculate:

          A_final = A - u - w + v 
                   = A - u - (B+C)/2 + [u + (C-B)/2]
                   = A - (B+C)/2 + (C-B)/2
                   = A - (B+C - (C-B))/2   ??? Actually:

                   = A - (B+C)/2 + (C-B)/2
                   = A + [ (-B-C + C-B) / 2 ]
                   = A + (-2B)/2
                   = A - B.

        So indeed A_final = A - B.

        Therefore, for Case 1 to be achievable we require:
          (i) (B+C) is even.
          (ii) w = (B+C)/2 must be nonnegative and <= L_ca.
          (iii) v = u + (C-B)/2 must be nonnegative and <= L_bc, and u must be nonnegative and <= L_ab.

          But note: we have one free variable u? Actually, we have:

            v = u + (C-B)/2.

          We can choose u arbitrarily? However, we must have u>=0 and v>=0.

          So: u >= max(0, -(C-B)/2) and u <= min(L_ab, L_bc - (C-B)/2) ??? Actually, we have:

            v = u + (C-B)/2 >= 0  => u >= max(0, -(C-B)/2)

          But note: (C-B)/2 might be negative. So we require:

            u >= max(0, (B-C)/2)   [if (C-B)/2 is negative then we require u >= (B-C)/2 which is positive?]

          Actually, let d = (C-B)/2. Then v = u + d. We require u>=0 and u+d>=0 -> u>=-d.

          So u >= max(0, -d) = max(0, (B-C)/2).

          Also, we require u <= L_ab and v = u+d <= L_bc -> u <= L_bc - d = L_bc - (C-B)/2.

          Therefore, we require that there exists an integer u in [max(0, (B-C)/2), min(L_ab, L_bc - (C-B)/2)].

          But note: we also have the condition that A_final = A-B>0.

        However, wait: what if we don't have to use the same u for both? Actually, we have expressed the entire system.

        But note: we have no other constraint. So if we can choose such a u, then we have a solution.

        Then the total operations k = u + v + w = u + (u + (C-B)/2) + (B+C)/2 = 2*u + (C-B+B+C)/2 = 2*u + (2C)/2 = 2*u + C.

        We want the minimum k. Since k = 2*u + C, and u has a lower bound, we choose the smallest u: u0 = max(0, (B-C)/2).

        Then k_min = 2*u0 + C.

        But note: we must also check that u0 is within the bounds: u0 <= min(L_ab, L_bc - (C-B)/2).

        Alternatively, we can iterate? But note: we are not iterating over u, we are solving for the minimal k which is linear in u.

        However, note: we have three cases. And we are going to do the same for the other two.

        This seems messy. And note: we have to do the same for the other two goals.

        Alternatively, we can note that the problem is symmetric. We can write a function for each goal.

        But note: the above derivation for Case 1: we ended up with A_final = A-B. However, we started with A and B and C and we ended with A-B? That doesn't look right.

        Let me test with the example: 
          Input: "1 2 0" and "1 1 0"

          We want to achieve (1,0,0) -> so Case 1: A_final=1, B_final=0, C_final=0.

          Conditions:
            w = (B+C)/2 = (2+0)/2 = 1 -> which is <= L_ca=0? -> fails. But wait, in the example they did two operations: one AB and one BC.

          So they did not use any CA operation. How does that fit?

          In our equations for Case 1, we have:
            w = (B+C)/2 = (2+0)/2 = 1 -> but we are not allowed to use any CA operation (L_ca=0). So this goal is not achievable with w=1? 

          But wait, the example achieved (1,0,0) without using any CA operation? How?

          Actually, the example did:
            Operation AB: (1,2,0) -> (0,1,1)
            Operation BC: (0,1,1) -> (1,0,0)

          So the final state is (1,0,0). 

          How does this fit in our equations?

          We have:
            u = number of AB = 1
            v = number of BC = 1
            w = number of CA = 0

          Then:
            A_final = A - u - w + v = 1 - 1 - 0 + 1 = 1.
            B_final = B - u + v - w = 2 - 1 + 1 - 0 = 2 -> wait, that's 2? but we got 0.

          This indicates an error in our equations.

        Let me re-derive:

          Operation AB: (A, B, C) -> (A-1, B-1, C+1)
          Operation BC: (A, B, C) -> (A+1, B-1, C-1)
          Operation CA: (A, B, C) -> (A-1, B+1, C-1)

          So for A_final:
            Initially: A
            Each AB: subtract 1
            Each BC: add 1
            Each CA: subtract 1

          Therefore: A_final = A - u + v - w.

          Similarly, for B_final:
            Initially: B
            Each AB: subtract 1
            Each BC: subtract 1
            Each CA: add 1

          Therefore: B_final = B - u - v + w.

          And for C_final:
            Initially: C
            Each AB: add 1
            Each BC: subtract 1
            Each CA: subtract 1

          Therefore: C_final = C + u - v - w.

          Now, for the example: 
            u=1, v=1, w=0:
            A_final = 1 - 1 + 1 - 0 = 1.
            B_final = 2 - 1 - 1 + 0 = 0.
            C_final = 0 + 1 - 1 - 0 = 0.

          So the equations are:
            A_final = A - u + v - w
            B_final = B - u - v + w
            C_final = C + u - v - w

        Now, for Case 1: (A_final>0, B_final=0, C_final=0)
          Equations:
            (1) B - u - v + w = 0
            (2) C + u - v - w = 0

          Now, we can solve:

          Add (1) and (2): 
            B + C - 2*v = 0  => v = (B+C)/2.

          Then from (1):
            B - u - (B+C)/2 + w = 0
            => -u + w = (B+C)/2 - B = (C-B)/2.

          So: w - u = (C-B)/2.

          Then we have:
            w = u + (C-B)/2.

          Now, A_final = A - u + v - w = A - u + (B+C)/2 - [u + (C-B)/2] 
                   = A - 2*u + (B+C - (C-B))/2 
                   = A - 2*u + (2B)/2 
                   = A - 2*u + B.

          And we require A_final>0 => A+B-2*u>0.

          Conditions:
            (i) (B+C) must be even -> so that v is integer.
            (ii) v = (B+C)/2 must be nonnegative and <= L_bc.
            (iii) w = u + (C-B)/2 must be nonnegative and <= L_ca, and u must be nonnegative and <= L_ab.
            (iv) A+B-2*u>0.

          Also, from w = u + (C-B)/2, we have:
            u >= max(0, -(C-B)/2) = max(0, (B-C)/2)

          And we have an upper bound for u: 
            u <= L_ab
            and w = u + (C-B)/2 <= L_ca -> u <= L_ca - (C-B)/2.

          So u must be in [max(0, (B-C)/2), min(L_ab, L_ca - (C-B)/2)].

          Then the total operations k = u + v + w = u + (B+C)/2 + u + (C-B)/2 = 2*u + (B+C+C-B)/2 = 2*u + (2C)/2 = 2*u + C.

          But wait: 
            k = u + v + w = u + (B+C)/2 + u + (C-B)/2 = 2*u + (B+C+C-B)/2 = 2*u + (2C)/2 = 2*u + C.

          However, we can also express k in terms of known quantities: k = 2*u + C.

          We want the minimum k -> so we take the smallest u: u0 = max(0, (B-C)/2).

          Then k_min = 2*u0 + C.

          Now, test with example: 
            A=1, B=2, C=0.
            Case 1: 
              v = (B+C)/2 = (2+0)/2 = 1 -> which is <= L_bc=1 -> ok.
              w = u + (C-B)/2 = u + (0-2)/2 = u - 1.
              Conditions for w: nonnegative -> u>=1, and <= L_ca=0 -> fails? 

          But wait: we have w = u-1, and we require w>=0 -> u>=1, and w<=L_ca=0 -> then u-1<=0 -> u<=1. So u=1.
          Then w=0 -> which is <=0 -> ok.

          Then k_min = 2*1 + 0 = 2.

          And we require A_final = A+B-2*u = 1+2-2*1 = 1>0 -> ok.

          So it works.

        Now, let us write the conditions for each case:

        Case 1: end with alpha only.
          Conditions:
            (a) (B+C) is even.
            (b) v = (B+C)/2 must be an integer and 0<=v<=L_bc.
            (c) There exists an integer u such that:
                  u >= max(0, (B-C)/2)   [because w = u + (C-B)/2 = u - (B-C)/2, and we require w>=0 -> u>=(B-C)/2, and u>=0]
                  and u <= min(L_ab, L_ca - (C-B)/2)   [because w<=L_ca -> u+(C-B)/2<=L_ca -> u<=L_ca - (C-B)/2, and u<=L_ab]
            (d) A_final = A+B-2*u > 0.

          Then k = 2*u + C, and we take the minimal k by taking the minimal u (which is u0 = max(0, (B-C)/2)) and then k_min = 2*u0 + C.

          But note: we must check that u0 satisfies u0<=min(L_ab, L_ca - (C-B)/2) and also condition (d): A+B-2*u0>0.

          However, if u0 is too small and we get k_min, but condition (d) might fail? Actually condition (d) is A+B-2*u>0, and we are taking the smallest u, which minimizes k but might maximize A+B-2*u? 
          Actually, as u increases, A+B-2*u decreases. So the minimal u gives the maximal A+B-2*u. Therefore, if condition (d) holds for u0, then we are good.

          But note: we are required to have A_final>0. So we must check that for u0: A+B-2*u0>0.

          However, if u0 is the minimal u and we get A+B-2*u0<=0, then we must try the next u? But note: as u increases, A+B-2*u decreases. So if u0 fails condition (d), then no u satisfies? 
          Actually, condition (d) requires A+B-2*u>0 -> u < (A+B)/2.

          So we require u in [u0, min(L_ab, L_ca - (C-B)/2, floor((A+B-1)/2))] ... but note: we are taking the minimal u to minimize k. However, if the minimal u fails condition (d), then we cannot use that u? 
          But then we might use a larger u? However, k=2*u+C increases as u increases. And we want the minimum k. So if the minimal u fails condition (d), then we try the next u? 

          Actually, condition (d) is independent: we require u < (A+B)/2. So we must have u in [u0, min(L_ab, L_ca - (C-B)/2, floor((A+B-1)/2))].

          Then we choose the smallest u in that interval to minimize k.

          But note: k=2*u+C is increasing in u. So we take the smallest u that satisfies the interval.

          Therefore, we set:
            u_min = max(0, (B-C)/2)   [but note: (B-C)/2 might not be integer? Actually, from condition (a) we know (B+C) is even, but (B-C) mod 2? 
            Note: (B+C) even => B and C have the same parity => (B-C) is even. So (B-C)/2 is integer.

          Similarly, (C-B)/2 is integer.

          So we can compute:

            u_low = max(0, (B-C)/2);
            u_high = min({L_ab, L_ca - (C-B)/2, (A+B-1)/2});   // note: (A+B-1)/2 is floor((A+B-1)/2) but we require u <= (A+B-1)/2? Actually, we require u < (A+B)/2 -> u <= floor((A+B-1)/2) is not exactly.

          Actually, we require u <= (A+B-1)/2? But note: A+B-2*u>0 -> u < (A+B)/2. Since u is integer, u <= floor((A+B-1)/2) is the same as u <= (A+B-1)//2? 

          Actually, we can write: u <= (A+B-1)/2 -> but this is integer division? Actually, we can use: u <= (A+B-1) // 2? 

          Alternatively, we can use: u <= (A+B-1) / 2.0? But we are in integers: we can write u <= (A+B-1) >> 1? 

          Actually, we can use: u_max = min(L_ab, L_ca - (C-B)/2, (A+B-1)/2)   but note: (A+B-1)/2 might not be integer? Actually, we are in integers: we can use integer floor division.

          However, note: (A+B) might be odd? Then (A+B-1)/2 is integer. But if (A+B) is even, then (A+B-1)/2 = (A+B)/2 - 1/2 -> but then we take floor? 

          Actually, we require u < (A+B)/2 -> so the maximum integer u is floor((A+B-1)/2) ??? 

          Example: A+B=4 -> then u<2 -> u<=1 -> which is (4-1)/2 = 3/2 -> floor(3/2)=1 -> correct.

          So we can set: u_max = min(L_ab, L_ca - (C-B)/2, (A+B-1)/2)   [using integer division? Actually, we can use: (A+B-1)/2 in integer arithmetic is floor((A+B-1)/2)].

          But note: in C++ for nonnegative integers, (A+B-1)/2 is the floor division.

          Then if u_low <= u_max, then we can choose u = u_low, and k = 2*u_low + C.

          However, wait: k = 2*u + C. But note: we have k = 2*u + C, and we are taking the smallest u -> minimal k.

        But note: we have to check that u_low is within [u_low, u_max]. If not, then this case is impossible.

        Similarly, we do for the other two cases.

        Case 2: end with beta only.
          Then: A_final=0, B_final>0, C_final=0.

          Equations:
            A_final = A - u + v - w = 0
            C_final = C + u - v - w = 0

          Then:
            (1) A - u + v - w = 0
            (2) C + u - v - w = 0

          Add (1) and (2): A+C-2*w = 0 -> w = (A+C)/2.

          Then from (1): 
            A - u + v - (A+C)/2 = 0
            => -u + v = (A+C)/2 - A = (C-A)/2.

          So: v = u + (C-A)/2.

          Then B_final = B - u - v + w = B - u - [u+(C-A)/2] + (A+C)/2
                   = B - 2*u - (C-A)/2 + (A+C)/2
                   = B - 2*u + ( -C+A + A+C )/2
                   = B - 2*u + (2A)/2
                   = B - 2*u + A.

          And we require B_final>0 -> A+B-2*u>0.

          Conditions:
            (a) (A+C) is even.
            (b) w = (A+C)/2 must be in [0, L_ca].
            (c) There exists u such that:
                  u >= max(0, (A-C)/2)   [because v = u+(C-A)/2 = u - (A-C)/2, so we require u>=(A-C)/2 and u>=0 -> u>=max(0, (A-C)/2)]
                  and u <= min(L_ab, L_bc - (C-A)/2)   [because v<=L_bc -> u+(C-A)/2<=L_bc -> u<=L_bc - (C-A)/2, and u<=L_ab]
            (d) A+B-2*u>0.

          Then k = u + v + w = u + [u+(C-A)/2] + (A+C)/2 = 2*u + (C-A+A+C)/2 = 2*u + (2C)/2 = 2*u + C.

          But wait: k = u + v + w = u + u+(C-A)/2 + (A+C)/2 = 2*u + (C-A+A+C)/2 = 2*u + (2C)/2 = 2*u + C.

          Actually, same as Case 1? 

          Alternatively, we can compute: 
            k = u + v + w = u + (u+(C-A)/2) + (A+C)/2 = 2*u + (C-A+A+C)/2 = 2*u + (2C)/2 = 2*u + C.

          So k = 2*u + C.

          But note: we are ending with beta, and we have k = 2*u + C.

          Conditions for u: 
            u_low = max(0, (A-C)/2)
            u_high = min(L_ab, L_bc - (C-A)/2, (A+B-1)/2)   [because we require u <= (A+B-1)/2 from condition (d)]

          Then if u_low <= u_high, then k_min = 2*u_low + C.

        Case 3: end with gamma only.
          Then: A_final=0, B_final=0, C_final>0.

          Equations:
            A_final = A - u + v - w = 0
            B_final = B - u - v + w = 0

          Then:
            (1) A - u + v - w = 0
            (2) B - u - v + w = 0

          Add (1) and (2): A+B-2*u = 0 -> u = (A+B)/2.

          Then from (1):
            A - (A+B)/2 + v - w = 0
            => v - w = (A+B)/2 - A = (B-A)/2.

          So: v = w + (B-A)/2.

          Then C_final = C + u - v - w = C + (A+B)/2 - [w+(B-A)/2] - w
                   = C + (A+B)/2 - (B-A)/2 - 2*w
                   = C + (A+B - (B-A))/2 - 2*w
                   = C + (2A)/2 - 2*w
                   = C + A - 2*w.

          And we require C_final>0 -> A+C-2*w>0.

          Conditions:
            (a) (A+B) is even.
            (b) u = (A+B)/2 must be in [0, L_ab].
            (c) There exists w such that:
                  w >= max(0, (A-B)/2)   [because v = w+(B-A)/2 = w - (A-B)/2, so w>=(A-B)/2 and w>=0 -> w>=max(0, (A-B)/2)]
                  and w <= min(L_ca, L_bc - (B-A)/2)   [because v<=L_bc -> w+(B-A)/2<=L_bc -> w<=L_bc - (B-A)/2, and w<=L_ca]
            (d) A+C-2*w>0.

          Then k = u + v + w = (A+B)/2 + [w+(B-A)/2] + w = (A+B)/2 + (B-A)/2 + 2*w = (A+B+B-A)/2 + 2*w = (2B)/2 + 2*w = B + 2*w.

          So k = B + 2*w.

          Then we set:
            w_low = max(0, (A-B)/2)
            w_high = min(L_ca, L_bc - (B-A)/2, (A+C-1)/2)   [because condition (d): w <= (A+C-1)/2]

          Then if w_low <= w_high, then k_min = B + 2*w_low.

        Therefore, we have three cases. We compute the minimal k for each case that is feasible, and then take the minimum k over the three cases.

        If none of the cases is feasible, output -1.

        However, note: we are to compute the minimum number of bridges. So we compute k for each feasible case and then take the minimum.

        Steps:

          Let ans = a big number (like 1LL<<62)

          Case 1: alpha only.
            Condition: (B+C) % 2 == 0.
            v = (B+C)/2;
            If v>=0 && v<=L_bc:
                u_low = max(0, (B-C)/2);   // note: (B-C) is even because (B+C) even -> so (B-C) even.
                u_high = min({L_ab, L_ca - (C-B)/2, (A+B-1)/2});   // note: (C-B)/2 = -(B-C)/2, so L_ca - (C-B)/2 = L_ca + (B-C)/2? 
                    Actually: we have w = u + (C-B)/2 = u - (B-C)/2, and we require w<=L_ca -> u - (B-C)/2 <= L_ca -> u <= L_ca + (B-C)/2? 
                    But wait: (C-B)/2 = -(B-C)/2, so:
                         u <= L_ca - (C-B)/2 = L_ca - (-(B-C)/2) = L_ca + (B-C)/2.

                So u_high = min(L_ab, L_ca + (B-C)/2, (A+B-1)/2);

                But note: (B-C)/2 might be negative? Then L_ca + (B-C)/2 might be less than L_ca? 

                Actually, we can write: 
                    u <= L_ca - (C-B)/2   [because w = u + (C-B)/2 <= L_ca -> u <= L_ca - (C-B)/2]

                And (C-B)/2 is an integer. So we compute:

                    u_high = min(L_ab, L_ca - (C-B)/2, (A+B-1)/2);

                Then if u_low <= u_high:
                    u0 = u_low;
                    // Check condition (d): A+B-2*u0>0 -> but note: u0<= (A+B-1)/2 -> then 2*u0<=A+B-1 -> A+B-2*u0>=1>0 -> always true?
                    // Actually: u0 <= (A+B-1)/2 -> 2*u0 <= A+B-1 -> A+B-2*u0>=1>0 -> condition (d) holds.

                    Then k1 = 2*u0 + C;
                    ans = min(ans, k1);

          But wait: condition (d) is automatically satisfied? Because we set u_high to at most (A+B-1)/2, so u0<= (A+B-1)/2 -> then A+B-2*u0>=1>0.

          So we don't need to check condition (d) explicitly.

          Similarly, for the other cases.

          Case 2: beta only.
            Condition: (A+C)%2==0.
            w = (A+C)/2;
            If w>=0 && w<=L_ca:
                u_low = max(0, (A-C)/2);
                u_high = min(L_ab, L_bc - (C-A)/2, (A+B-1)/2);   // note: condition (d) requires u<=(A+B-1)/2, and we have u_high including that.

                Then if u_low<=u_high:
                    k2 = 2*u_low + C;   // but wait: in Case 2 we had k = 2*u + C? 
                    Actually, we derived k = 2*u + C.

                    But note: we are using the same expression? 

                    However, let me check: 
                      k = u + v + w = u + (u+(C-A)/2) + (A+C)/2 = 2*u + (C-A+A+C)/2 = 2*u + (2C)/2 = 2*u+C.

                    So k2 = 2*u_low + C.

          Case 3: gamma only.
            Condition: (A+B)%2==0.
            u = (A+B)/2;
            If u>=0 && u<=L_ab:
                w_low = max(0, (A-B)/2);
                w_high = min(L_ca, L_bc - (B-A)/2, (A+C-1)/2);   // condition (d): w<=(A+C-1)/2

                Then if w_low<=w_high:
                    k3 = B + 2*w_low;

          Then ans = min(k1, k2, k3) over the cases that are feasible.

          If ans remains the big number, output -1.

        However, note: we must check that the values we compute are nonnegative and within the bounds? Our u_low, u_high, etc. are computed with min and max so they are within bounds.

        But note: we must check that the computed u_low is nonnegative? It is by definition: max(0, ...).

        Also, note: the expressions (B-C)/2, (C-B)/2, etc. are integers because the conditions (a) ensure the necessary parities.

        Example 1: (1,2,0) and (1,1,0) -> Case 1: 
          Condition: (B+C)=2+0=2 even -> true.
          v = (2+0)/2=1 -> which is <=L_bc=1 -> true.
          u_low = max(0, (2-0)/2)=max(0,1)=1.
          u_high = min(L_ab=1, L_ca - (0-2)/2 = 0 - (-2/2)=0-(-1)=1, (A+B-1)/2=(1+2-1)/2=2/2=1) -> min(1,1,1)=1.
          Then u0=1, k1=2*1+0=2.

          Case 2: 
            Condition: (A+C)=1+0=1 -> odd -> skip.

          Case 3:
            Condition: (A+B)=1+2=3 -> odd -> skip.

          So ans=2.

        Example 2: (1,2,1) and (0,2,0) -> output -1.

          Check Case 1: 
            Condition: (B+C)=2+1=3 -> odd -> skip.

          Case 2:
            Condition: (A+C)=1+1=2 even.
            w = (1+1)/2=1 -> must be <=L_ca=0 -> fails -> skip.

          Case 3:
            Condition: (A+B)=1+2=3 -> odd -> skip.

          So no case -> output -1.

        But wait: the example says output -1.

        However, let me check if there is another way? 

        The example: 
          Input: 1 2 1
          Budgets: Lab=0, Lbc=2, Lca=0.

          We cannot do any CA operation (Lca=0) and we cannot do AB operation (Lab=0). So we can only do BC operations.

          Operation BC: (1,2,1) -> (2,1,0) -> then we can do another BC: (3,0,-1) -> negative not allowed? 

          Actually, we cannot do two BC operations because after the first: (2,1,0) -> then we have no gamma to do BC again? 

          So we end at (2,1,0) -> not uniform.

          Alternatively, we cannot even do one BC operation? 
            Operation BC: requires at least one beta and one gamma -> we have that. Then we get (2,1,0). 
            Then we cannot do BC again because gamma=0. 
            And we cannot do AB because Lab=0 -> so we are stuck at (2,1,0) -> not uniform.

          So indeed impossible.

        Therefore, the code:

          We'll check the three cases.

        However, note: we have to be cautious about integer overflow? The numbers are up to 2^31, so we use long long.

        Steps:

          Read A, B, C (as long long)
          Read Lab, Lbc, Lca (as long long)

          ans = a big number, say 4e18 (since k <= A+B+C, which is at most 3*(2^31) ~ 6e9, but we use 4e18 to be safe)

          Case 1: alpha only.
            if ((B+C) % 2 == 0) {
                long long v = (B+C)/2;
                if (v >= 0 && v <= Lbc) {
                    long long u_low = max(0LL, (B-C)/2);   // note: (B-C) is even? yes, because (B+C) even -> so (B-C) even -> integer.
                    // But note: (B-C)/2 might be negative? Then we take max(0, ...) so nonnegative.

                    // Condition for u: u <= L_ab and u <= L_ca - (C-B)/2 and u <= (A+B-1)/2
                    // Note: (C-B)/2 = (C-B)/2, and we can compute: L_ca - (C-B)/2 -> but if (C-B) is negative then (C-B)/2 is negative -> then L_ca - (negative) = L_ca + positive.

                    // Actually, we can compute: 
                    long long term = (C-B)/2;   // integer because (B+C) even -> (C-B) even? 
                    // But note: (B+C) even => (B-C) even => (C-B) = -(B-C) -> even.

                    long long u_high = min({L_ab, L_ca - term, (A+B-1)/2});

                    if (u_low <= u_high) {
                        long long k = 2*u_low + C;
                        ans = min(ans, k);
                    }
                }
            }

          Case 2: beta only.
            if ((A+C) % 2 == 0) {
                long long w = (A+C)/2;
                if (w>=0 && w<=Lca) {
                    long long u_low = max(0LL, (A-C)/2);
                    long long term = (C-A)/2;   // = -(A-C)/2 -> but we need L_bc - term = L_bc - (C-A)/2
                    long long u_high = min({L_ab, L_bc - term, (A+B-1)/2});
                    if (u_low <= u_high) {
                        long long k = 2*u_low + C;
                        ans = min(ans, k);
                    }
                }
            }

          Case 3: gamma only.
            if ((A+B) % 2 == 0) {
                long long u = (A+B)/2;
                if (u>=0 && u<=L_ab) {
                    long long w_low = max(0LL, (A-B)/2);
                    long long term = (B-A)/2;   // = -(A-B)/2 -> then L_bc - term = L_bc - (B-A)/2
                    long long w_high = min({L_ca, L_bc - term, (A+C-1)/2});
                    if (w_low <= w_high) {
                        long long k = B + 2*w_low;
                        ans = min(ans, k);
                    }
                }
            }

          If ans is still 4e18, output -1, else output ans.

        But wait: in Case 2, we have k = 2*u_low + C, but note: we derived k = 2*u + C, and we are using u_low.

        However, let me test with a known example for Case 2.

        Example: (0,2,0) -> we want to end with beta only? Actually we start with (0,2,0) -> already uniform. 
          But the problem: we start with (0,2,0) -> then we don't need any operation -> k=0.

          How do we get that?

          Case 2: 
            Condition: (A+C)=0+0=0 even -> true.
            w = (0+0)/2=0 -> which is <=L_ca (whatever, say L_ca>=0) -> true.
            u_low = max(0, (0-0)/2)=0.
            term = (0-0)/2=0.
            u_high = min(L_ab, L_bc - 0, (0+2-1)/2) = min(L_ab, L_bc, (1)/2)=min(L_ab, L_bc, 0) -> 0.
            Then u_low=0<=0 -> then k = 2*0+0=0.

          So that works.

        Another example: (1,1,0) -> we can do AB: (0,0,1) -> then we have gamma only? 
          But we want to check if we can get beta only? 

          Actually, we can also do nothing? then we have (1,1,0) -> not uniform.

          How to get beta only? 
            We can do BC: but we have beta=1, gamma=0 -> cannot.
            We can do AB: then we get (0,0,1) -> gamma only.

          So we cannot get beta only? 

          But let me try with our Case 2 for (1,1,0) and budgets: say Lab=1, Lbc=1, Lca=1.

          Condition: (A+C)=1+0=1 -> odd -> skip.

          So we skip Case 2.

          Then we check Case 1: 
            Condition: (B+C)=1+0=1 -> odd -> skip.

          Case 3: 
            Condition: (A+B)=1+1=2 even.
            u = (1+1)/2=1 -> must be <=L_ab=1 -> true.
            w_low = max(0, (1-1)/2)=0.
            term = (1-1)/2=0.
            w_high = min(L_ca=1, L_bc - 0=1, (1+0-1)/2=0/2=0) -> min(1,1,0)=0.
            Then w_low=0<=0 -> k = B + 2*w_low = 1+0=1.

          So we get k=1 -> which is the AB operation: then we get (0,0,1) -> gamma only -> which is uniform.

          But we wanted beta only? Actually, we are checking all three goals. We found a way to get gamma only with 1 operation.

          So the answer is 1.

          However, note: we are not restricted to a particular goal. We want any uniform rack.

        Therefore, the code is correct.

        But note: the example (1,1,0) -> we can also do BC? but we don't have gamma to do BC. So only AB is possible.

        So the code:

          We'll code accordingly.

        Edge: when (A+B-1)/2 might be negative? 
          Condition: if A+B==0, then (A+B-1)/2 = (-1)/2 -> in C++ for integers: (-1)/2 = 0? Actually, for nonnegative A and B, A+B>=0.

          But if A+B==0, then (A+B-1)/2 = (-1)/2 -> in C++ integer division: truncation toward 0? 
          Actually: (-1)/2 in C++ is 0? No: 
            In C++: (-1)/2 is 0? Actually, it is implementation-defined? But we are using nonnegative numbers? 

          However, note: A and B are nonnegative, so A+B>=0. Then (A+B-1) can be negative only when A+B==0.

          Then (A+B-1)/2 = (-1)/2 -> which in C++ with nonnegative integers? Actually, if A+B==0, then we are in a state with no alpha and no beta -> then we have only gamma? 

          But then we are already uniform? 

          How do we get to beta only? 
            Condition: (A+C) % 2: A=0, C=? -> but we have only gamma: so C = total = n, and A=0, B=0.

          Actually, we are in Case 2: we require A_final=0, B_final>0, C_final=0 -> but we have no beta -> so we cannot have B_final>0.

          So we skip.

          But note: if we are already uniform? Then we don't need any operation -> k=0.

          How do we account for that?

          Actually, we are starting with (A,B,C). If we are already uniform, then we don't need any operation.

          But our cases:

            Case 1: if B==0 and C==0 and A>0 -> then we are done with k=0.

            How do we get that in Case 1?
                Condition: (B+C)=0 even -> true.
                v = (0+0)/2=0 -> which is <=L_bc -> true.
                u_low = max(0, (0-0)/2)=0.
                term = (0-0)/2=0.
                u_high = min(L_ab, L_ca - 0, (A+0-1)/2) = min(L_ab, L_ca, (A-1)/2)

                Then if u_low<=u_high -> then k=2*0+0=0.

            So that works.

          Similarly, if we start with (0,B,0) and B>0, then Case 2: 
                Condition: (A+C)=0+0=0 even -> true.
                w=0 -> true.
                u_low=0.
                u_high = min(L_ab, L_bc, (0+B-1)/2) -> then k=0.

          And if we start with (0,0,C) and C>0, then Case 3:
                Condition: (A+B)=0+0=0 even -> true.
                u=0 -> true.
                w_low=0.
                w_high = min(L_ca, L_bc, (0+0-1)/2) -> but (0+0-1)/2 = (-1)/2 -> which in C++ is 0? or -1? 

          Let me check: 
            In C++: (-1)/2 -> for integers: it is 0? Actually, it is implementation-defined? 

          We can avoid negative by: 
            We require u <= (A+B-1)/2 -> but if A+B==0, then we require u<= (0-1)/2 -> which is negative -> then u_high = min(..., negative) -> then u_high becomes negative -> then u_low=0>u_high -> fails.

          But we are already uniform? So we should get k=0.

          How to fix? 

          Actually, condition (d) for Case 3: we require A+C-2*w>0 -> but if we are already uniform: (0,0,C) -> then we set u=0, and then we require w such that condition (d): A+C-2*w>0 -> 0+C-2*w>0 -> C>2*w.

          But we are not doing any operation -> w=0 -> then condition (d): C>0 -> true.

          However, we set w_low = max(0, (A-B)/2)=0, and w_high = min(L_ca, L_bc - (B-A)/2, (A+C-1)/2) = min(L_ca, L_bc, (0+C-1)/2).

          If C>0, then (C-1)/2 might be negative if C==0? but C>0 -> if C==1: (1-1)/2=0 -> then w_high=0 -> then w_low=0<=0 -> then k = B + 2*w_low = 0+0=0.

          If C>=1: 
            If C is odd: (C-1)/2 is nonnegative? 
            If C is even: (C-1)/2 = (even-1)/2 -> which is not an integer? but we are using integer division -> truncation.

          Actually, we require w_high to be at least w_low=0.

          For C=1: (A+C-1)/2 = (0+1-1)/2=0 -> then w_high=0 -> then k=0.

          For C=2: (0+2-1)/2 = (1)/2=0 -> then w_high=0 -> then k=0.

          So it works.

          But note: condition (d) is automatically satisfied? 
            Condition (d): A+C-2*w>0 -> with w=0: then C>0 -> true.

          So we get k=0.

        Therefore, the code should be:

          #include <iostream>
          #include <climits>
          #include <cctype>
          #include <algorithm>
          #include <vector>
          #include <cmath>
          #include <set>
          #include <iomanip>
          using namespace std;

          typedef long long LL;

          int main() {
              LL A, B, C;
              cin >> A >> B >> C;
              LL Lab, Lbc, Lca;
              cin >> Lab >> Lbc >> Lca;

              LL ans = 4e18;   // a big number

              // Case 1: end with alpha only.
              if ((B+C) % 2 == 0) {
                  LL v = (B+C)/2;
                  if (v >= 0 && v <= Lbc) {
                      LL u_low = max(0LL, (B-C)/2);
                      // term = (C-B)/2
                      LL term = (C-B)/2;
                      // u_high = min(L_ab, L_ca - term, (A+B-1)/2)
                      LL u_high = min({L_ab, L_ca - term, (A+B-1)/2});
                      if (u_low <= u_high) {
                          LL k = 2*u_low + C;
                          if (k < ans) {
                              ans = k;
                          }
                      }
                  }
              }

              // Case 2: end with beta only.
              if ((A+C) % 2 == 0) {
                  LL w = (A+C)/2;
                  if (w >= 0 && w <= Lca) {
                      LL u_low = max(0LL, (A-C)/2);
                      LL term = (C-A)/2;
                      LL u_high = min({L_ab, L_bc - term, (A+B-1)/2});
                      if (u_low <= u_high) {
                          LL k = 2*u_low + C;
                          if (k < ans) {
                              ans = k;
                          }
                      }
                  }
              }

              // Case 3: end with gamma only.
              if ((A+B) % 2 == 0) {
                  LL u = (A+B)/2;
                  if (u >= 0 && u <= L_ab) {
                      LL w_low = max(0LL, (A-B)/2);
                      LL term = (B-A)/2;
                      LL w_high = min({L_ca, L_bc - term, (A+C-1)/2});
                      if (w_low <= w_high) {
                          LL k = B + 2*w_low;
                          if (k < ans) {
                              ans = k;
                          }
                      }
                  }
              }

              if (ans == 4e18) {
                  cout << -1 << endl;
              } else {
                  cout << ans << endl;
              }

              return 0;
          }

        Let me test with the provided examples.

        Example 1: (1,2,0) and (1,1,0) -> ans=2 -> correct.

        Example 2: (1,2,1) and (0,2,0) -> no case -> output -1 -> correct.

        Example: (0,0,1) -> already gamma only -> then Case 3: 
            Condition: (A+B)=0+0=0 even -> true.
            u = (0+0)/2=0 -> <=L_ab -> true.
            w_low = max(0, (0-0)/2)=0.
            term = (0-0)/2=0.
            w_high = min(L_ca, L_bc - 0, (0+1-1)/2)=min(L_ca, L_bc, 0/2=0) -> 0.
            Then k = B + 2*w_low = 0+0=0 -> so ans=0.

        Example: (0,0,0) -> but constraint: A+B+C>0 -> so we don't have to worry.

        Example: (2,1,0) -> we can do BC: becomes (3,0,-1) -> invalid? so we cannot. 
          But we are not starting from (2,1,0) as initial? 

          How about initial (1,1,0) -> we did above: we get k=1.

        Another test: (3,0,0) -> already uniform -> Case 1: 
            Condition: (0+0)=0 even -> true.
            v=0 -> true.
            u_low = max(0, (0-0)/2)=0.
            term = (0-0)/2=0.
            u_high = min(L_ab, L_ca, (3+0-1)/2= (2)/2=1) -> min(L_ab, L_ca, 1) -> at least 0 -> then k=0.

        So it works.

        But note: the problem constraints: A, B, C, L_ab, L_bc, L_ca can be up to 2^31 -> so we use long long.

        However, note: (A+B-1)/2: if A+B is huge, then (A+B-1)/2 is about 2^30 -> which is within long long.

        We use min({...}) which is available in C++11.

        If the compiler doesn't support min with initializer_list, we can do:

          u_high = min(L_ab, min(L_ca - term, (A+B-1)/2));

        Let me change to that.

        Final code:

          #include <iostream>
          #include <algorithm>
          #include <climits>
          #include <cctype>
          using namespace std;

          typedef long long LL;

          int main() {
              LL A, B, C;
              cin >> A >> B >> C;
              LL Lab, Lbc, Lca;
              cin >> Lab >> Lbc >> Lca;

              LL ans = LLONG_MAX;   // or 4e18, but LLONG_MAX is about 9e18

              // Case 1: end with alpha only.
              if ((B+C) % 2 == 0) {
                  LL v = (B+C)/2;
                  if (v >= 0 && v <= Lbc) {
                      LL u_low = max(0LL, (B-C)/2);
                      LL term = (C-B)/2;
                      LL u_high = min(L_ab, min(L_ca - term, (A+B-1)/2));
                      if (u_low <= u_high) {
                          LL k = 2*u_low + C;
                          if (k < ans) {
                              ans = k;
                          }
                      }
                  }
              }

              // Case 2: end with beta only.
              if ((A+C) % 2 == 0) {
                  LL w = (A+C)/2;
                  if (w >= 0 && w <= Lca) {
                      LL u_low = max(0LL, (A-C)/2);
                      LL term = (C-A)/2;
                      LL u_high = min(L_ab, min(L_bc - term, (A+B-1)/2));
                      if (u_low <= u_high) {
                          LL k = 2*u_low + C;
                          if (k < ans) {
                              ans = k;
                          }
                      }
                  }
              }

              // Case 3: end with gamma only.
              if ((A+B) % 2 == 0) {
                  LL u = (A+B)/2;
                  if (u >= 0 && u <= L_ab) {
                      LL w_low = max(0LL, (A-B)/2);
                      LL term = (B-A)/2;
                      LL w_high = min(L_ca, min(L_bc - term, (A+C-1)/2));
                      if (w_low <= w_high) {
                          LL k = B + 2*w_low;
                          if (k < ans) {
                              ans = k;
                          }
                      }
                  }
              }

              if (ans == LLONG_MAX) {
                  cout << -1 << endl;
              } else {
                  cout << ans << endl;
              }

              return 0;
          }

        Let me test with (1,1,0) and budgets (1,1,1): 
          We expect k=1.

          Case 1: (B+C)=1+0=1 -> odd -> skip.
          Case 2: (A+C)=1+0=1 -> odd -> skip.
          Case 3: (A+B)=2 even -> true.
            u = (1+1)/2=1 -> <=L_ab=1 -> true.
            w_low = max(0, (1-1)/2)=0.
            term = (1-1)/2=0.
            w_high = min(L_ca=1, min(L_bc - 0=1, (1+0-1)/2=0/2=0)) -> min(1,1,0)=0.
            Then k = B + 2*w_low = 1+0=1 -> ans=1.

        Correct.

        One more: (0,2,0) -> already uniform -> Case 2: 
          Condition: (0+0)=0 even -> true.
          w=0 -> true.
          u_low=0.
          term = (0-0)/2=0.
          u_high = min(L_ab, min(L_bc-0, (0+2-1)/2= (1)/2=0)) -> min(L_ab, L_bc, 0) -> 0.
          Then k=0.

        So we output 0.

        Therefore, we are done.

        Note: the problem says that the total number of shards decreases by one each time, and we are computing k as the total operations.

        We assume that the operations are independent and the net effect is as derived.

        We have covered the three goals and the necessary conditions.

        We output the minimal k over the three goals.

        If none is feasible, output -1.

        Code:

          We use LLONG_MAX from <climits> or <limits>? 
          Alternatively, we can use #include <climits> and LLONG_MAX.

        Let me compile and test with the examples.

        Example 1: (1,2,0) and (1,1,0) -> output 2.

        Example 2: (1,2,1) and (0,2,0) -> output -1.

        Example: (0,0,1) -> output 0.

        Example: (1,1,0) and (1,1,1) -> output 1.

        Example: (0,2,0) -> output 0.

        It should be correct.

        However, note: the problem constraints: A, B, C can be 0, and budgets can be 0.

        We have tested several.

        We'll submit.

        But note: the problem says that the total shards is positive initially.

        We are safe.

        Let me run the provided examples.

        Input: "1 2 0\n1 1 0" -> output 2.

        Input: "1 2 1\n0 2 0" -> output -1.

        So we output:

          #include <iostream>
          #include <algorithm>
          #include <climits>
          using namespace std;

          typedef long long LL;

          int main() {
              LL A, B, C;
              cin >> A >> B >> C;
              LL Lab, Lbc, Lca;
              cin >> Lab >> Lbc >> Lca;

              LL ans = LLONG_MAX;

              // Case 1: alpha only
              if ((B + C) % 2 == 0) {
                  LL v = (B + C) / 2;
                  if (v >= 0 && v <= Lbc) {
                      LL u_low = max(0LL, (B - C) / 2);
                      LL term = (C - B) / 2;
                      LL u_high = min({Lab, Lca - term, (A + B - 1) / 2});
                      // If min with initializer_list is not supported, we break it:
                      // LL u_high = min(Lab, min(Lca - term, (A+B-1)/2));
                      if (u_low <= u_high) {
                          ans = min(ans, 2 * u_low + C);
                      }
                  }
              }

              // Case 2: beta only
              if ((A + C) % 2 == 0) {
                  LL w = (A + C) / 2;
                  if (w >= 0 && w <= Lca) {
                      LL u_low = max(0LL, (A - C) / 2);
                      LL term = (C - A) / 2;
                      LL u_high = min({Lab, Lbc - term, (A + B - 1) / 2});
                      if (u_low <= u_high) {
                          ans = min(ans, 2 * u_low + C);
                      }
                  }
              }

              // Case 3: gamma only
              if ((A + B) % 2 == 0) {
                  LL u = (A + B) / 2;
                  if (u >= 0 && u <= Lab) {
                      LL w_low = max(0LL, (A - B) / 2);
                      LL term = (B - A) / 2;
                      LL w_high = min({Lca, Lbc - term, (A + C - 1) / 2});
                      if (w_low <= w_high) {
                          ans = min(ans, B + 2 * w_low);
                      }
                  }
              }

              if (ans == LLONG_MAX) {
                  cout << -1 << endl;
              } else {
                  cout << ans << endl;
              }

              return 0;
          }

        But note: I used min({...}) again. To be safe for older compilers, we break it.

        Final code without initializer_list:

          #include <iostream>
          #include <algorithm>
          #include <climits>
          using namespace std;

          typedef long long LL;

          int main() {
              LL A, B, C;
              cin >> A >> B >> C;
              LL Lab, Lbc, Lca;
              cin >> Lab >> Lbc >> Lca;

              LL ans = LLONG_MAX;

              // Case 1: alpha only
              if ((B + C) % 2 == 0) {
                  LL v = (B + C) / 2;
                  if (v >= 0 && v <= Lbc) {
                      LL u_low = max(0LL, (B - C) / 2);
                      LL term = (C - B) / 2;
                      LL u_high = min(Lab, min(Lca - term, (A + B - 1) / 2));
                      if (u_low <= u_high) {
                          ans = min(ans, 2 * u_low + C);
                      }
                  }
              }

              // Case 2: beta only
              if ((A + C) % 2 == 0) {
                  LL w = (A + C) / 2;
                  if (w >= 0 && w <= Lca) {
                      LL u_low = max(0LL, (A - C) / 2);
                      LL term = (C - A) / 2;
                      LL u_high = min(Lab, min(Lbc - term, (A + B - 1) / 2));
                      if (u_low <= u_high) {
                          ans = min(ans, 2 * u_low + C);
                      }
                  }
              }

              // Case 3: gamma only
              if ((A + B) % 2 == 0) {
                  LL u = (A + B) / 2;
                  if (u >= 0 && u <= Lab) {
                      LL w_low = max(0LL, (A - B) / 2);
                      LL term = (B - A) / 2;
                      LL w_high = min(Lca, min(Lbc - term, (A + C - 1) / 2));
                      if (w_low <= w_high) {
                          ans = min(ans, B + 2 * w_low);
                      }
                  }
              }

              if (ans == LLONG_MAX) {
                  cout << -1 << endl;
              } else {
                  cout << ans << endl;
              }

              return 0;
          }

        We'll use this.

        Note: (A+B-1)/2: if A+B==0, then (A+B-1)/2 = (-1)/2 -> which in C++ is 0? 
          Actually: (-1)/2 for integers in C++: it is implementation-defined, but usually truncation toward 0 -> then (-1)/2 = 0? 
          But we want floor division? 

          However, note: we require u <= (A+B-1)/2 -> which for A+B=0: we require u<= (-1)/2 -> which we want to be -1? but then we set u_high = min(..., -1) -> then u_high=-1 -> then u_low=0>=-1 -> but then we require u_low<=u_high -> 0<=-1 -> false.

          But we want: if A+B==0, then we are in the state (0,0,C) -> and we are checking Case 1? 
          Actually, we are checking Case 1: 
            Condition: (B+C) % 2: B=0, C=C -> so (0+C)%2 -> if C is even then we enter.

          Then we compute u_high = min(Lab, min(Lca - term, (0+0-1)/2) = min(Lab, min(Lca-term, -1/2)).

          How is -1/2 computed? 
            In C++: (-1)/2 -> if we use integers: it is 0? or -1?

          Let me test:

            #include <iostream>
            int main() {
                cout << (-1)/2 << endl;   // outputs 0? or -1?
            }

          On my machine: it outputs 0? Actually, it depends: in C++98/03, it is implementation-defined.

          To be safe, we can use:

            If A+B==0, then (A+B-1)/2 = (0-1)/2 = -1/2 -> we want to represent floor(-0.5) = -1.

          But note: we are using integer division: truncation toward zero.

          We can use: 
            (A+B-1)/2 -> if A+B==0, then we get -1/2 -> which is 0 in truncation toward zero -> but we want -1.

          How to get floor division for nonnegative numbers? Actually, A+B>=0, so A+B-1 can be negative only when A+B==0.

          We can handle: 
            if (A+B == 0) then (A+B-1)/2 = -1? 

          But note: we are using integers: we can compute:

            LL temp = (A+B-1);
            if (temp < 0) then ... but we don't want to complicate.

          Alternatively, we can use: 
            (A+B-1) / 2   for nonnegative A+B, but when A+B==0, we want -1.

          Actually, we can use: 
            (A+B-1) >> 1   -> but that is the same as integer division.

          Or we can use: 
            (A+B-1) / 2   -> and if A+B==0, then we get 0? but we want -1.

          But note: condition (d) for Case 1: we require u <= (A+B-1)/2 -> which we want to be -1 -> then u_high = min(..., -1) -> then u_high=-1 -> then u_low=0>=-1 -> then we require u_low<=u_high -> 0<=-1 -> false -> which is what we want? 

          Actually, we are in Case 1: we are checking if we can end with alpha only from (0,0,C) -> but we have no alpha? so we cannot end with alpha only -> so we skip.

          So it is okay to have u_high=-1 -> then the condition u_low<=u_high fails -> we skip.

          But if we use truncation toward zero: then (A+B-1)/2 = (-1)/2 = 0 -> then u_high = min(Lab, min(Lca-term, 0)) -> which might be 0 -> then we set k=0 -> which is wrong because we don't have any alpha.

          Therefore, we must use floor division.

          How to compute floor division for integers?

          We can do: 
            if (A+B-1 >= 0) then (A+B-1)/2
            else (A+B-1 - 1) / 2   ??? 

          Actually, floor division: 
            floor((A+B-1)/2) = (A+B-1) >> 1   if we use two's complement? 

          But note: in C++ for negative numbers, integer division truncates toward zero.

          We can use: 
            LL temp = A+B-1;
            LL half = temp / 2;
            if (temp % 2 != 0 && temp < 0) {
                half--;
            }

          But that is complicated.

          Alternatively, we can avoid by:

            We require u <= (A+B-1)/2 -> but we want floor((A+B-1)/2).

          Since A+B>=0, then A+B-1 can be negative only when A+B==0 -> then we want floor(-1/2) = -1.

          We can compute:

            if (A+B == 0) {
                half = -1;
            } else {
                half = (A+B-1)/2;
            }

          But note: (A+B-1)/2 for A+B>=1 is nonnegative and we want the floor which is the same as truncation for nonnegative.

          So we can do:

            LL half = (A+B == 0) ? -1 : (A+B-1)/2;

          Then use half.

          But we have this in three places.

          Alternatively, we can note: condition (d) is automatically satisfied by our u_low and u_high? 

          Actually, we derived that condition (d) is automatically satisfied in Case 1 and Case 2? 

          In Case 1: we require A+B-2*u>0 -> and we set u_high = min(..., (A+B-1)/2) -> which we want to be floor((A+B-1)/2) -> then u<=floor((A+B-1)/2) -> then 2*u<=A+B-1 -> then A+B-2*u>=1>0.

          But if we use truncation toward zero for negative, then for A+B=0: we set u_high=0 -> then u_low=0<=0 -> then we set k=0 -> but then condition (d): A+B-2*u = 0-0=0 -> not >0 -> fails.

          So we must have condition (d) fail? 

          But we skipped condition (d) because we thought it was automatic? 

          Actually, we did not check condition (d) explicitly. We relied on u_high to enforce it.

          Therefore, we must compute floor((A+B-1)/2).

          How about we change the computation of u_high to use floor division?

          We can write a function for floor division of nonnegative numerator? but here numerator can be negative.

          Alternatively, we can use:

            LL half = (A+B-1) / 2;
            if ((A+B-1) % 2 != 0 && (A+B-1) < 0) {
                half--;
            }

          But we don't want to do this everywhere.

          Given the complexity, and since A+B==0 is a rare case, we can do:

            In Case 1: 
                LL half = (A+B-1);
                if (half < 0) {
                    // then we want floor(half/2) = (half-1)/2? 
                    // Actually: half = -1 -> then floor(-1/2) = -1.
                    // We can compute: half = (A+B-1) / 2; // truncation toward zero: for -1/2 -> 0? 
                    // Instead, we do: half = (A+B-1) >> 1; // but for negative, shifting is implementation-defined?
                }

          Alternatively, we can avoid by using:

            We require u <= (A+B-1)/2 (floor division) -> we can compute:

            LL half;
            if (A+B-1 >= 0) {
                half = (A+B-1)/2;
            } else {
                half = (A+B-1 - 1) / 2;   // ? 
                // Example: A+B-1 = -1 -> then (-1-1)/2 = -2/2 = -1 -> which is floor(-0.5)=-1.
                // But is that always: floor(x/2) = (x-1)/2 for negative x? 
                // Actually: 
                //   x = -1: floor(-1/2)=floor(-0.5)=-1 -> (x-1)/2 = (-2)/2=-1 -> correct.
                //   x = -2: floor(-2/2)=floor(-1)=-1 -> (x-1)/2 = (-3)/2 = -1.5 -> truncated to -1? or -2? 
                //   In C++: (-3)/2 = -1 or -2? -> truncation toward zero: -1 -> but we want -1 -> correct? 
                //   Actually: floor(-2/2)=floor(-1)=-1 -> and (x-1)/2 = (-3)/2 -> if truncation toward zero: -1 -> then we get -1 -> correct.
                //   But if we use floor division: we want -1 -> so it works.

                // However, we can simply do: half = (A+B-1) / 2; 
                // and then if (A+B-1) % 2 != 0 and (A+B-1)<0, then half--? 

                // But we don't want to do modulus on negative.

            }

          This is getting messy.

          Given the constraints that A+B==0 is rare, and we are only using this in the u_high and w_high, and we are comparing with u_low and w_low which are nonnegative, we can do:

            In Case 1: 
                LL half;
                if (A+B-1 >= 0) {
                    half = (A+B-1)/2;
                } else {
                    half = -1;   // because (A+B-1)/2 = (-1)/2 -> we want floor(-0.5) = -1.
                }

          But wait: if A+B==0, then A+B-1 = -1 -> then we set half=-1.

          Then u_high = min(Lab, min(Lca-term, half)) = min(Lab, min(Lca-term, -1)) -> which is at most -1.

          Then u_low (which is at least 0) > u_high -> fails.

          So we skip.

          That is what we want.

          Similarly, for the other cases.

          So we can do:

            In each case, when computing the half for condition (d), we do:

            if (A+B-1 < 0) {
                half = -1;
            } else {
                half = (A+B-1)/2;
            }

          But note: we have three cases:

            Case 1: condition (d) uses (A+B-1)/2.
            Case 2: condition (d) uses (A+B-1)/2.
            Case 3: condition (d) uses (A+C-1)/2.

          We can write a helper function:

            LL floor_half(LL x) {
                if (x >= 0) {
                    return x/2;
                } else {
                    return (x-1)/2;   // or we can do: return x>>1 if we assume two's complement and shifting for negative is floor?
                    // But we can simply: 
                    //   return (x) / 2 - (x%2!=0?1:0);   // but modulus for negative is implementation-defined.
                }
            }

          Alternatively, we can use:

            LL floor_half(LL x) {
                if (x % 2 == 0) {
                    return x/2;
                } else {
                    return (x<0) ? (x/2 - 1) : (x/2);
                }
            }

          But this is messy.

          Given the rarity, we can do:

            In Case 1 and Case 2: 
                LL half = (A+B-1);
                if (half < 0) {
                    half = -1;
                } else {
                    half = half / 2;
                }

          And in Case 3: 
                LL half = (A+C-1);
                if (half < 0) {
                    half = -1;
                } else {
                    half = half / 2;
                }

          But note: if half is negative, then we set to -1, which is the floor.

          Then use half.

          We'll do this.

          Revised for Case 1:

            LL half1 = (A+B-1);
            if (half1 < 0) half1 = -1;
            else half1 = half1 / 2;

            then u_high = min(Lab, min(Lca-term, half1));

          Similarly for Case 2: same half1.

          For Case 3:

            LL half3 = (A+C-1);
            if (half3 < 0) half3 = -1;
            else half3 = half3 / 2;

            then w_high = min(Lca, min(Lbc-term, half3));

          But note: we are only using this when the condition (a) holds, and then we have to compute half.

          Let me test with (0,0,1) for Case 3: 
            half3 = (0+0-1) = -1 -> then set to -1.
            then w_high = min(Lca, min(Lbc-term, -1)) -> which is -1.
            then w_low=0>=-1 -> then we require 0<=-1 -> false -> skip.

          But we want to get k=0 for (0,0,1) in Case 3? 
            We are in Case 3: 
                u = (0+0)/2=0 -> true.
                w_low=0.
                w_high = min(Lca, min(Lbc-term, -1)) = -1.
                then 0<=-1 -> false -> skip.

          Why are we not getting it?

          Because condition (d) is not satisfied by our constraint? 

          But condition (d): A+C-2*w>0 -> with w=0: 0+1-0=1>0 -> true.

          So we should not be filtering by w_high = -1.

          The issue: we set half3 = -1, then w_high = -1, then we require w_low<=w_high -> 0<=-1 -> false.

          But we want to allow w=0.

          How did we derive w_high? 
            We require w <= (A+C-1)/2 (floor) -> for (0,0,1): (0+1-1)/2=0/2=0 -> floor(0)=0.

          But we computed half3 = (A+C-1) = (0+1-1)=0? -> no, wait: in Case 3, we have:

            half3 = (A+C-1) = (0+0-1) ??? -> no: 

          In Case 3: 
            We have: 
                condition (d): A+C-2*w>0 -> we require w <= (A+C-1)/2 (floor) -> but note: A and C here are the initial A and C? 

          But in Case 3: 
            We have: 
                A_final = 0, B_final=0, C_final>0.
                We set u = (A+B)/2 = (0+0)/2=0.
                Then C_final = C + u - v - w = C + 0 - v - w -> but we don't have v? 

          Actually, we have: 
                C_final = C + u - v - w = C + 0 - v - w -> but we don't have v? 

          Let me re-derive for Case 3: 
            We have: 
                u = (A+B)/2 = (0+0)/2=0.
                Then C_final = C + u - v - w = 1 + 0 - v - w.

            But we also have: from the equations: 
                v = w + (B-A)/2 = w + (0-0)/2 = w.

            So C_final = 1 + 0 - w - w = 1 - 2*w.

            And we require C_final>0 -> 1-2*w>0 -> w<0.5 -> so w=0.

            Then condition (d) is satisfied for w=0.

          But our constraint for w_high: 
                w_high = min(L_ca, min(L_bc - term, (A+C-1)/2))

          Here: A=0, C=1 -> (A+C-1)=0+1-1=0 -> then (0)/2=0.

          So w_high = min(L_ca, min(L_bc-term, 0)) -> which is 0.

          Then w_low=0<=0 -> then we use w=0 -> k=0.

          Why did we use half3 = (A+C-1) = 0? 

          In the code for Case 3: 
                half3 = (A+C-1) = (0+1-1)=0 -> then we set half3 = 0/2=0.

          So we don't set it to -1.

          Only when (A+C-1)<0 we set to -1.

          In this example: (A+C-1)=0 -> not negative -> so we set half3=0.

          Then w_high=0.

          So it works.

          The earlier example (0,0,1) in Case 3: 
            half3 = (0+1-1)=0 -> then half3=0/2=0.

          Then w_high=0.

          Then w_low=0<=0 -> then k=0.

          But wait: we have to compute half3 = (A+C-1) = (0+1-1)=0 -> then we do not set to -1 -> then half3=0/2=0.

          So the code is:

            in Case 3: 
                LL half3 = A+C-1;
                if (half3 < 0) {
                    half3 = -1;
                } else {
                    half3 = half3 / 2;
                }

          But for (0,0,1): half3=0 -> then half3=0/2=0.

          Then w_high = min(Lca, min(L_bc-term, 0)) -> 0.

          Then it works.

          Therefore, we change the code for the three cases to use floor division for the condition (d) bound.

          Final code:

            // Case 1: alpha only
            if ((B + C) % 2 == 0) {
                LL v = (B + C) / 2;
                if (v >= 0 && v <= Lbc) {
                    LL u_low = max(0LL, (B - C) / 2);
                    LL term = (C - B) / 2;
                    // Compute half = floor((A+B-1)/2)
                    LL half = A+B-1;
                    if (half < 0) {
                        half = -1;
                    } else {
                        half = half / 2;
                    }
                    LL u_high = min(Lab, min(Lca - term, half));
                    if (u_low <= u_high) {
                        ans = min(ans, 2 * u_low + C);
                    }
                }
            }

            // Similarly for Case 2 and Case 3.

          We do the same for the others.

          But note: in Case 2, the bound is the same: (A+B-1)/2.

          In Case 3: the bound is (A+C-1)/2.

          So we change:

            Case 2: 
                LL half = A+B-1;
                if (half < 0) half = -1;
                else half = half/2;
                LL u_high = min(Lab, min(Lbc - term, half));

            Case 3:
                LL half = A+C-1;
                if (half < 0) half = -1;
                else half = half/2;
                LL w_high = min(Lca, min(Lbc - term, half));

          Now, test (0,0,1) in Case 3: 
                half = A+C-1 = 0+1-1=0 -> then half=0/2=0.
                w_high = min(Lca, min(L_bc-term, 0)) -> 0.
                then w_low=0<=0 -> then k=0.

          Test (0,0,0) -> not possible because A+B+C>0.

          Test (0,0,2) in Case 3: 
                u = (0+0)/2=0.
                w_low = max(0, (0-0)/2)=0.
                term = (0-0)/2=0.
                half = A+C-1 = 0+2-1=1 -> then half=1/2=0.
                w_high = min(Lca, min(L_bc-0,0)) =0.
                then k = B + 2*w_low = 0.

          Condition: C_final = C + u - v - w = 2 +0 -0 -0=2>0 -> uniform.

          So it works.

          Therefore, final code:

