 We are given initial counts: A (alpha), B (beta), C (gamma)
 and budgets: Lab (for alpha-beta bridges), Lbc (for beta-gamma), Lca (for gamma-alpha)

 We note that each bridge operation:
   - consumes one shard of two different kinds and produces one shard of the third kind.
   - reduces the total number of shards by 1.

 We wish to end with a uniform rack (all shards of one kind). Therefore, we have three possibilities: 
   all alpha, all beta, or all gamma.

 Let T = A+B+C (initial total). After k bridges, we have T - k shards.

 For a final state of all alpha:
   Then we must have destroyed all beta and gamma. How?
   Note: The operations that involve beta and gamma are:
        beta-gamma -> produces alpha (and we use one bridge of type bc)
        Also, we can have operations that destroy beta and gamma by bridging them with alpha? 
        But note: 
          - Bridging alpha and beta: destroys one alpha and one beta, produces gamma -> not helpful for destroying beta if we want to end with alpha? 
          Actually, we have to think of the entire process.

 Alternate approach:

 We can model the state by (a, b, c) and we have constraints on the bridges: 
   ab (number of alpha-beta bridges) <= Lab
   bc (number of beta-gamma bridges) <= Lbc
   ca (number of gamma-alpha bridges) <= Lca

 And we know that the operations are reversible? Actually, we can also think in terms of invariants.

 However, note the operations:

 Operation AB: (a, b, c) -> (a-1, b-1, c+1)
 Operation BC: (a, b, c) -> (a+1, b-1, c-1)
 Operation CA: (a, b, c) -> (a-1, b+1, c-1)

 We note that the differences modulo 2 might be important.

 Alternatively, we can note that the entire process can be represented by the net effect on the counts.

 Let:
   x = number of AB bridges
   y = number of BC bridges
   z = number of CA bridges

 Then the final state is:
   a_final = A - x - z + y
   b_final = B - x + y - z
   c_final = C + x - y - z

 But note: we require that two of the final counts are zero and one is positive.

 Also, the total bridges k = x+y+z.

 We have constraints: 
   x <= Lab, y <= Lbc, z <= Lca.

 And we require that the final state has two zeros and one positive.

 So we have three cases:

 Case 1: Final state is all alpha -> then b_final = 0, c_final = 0, and a_final = T - k (which must be positive).

   Then:
      B - x + y - z = 0   ... (1)
      C + x - y - z = 0   ... (2)

   Adding (1) and (2): B + C - 2*z = 0  => z = (B+C)/2.

   Then from (1): B - x + y - (B+C)/2 = 0  => y - x = (B+C)/2 - B = (C - B)/2.

   Also, from (2): C + x - y - (B+C)/2 = 0 => x - y = (B+C)/2 - C = (B - C)/2.

   So we have: y = x + (C - B)/2.

   Now, we also have the equation for a_final: 
        a_final = A - x - z + y = A - x - (B+C)/2 + x + (C-B)/2 = A - (B+C)/2 + (C-B)/2 = A - (B+C - (C-B))/2 = A - (2B)/2 = A - B.

   But wait: that doesn't look right. Let me recalculate:

        a_final = A - x - z + y 
                = A - x - (B+C)/2 + [x + (C-B)/2]
                = A - (B+C)/2 + (C-B)/2
                = A - (B+C - (C-B))/2 
                = A - (B+C - C + B)/2 
                = A - (2B)/2 
                = A - B.

   However, we require that the final state is all alpha, so a_final must equal T - k = (A+B+C) - (x+y+z).

   Also, we have k = x+y+z = x + [x+(C-B)/2] + (B+C)/2 = 2x + (C-B+B+C)/2 = 2x + (2C)/2 = 2x + C.

   Then a_final = A+B+C - (2x+C) = A+B - 2x.

   But we also have a_final = A - B.

   So: A+B-2x = A-B  => 2B = 2x => x = B.

   Then y = B + (C-B)/2 = (2B + C - B)/2 = (B+C)/2.

   And z = (B+C)/2.

   Therefore, we require:
        x = B, y = (B+C)/2, z = (B+C)/2.

   Conditions:
        (B+C) must be even.
        x = B must be nonnegative and <= Lab.
        y = (B+C)/2 must be nonnegative and <= Lbc.
        z = (B+C)/2 must be nonnegative and <= Lca.

   And note: we must have nonnegative counts throughout? Actually, we are only concerned with the final state and the constraints on the bridges.

   But also, we must have that the intermediate steps do not lead to negative counts? However, the problem does not require that. 
   But note: the problem says "without exceeding any budget", meaning the total bridges of each type must be within the limits.

   However, we are only computing the total counts of each bridge type. But the problem does not require the path to be nonnegative? 
   Actually, the problem states: "Determine whether it is possible to end with a uniform rack without exceeding any budget".

   So if we can assign nonnegative integers x, y, z that satisfy the above and the constraints, then it is possible.

   But note: we have to check that the counts during the process are nonnegative? The problem does not explicitly require that. 
   However, the constraints say that we start with nonnegative and the operations reduce the counts. But if we do the operations in an arbitrary order, we might get negative.

   But note: the problem does not specify the order. We are only required to check if there exists an order that doesn't go negative? 
   Actually, the problem says "without exceeding any budget", meaning the total bridges of each type is within the limits. 

   However, the examples do not require nonnegative intermediate states? Actually, the problem says "each bridge reduces the total by one", and we start with nonnegative, but we must not have negative counts during the process.

   But note: the problem does not require us to model the order. There is a known fact: if the total counts of each bridge type are nonnegative and the equations hold, then there exists an order? 

   Actually, we can note that the operations are commutative in terms of the net effect? Not exactly. However, we can use the following:

   We require that at every step the counts are nonnegative. This is more complex.

   Alternatively, we can note that the problem constraints are large (up to 2^31) so we cannot simulate. Therefore, the intended solution is to check the necessary conditions.

   Known invariant: the parities of the differences modulo 2.

   Actually, we can also note that the equations we derived for the final state must hold and the bridge counts must be nonnegative and within budgets.

   However, the example: (1,2,0) with budgets (1,1,0) -> we want to end with alpha.

        Then: 
          z = (B+C)/2 = (2+0)/2 = 1 -> but then we require z<=Lca=0 -> fails.

        But wait, in the example they ended with alpha by doing AB then BC.

        So what happened? They did not use the same bridge counts as we derived for the all-alpha case? 

        Actually, in the example they ended with (1,0,0) -> which is all alpha.

        How does that fit?

        We have:
          a_final = 1 = A - x - z + y = 1 - x - z + y
          b_final = 0 = B - x + y - z = 2 - x + y - z
          c_final = 0 = C + x - y - z = 0 + x - y - z

        Equations:
          (1) 1 = 1 - x - z + y  => -x - z + y = 0 => y = x+z.
          (2) 0 = 2 - x + y - z => -x + y - z = -2 => y - x - z = -2.
          (3) 0 = x - y - z.

        From (3): x = y+z.
        Substitute into (2): y - (y+z) - z = -2 => -2z = -2 => z=1.
        Then x = y+1.
        Then from (1): y = (y+1) + 1 => y = y+2 -> contradiction.

        So what? 

        Alternatively, we must consider that the operations are not independent? Or we have to account for the fact that the same bridge type might be used in different orders?

        Actually, the equations we wrote for the final state are linear and must hold. But we have three equations and three unknowns? 

        However, we have:
          a_final = A - x - z + y
          b_final = B - x + y - z
          c_final = C + x - y - z

        And we set two of them to zero and the third to T-k.

        But note: the equations are dependent because (a_final + b_final + c_final) = A+B+C - (x+y+z) = T - k, which is consistent.

        So we have two independent equations. 

        For the all-alpha case: we set b_final=0 and c_final=0.

        Then we have:
          B - x + y - z = 0   ... (1)
          C + x - y - z = 0   ... (2)

        And we have a_final = A - x - z + y = A + (y - x - z) = A + ( (from (1): y - x - z = -B + 2x? ) ... not directly.

        Actually, we can solve:

          (1): y - x - z = -B
          (2): x - y - z = -C

        Then adding: -2z = -B-C => z = (B+C)/2.

        Then from (1): y - x = -B + z = -B + (B+C)/2 = (C-B)/2.

        So we have: y = x + (C-B)/2.

        Now, we also have the constraint that the counts must be nonnegative? Actually, we don't have an equation for nonnegativity of intermediate states.

        But note: we have to check that the bridge counts are nonnegative: x>=0, y>=0, z>=0.

        And we have: z = (B+C)/2 must be integer and nonnegative -> so B+C must be even and nonnegative (which it is).

        Then y = x + (C-B)/2. Since (C-B) might be negative, we require that (C-B)/2 is an integer? Actually, note that (B+C) is even => (B and C have same parity) => (C-B) is even => (C-B)/2 is integer.

        Then we can choose x? Actually, we have one free variable? But we have two equations and three unknowns? 

        Actually, we have two equations and we expressed y and z in terms of x? 

        But note: we have no more equations. So we have a family of solutions: 
            z = (B+C)/2
            y = x + (C-B)/2

        Now, we also have the constraint that the bridge counts must be within the budgets: 
            x <= Lab, y <= Lbc, z <= Lca.

        And we require x>=0, y>=0, z>=0.

        Since z is fixed, we require z<=Lca and z>=0 -> which we have if (B+C) is even and nonnegative and (B+C)/2<=Lca.

        Then we require y = x + (C-B)/2 >=0 and <= Lbc, and x>=0 and <=Lab.

        So we can choose x? Actually, we have to check if there exists an integer x>=0 such that:
            x >= max(0, - (C-B)/2)   [to make y>=0: x >= (B-C)/2? because (C-B)/2 = - (B-C)/2, so if (C-B)/2 is negative then we require x >= (B-C)/2? ]

        Actually: y = x + (C-B)/2 >=0  => x >= (B-C)/2.

        But note: (B-C)/2 might be negative? Then x>=0 suffices.

        So: x >= max(0, (B-C)/2) and x <= Lab, and also y = x + (C-B)/2 <= Lbc.

        Then we can set x to the smallest possible: x0 = max(0, (B-C)/2) and then check if y0 = x0 + (C-B)/2 <= Lbc.

        But note: we also have to check that the final a_final is positive? Actually, we require that the final state has at least one shard? 
        The problem says "uniform rack", which could be zero? But note: the total shards after k bridges is T-k, and we started with T>0. 
        And we require two zeros and one positive. So a_final must be positive.

        How do we compute a_final? 
          a_final = A - x - z + y 
                   = A - x - (B+C)/2 + [x + (C-B)/2]
                   = A - (B+C)/2 + (C-B)/2
                   = A - (B+C - (C-B))/2 
                   = A - (B+C - C + B)/2 
                   = A - (2B)/2 
                   = A - B.

        But wait, that doesn't depend on x? 

        So a_final = A - B.

        We require a_final>0? Actually, the problem says "uniform rack", meaning all shards of one kind. It could be zero? 
        But note: the problem states "without exceeding any budget" and we are destroying shards. However, if a_final=0 then we have no shards? 
        But the problem says "the vaults" and "remaining shards". The problem says "end with a uniform rack", which could be empty? 

        However, the constraint: A+B+C>0 initially, and each bridge reduces by one, so we end with T-k>0? Actually, if we end with zero shards, then we have no shards -> is that uniform? 
        The problem does not specify. But note: the examples end with positive.

        Let me check the problem: "end with a uniform rack (all remaining shards of a single kind)". So if there are no shards, then trivially all remaining shards (none) are of a single kind? 
        But the problem says "the vaults" and "remaining shards", so it might be acceptable? However, the problem also says "the minimum number of bridges", and if we can end with zero then that might be an option.

        But note: the example: (1,2,0) -> they ended with (1,0,0) which is positive.

        How about if we end with zero? Then we have destroyed everything. That requires T-k=0 -> k=T.

        And we require two of the final counts to be zero and the third zero? Actually, that's three zeros.

        So we have two possibilities: either two zeros and one positive, or all zeros.

        But note: the equations for the all-alpha case: we set b_final=0 and c_final=0, then a_final = A-B. 
        If A-B=0, then we have all zeros? 

        So we allow a_final>=0? Actually, we require nonnegative counts at the end? 

        Therefore, for the all-alpha case we require:
          a_final = A-B >=0? Actually, we don't require that? We require that the state is (a_final,0,0) and a_final>=0.

        So we require A-B>=0? 

        But wait: we computed a_final = A-B. So we require A-B>=0.

        However, in the example: A=1, B=2 -> A-B = -1 -> negative? 

        But in the example they ended with (1,0,0) -> which is not the all-alpha state we computed? 

        What went wrong? 

        Actually, we set the equations for the all-alpha state: we set b_final=0 and c_final=0. 
        Then we computed a_final = A-B. But in the example, they did not end with a_final = A-B? 

        Let me recast: the example did two operations: 
          Operation AB: (1,2,0) -> (0,1,1)
          Operation BC: (0,1,1) -> (1,0,0)

        So the final state is (1,0,0). 

        How does that match our equations for the all-alpha state? 
          We set: 
            b_final = 0 -> holds.
            c_final = 0 -> holds.
            a_final = 1.

        But our equation gave a_final = A-B = 1-2 = -1 -> which is not 1.

        Therefore, our derivation must be flawed.

        Let me re-derive:

          Operation AB: (a, b, c) -> (a-1, b-1, c+1)
          Operation BC: (a, b, c) -> (a+1, b-1, c-1)

          So starting from (1,2,0):
            After AB: (0,1,1)
            After BC: (0+1, 1-1, 1-1) = (1,0,0)

          So the net effect: 
            a_final = 1 = 1 - (1 AB) - (0 CA) + (1 BC) ? 
            But wait: we did one AB and one BC.

          In our variables: 
            x = AB = 1
            y = BC = 1
            z = CA = 0

          Then: 
            a_final = A - x - z + y = 1 - 1 - 0 + 1 = 1 -> matches.
            b_final = B - x + y - z = 2 - 1 + 1 - 0 = 2 -> but we have 0? 

          Wait, that doesn't match.

        Correction: the operations:

          Operation AB: 
            a = a - 1
            b = b - 1
            c = c + 1

          Operation BC:
            a = a + 1
            b = b - 1
            c = c - 1

          So net: 
            a: 1 - 1 + 1 = 1
            b: 2 - 1 - 1 = 0
            c: 0 + 1 - 1 = 0

          Therefore, the equations are:

            a_final = A - x - z + y   -> but note: in BC we add one to a, so that's +y? 
            However, in AB we subtract one from a -> that's -x, and in CA we subtract one from a -> that's -z.

          So: a_final = A - x + y - z? 

          Similarly, for b:
            AB: subtract one -> -x
            BC: subtract one -> -z? but wait, BC is represented by y -> so -y? 
            and CA: adds one -> +z? 

          Actually, we defined:
            x: AB bridges -> each AB: a--, b--, c++
            y: BC bridges -> each BC: a++, b--, c--
            z: CA bridges -> each CA: a--, b++, c--

          Then:
            a_final = A - x + y - z
            b_final = B - x - y + z   ??? 

          But wait: for b: 
            AB: subtract one -> -x
            BC: subtract one -> -y
            CA: add one -> +z

          So: b_final = B - x - y + z.

          And c_final = C + x - y - z? 
            AB: +x
            BC: -y
            CA: -z

          So: c_final = C + x - y - z.

          Now, for the example: 
            a_final = 1 - 1 + 1 - 0 = 1 -> correct.
            b_final = 2 - 1 - 1 + 0 = 0 -> correct.
            c_final = 0 + 1 - 1 - 0 = 0 -> correct.

          So we had the equations wrong for b_final and a_final.

          Correction:

            a_final = A - x + y - z
            b_final = B - x - y + z
            c_final = C + x - y - z

          Now, for the all-alpha case: we require b_final=0 and c_final=0.

          Then:
            B - x - y + z = 0   ... (1)
            C + x - y - z = 0   ... (2)

          And a_final = A - x + y - z.

          Now, we can solve:

          Add (1) and (2): B + C - 2y = 0 -> y = (B+C)/2.

          Then from (1): B - x - (B+C)/2 + z = 0 -> z - x = (B+C)/2 - B = (C-B)/2.

          So: z = x + (C-B)/2.

          Then a_final = A - x + [x + (C-B)/2] - (B+C)/2 
                      = A + (C-B)/2 - (B+C)/2 
                      = A + (C-B - B - C)/2 
                      = A + (-2B)/2 
                      = A - B.

          Again we get a_final = A-B? 

          But in the example: A=1, B=2 -> A-B = -1, but we got 1.

          What? 

          Let me plug in the example: 
            We have: y = (B+C)/2 = (2+0)/2 = 1.
            z = x + (C-B)/2 = x + (0-2)/2 = x - 1.

          Then a_final = 1 - x + 1 - (x-1) ??? 

          Actually, we have: a_final = A - x + y - z = 1 - x + 1 - (x-1) = 1 - x + 1 - x + 1 = 3 - 2x.

          But we did x=1: then a_final = 3-2=1 -> matches.

          So the expression for a_final is not independent of x? 

          Actually, we have: 
            a_final = A - x + y - z 
                    = A - x + (B+C)/2 - [x + (C-B)/2]
                    = A - x + (B+C)/2 - x - (C-B)/2
                    = A - 2x + (B+C - (C-B))/2
                    = A - 2x + (2B)/2
                    = A - 2x + B.

          So a_final = A + B - 2x.

          And we require a_final>=0.

          In the example: A+B-2x = 1+2-2*1 = 1 -> which is positive.

          So for the all-alpha case, we require:
            y = (B+C)/2 must be an integer and nonnegative -> so B+C even and >=0.
            z = x + (C-B)/2 must be nonnegative -> so x >= (B-C)/2 (if (C-B)/2 is negative, then we require x>= (B-C)/2? Actually, (C-B)/2 = - (B-C)/2, so x>= (B-C)/2? 
            But note: (B-C)/2 might be negative -> then x>=0 suffices.

            And we require:
                x>=0, y>=0, z>=0 -> 
                x>=0, 
                y=(B+C)/2>=0 (given B+C>=0 and even, so nonnegative),
                z = x + (C-B)/2 >=0 -> x >= (B-C)/2.

            And also the budgets: 
                x<=Lab, y<=Lbc, z<=Lca.

            And we require a_final = A+B-2x >=0 -> x <= (A+B)/2.

          So we need to check if there exists an integer x such that:
                max(0, (B-C)/2) <= x <= min(Lab, (A+B)/2, ...)   but note: we also have z<=Lca -> x + (C-B)/2 <= Lca -> x <= Lca - (C-B)/2.

          And also y<=Lbc -> (B+C)/2 <= Lbc.

          So conditions for all-alpha:
            Condition1: (B+C) is even.
            Condition2: (B+C)/2 <= Lbc.
            Condition3: There exists an integer x in [max(0, (B-C)/2), min(Lab, Lca - (C-B)/2, (A+B)/2)]? 

          But note: (A+B)/2 might not be an integer? Actually, a_final = A+B-2x must be nonnegative -> so x <= (A+B)/2, but x is integer so we can take floor? 
          Actually, we require A+B-2x>=0 -> x <= (A+B)/2, and since x is integer, we can let x_max = min(Lab, Lca - (C-B)/2, (A+B)//2) [but note: (A+B) might be odd? then floor((A+B)/2)].

          However, note: a_final = A+B-2x is an integer and we require nonnegative -> so x <= floor((A+B)/2) is not the same as (A+B)/2 if odd? 
          Actually, we can write: x <= (A+B)/2 -> if (A+B) is odd, then x <= (A+B-1)/2? 

          But note: the condition is A+B-2x>=0 -> x <= (A+B)/2. Since x is integer, we can set x_max = min(Lab, Lca - (C-B)/2, (A+B)/2) and then if x_max is at least the lower bound then we have a solution.

          However, we don't need to iterate: we just need to check if the interval [L, R] is nonempty, where:
            L = max(0, (B-C)/2)
            R = min(Lab, Lca - (C-B)/2, (A+B)/2)   [but note: (A+B)/2 might not be integer -> we can take floor? Actually, we require x to be integer and x<= (A+B)/2 -> so the maximum integer x is floor((A+B)/2).]

          But note: (A+B)/2 might be fractional? Then we take the floor? 

          Actually, we can let R = min(Lab, Lca - (C-B)/2, (A+B)/2) and then if L<=R then we have a solution.

          However, we must be cautious: (C-B)/2 might be fractional? But we know that (B+C) is even -> then (B and C have the same parity) -> then (C-B) is even -> so (C-B)/2 is integer.

          Similarly, (B-C)/2 is integer.

          And (A+B)/2: we don't know if A+B is even? But we require A+B-2x>=0 -> x<= (A+B)/2. 
          Since x is integer, we can let R = min(Lab, Lca - (C-B)/2, (A+B)/2)   [using real division] and then if L<=R then there exists an integer x? 

          Actually, we can take R = min(Lab, Lca - (C-B)/2, (A+B)/2) and then if L<=R, then we can choose x = ceil(L) but we don't need to: we just need to know existence.

          But note: L and R are integers? 
            L = max(0, (B-C)/2) -> integer because (B-C) is even? 
            Actually, (B+C) is even -> then (B and C have the same parity) -> then (B-C) is even -> so (B-C)/2 is integer.

          And (A+B)/2: we don't know? But we don't require it to be integer? We are taking the minimum of real numbers? 

          Actually, we can do: 
            Let L0 = max(0, (B-C)/2);
            Let R0 = min(Lab, Lca - (C-B)/2);
            Let R1 = (A+B)/2;   // this is a real number? but we can use integer comparison: we require x <= (A+B)/2 -> so we can set R = min(R0, floor((A+B)/2))? 

          However, note: we are working with integers: A, B, C are integers. So (A+B) is integer -> (A+B)/2 might be integer or half-integer.

          We require x to be integer and x<= (A+B)/2 -> so the maximum integer x is floor((A+B)/2). 

          But note: if (A+B) is even, then (A+B)/2 is integer -> then x<= (A+B)/2.
          if (A+B) is odd, then (A+B)/2 = k+0.5 -> then x<=k+0.5 -> so x<=k.

          So we can set: 
            R = min(Lab, Lca - (C-B)/2, (A+B)/2)   -> but this is real? 

          Alternatively, we can avoid real numbers by:

            Condition for x: 
                x <= (A+B)/2   -> 2x <= A+B.

          So we can check: 
            We require an integer x such that:
                x >= L0 = max(0, (B-C)/2)
                x <= min(Lab, Lca - (C-B)/2)
                and 2x <= A+B.

          Then we can set x_min = L0, and then check if there exists x in [x_min, min(Lab, Lca - (C-B)/2)] such that 2x<=A+B.

          But note: if min(Lab, Lca - (C-B)/2) is finite, then we can check the smallest x that satisfies the lower bound: if 2*x_min <= A+B, then we have a solution.

          Actually, we don't need to know the exact x: we only need to know if there exists one.

          So: 
            Let x_low = max(0, (B-C)/2);
            Let x_high = min(Lab, Lca - (C-B)/2);

            Then we require x_low <= x_high and 2*x_low <= A+B? 

          But note: we require 2x<=A+B for some x in [x_low, x_high]. The smallest x in the interval is x_low, so if 2*x_low<=A+B, then we can choose x=x_low.

          However, what if x_low is not in the interval? We defined x_low = max(0, (B-C)/2) and x_high = min(...), and we require x_low<=x_high.

          Then if 2*x_low<=A+B, then we have a solution.

          But what if 2*x_low > A+B? then no solution? 

          Actually, we might have a larger x that satisfies 2x<=A+B? No, because if x_low is the smallest x and 2*x_low>A+B, then any larger x would have 2x>=2*x_low>A+B.

          So condition: 
            Condition1: (B+C) is even.
            Condition2: (B+C)/2 <= Lbc.
            Condition3: x_low = max(0, (B-C)/2) <= x_high = min(Lab, Lca - (C-B)/2)
            Condition4: 2*x_low <= A+B.

          Then we have a solution for all-alpha.

          The total bridges k = x+y+z = x + (B+C)/2 + (x + (C-B)/2) = 2x + (B+C+C-B)/2 = 2x + (2C)/2 = 2x+C.

          But note: we are free to choose x? and we want the minimum number of bridges? 

          So we want the minimum k over the valid x? 

          k = 2x + C.

          To minimize k, we take the smallest x: x = x_low.

          Then k_min = 2*x_low + C.

          However, we must check that with x=x_low, we have 2*x_low<=A+B? -> which we have by condition4.

          So for all-alpha, we can compute:
            if (B+C) % 2 != 0 -> skip.
            if (B+C)/2 > Lbc -> skip.
            x_low = max(0, (B-C)/2)
            x_high = min(Lab, Lca - (C-B)/2)
            if x_low > x_high -> skip.
            if 2*x_low > A+B -> skip.
            then candidate = 2*x_low + C.

          But note: we are not forced to take the smallest x? we want the minimum bridges. 
          However, k = 2x+C -> so increasing x increases k. Therefore, we take the smallest x.

        Similarly, we can do for all-beta and all-gamma.

        However, note: the problem asks for the minimum number of bridges to reach a uniform rack (any uniform rack). 
        So we have three cases: all-alpha, all-beta, all-gamma.

        We compute the minimum k for each case that is feasible, and then take the minimum k over the three cases.

        If none is feasible, output -1.

        Now, let's do for all-beta:

          We require a_final=0 and c_final=0.

          Equations:
            a_final = A - x + y - z = 0   ... (1)
            c_final = C + x - y - z = 0   ... (2)

          Then we can solve:

          Add (1) and (2): A+C -2z = 0 -> z = (A+C)/2.

          Then from (1): A - x + y - (A+C)/2 = 0 -> y - x = (A+C)/2 - A = (C-A)/2.

          So: y = x + (C-A)/2.

          Then b_final = B - x - y + z 
                      = B - x - [x + (C-A)/2] + (A+C)/2 
                      = B - 2x - (C-A)/2 + (A+C)/2 
                      = B - 2x + ( -C+A + A+C )/2 
                      = B - 2x + (2A)/2 
                      = B - 2x + A.

          So b_final = A+B-2x.

          We require b_final>=0 -> x <= (A+B)/2.

          Conditions for all-beta:
            Condition1: (A+C) is even.
            Condition2: z = (A+C)/2 <= Lca.
            Condition3: y = x + (C-A)/2 -> so we require x >= (A-C)/2? 
                       and x>=0, and also y<=Lbc -> x + (C-A)/2 <= Lbc -> x <= Lbc - (C-A)/2.
            Condition4: x <= (A+B)/2 (from b_final>=0) and also we have the constraint from the budget for x: x<=Lab.

            And we require an integer x such that:
                x_low = max(0, (A-C)/2)
                x_high = min(Lab, Lbc - (C-A)/2, (A+B)/2)   [but again, we have to be cautious with the last term: we require x<= (A+B)/2 -> so we can use the same as before: we require 2x<=A+B]

          Actually, we can set:
            x_low = max(0, (A-C)/2)
            x_high = min(Lab, Lbc - (C-A)/2)

            and then we require x_low <= x_high and 2*x_low<=A+B.

          Then candidate k = x+y+z = x + [x+(C-A)/2] + (A+C)/2 = 2x + (C-A+A+C)/2 = 2x + (2C)/2 = 2x+C.

          But wait: k = x+y+z = x + y + z = x + (x+(C-A)/2) + (A+C)/2 = 2x + (C-A+A+C)/2 = 2x + (2C)/2 = 2x+C.

          So k = 2x+C.

          To minimize k, we take x = x_low -> k_min = 2*x_low + C.

        Finally, all-gamma:

          We require a_final=0 and b_final=0.

          Equations:
            a_final = A - x + y - z = 0   ... (1)
            b_final = B - x - y + z = 0   ... (2)

          Then we can solve:

          Add (1) and (2): A+B -2x = 0 -> x = (A+B)/2.

          Then from (1): A - (A+B)/2 + y - z = 0 -> y - z = (A+B)/2 - A = (B-A)/2.

          So: y = z + (B-A)/2.

          Then c_final = C + x - y - z 
                      = C + (A+B)/2 - [z + (B-A)/2] - z 
                      = C + (A+B)/2 - (B-A)/2 - 2z 
                      = C + (A+B - B + A)/2 - 2z 
                      = C + (2A)/2 - 2z 
                      = C + A - 2z.

          We require c_final>=0 -> z <= (A+C)/2.

          Conditions for all-gamma:
            Condition1: (A+B) is even.
            Condition2: x = (A+B)/2 <= Lab.
            Condition3: y = z + (B-A)/2 -> so we require z >= (A-B)/2? 
                       and z>=0, and also y<=Lbc -> z + (B-A)/2 <= Lbc -> z <= Lbc - (B-A)/2.
            Condition4: z <= (A+C)/2 (from c_final>=0) and also z<=Lca.

            And we require an integer z such that:
                z_low = max(0, (A-B)/2)
                z_high = min(Lca, Lbc - (B-A)/2, (A+C)/2)

            and then we require 2*z_low <= A+C? -> but wait, we have c_final = A+C-2z>=0 -> z<= (A+C)/2 -> which we have by z_high including (A+C)/2? 

            Actually, we don't have an explicit constraint that forces 2*z_low<=A+C? because we set z_high = min(..., (A+C)/2) -> so if z_low<=z_high, then we can choose z=z_low and then c_final = A+C-2*z_low>=0? 

            But note: we require c_final>=0 -> which is satisfied by z<= (A+C)/2 -> and we have z_low<=z_high and z_high<= (A+C)/2 -> so z_low<= (A+C)/2 -> then 2*z_low<=A+C? 

            Actually, no: if (A+C) is odd, then (A+C)/2 is not integer -> but we defined z_high = min(..., (A+C)/2) -> which is real? 

            We can do: we require z_low <= z_high and then we can choose z=z_low -> then c_final = A+C-2*z_low>=0? 

            But note: we don't have a direct constraint that forces that. However, we have defined z_high to be at most (A+C)/2 -> so z_low<= (A+C)/2 -> then 2*z_low<=A+C? 

            Actually, if (A+C) is even, then (A+C)/2 is integer -> then z_high<= (A+C)/2 -> then z_low<= (A+C)/2 -> then 2*z_low<=A+C? -> not necessarily: if z_low = (A+C)/2, then 2*z_low = A+C -> then c_final=0 -> which is allowed.

            But if z_low > (A+C)/2? -> but we have z_low<=z_high and z_high<= (A+C)/2 -> so z_low<= (A+C)/2 -> then 2*z_low<=A+C? 

            Actually, 2*z_low <= 2*( (A+C)/2 ) = A+C -> so yes.

          Therefore, we only require:
            Condition1: (A+B) is even.
            Condition2: x = (A+B)/2 <= Lab.
            Condition3: z_low = max(0, (A-B)/2) <= z_high = min(Lca, Lbc - (B-A)/2, (A+C)/2)   [but note: (A+C)/2 might be real? we can use the same as before: we require z_high to be at least z_low]

          Then candidate k = x+y+z = (A+B)/2 + [z + (B-A)/2] + z = (A+B)/2 + (B-A)/2 + 2z = (A+B+B-A)/2 + 2z = (2B)/2 + 2z = B + 2z.

          To minimize k, we take the smallest z: z = z_low -> k_min = B + 2*z_low.

        Summary:

        We consider three cases:

        Case 1: all-alpha
          Conditions:
            (B+C) % 2 == 0
            y = (B+C)/2 <= Lbc
            x_low = max(0, (B-C)/2)
            x_high = min(Lab, Lca - (C-B)/2)   [note: (C-B)/2 = - (B-C)/2, so Lca - (C-B)/2 = Lca + (B-C)/2? -> no: we have z = x + (C-B)/2, and we require z<=Lca -> x<= Lca - (C-B)/2 = Lca + (B-C)/2? 
            Actually: (C-B)/2 = - (B-C)/2 -> so Lca - (C-B)/2 = Lca + (B-C)/2.

            But note: (B-C)/2 might be negative -> then Lca + (B-C)/2 might be less than Lca.

            Actually, we can write: 
                z = x + (C-B)/2 <= Lca  => x <= Lca - (C-B)/2.

            And (C-B)/2 is an integer.

            Then we require x_low <= x_high and 2*x_low<=A+B.

            Then candidate1 = 2*x_low + C.

        Case 2: all-beta
          Conditions:
            (A+C) % 2 == 0
            z = (A+C)/2 <= Lca
            x_low = max(0, (A-C)/2)
            x_high = min(Lab, Lbc - (C-A)/2)   [because y = x + (C-A)/2 <= Lbc -> x<= Lbc - (C-A)/2]

            and 2*x_low<=A+B.

            Then candidate2 = 2*x_low + C.

        Case 3: all-gamma
          Conditions:
            (A+B) % 2 == 0
            x = (A+B)/2 <= Lab
            z_low = max(0, (A-B)/2)
            z_high = min(Lca, Lbc - (B-A)/2, (A+C)/2)   [because y = z + (B-A)/2 <= Lbc -> z<= Lbc - (B-A)/2, and also z<= (A+C)/2 from c_final>=0, and z<=Lca]

            Then candidate3 = B + 2*z_low.

        Then answer = min(candidate1, candidate2, candidate3) over the cases that are feasible.

        If none is feasible, return -1.

        Let's test with the first example: (A,B,C)=(1,2,0), budgets=(Lab,Lbc,Lca)=(1,1,0)

        Case1: all-alpha
          Condition1: (B+C)=2+0=2 even -> ok.
          Condition2: y = (2+0)/2=1 <= Lbc=1 -> ok.
          x_low = max(0, (2-0)/2)=max(0,1)=1.
          x_high = min(Lab=1, Lca - (0-2)/2) = min(1, 0 - (-2)/2) = min(1, 0+1)=min(1,1)=1.
          Then x_low<=x_high -> ok.
          Condition4: 2*x_low=2<=A+B=1+2=3 -> ok.
          candidate1 = 2*x_low+C = 2*1+0=2.

        Case2: all-beta
          Condition1: (A+C)=1+0=1 -> odd -> skip.

        Case3: all-gamma
          Condition1: (A+B)=1+2=3 -> odd -> skip.

        So answer = 2.

        Second example: (1,2,1) with budgets (0,2,0)

        We want to check if we can get uniform.

        Case1: all-alpha
          Condition1: (B+C)=2+1=3 -> odd -> skip.

        Case2: all-beta
          Condition1: (A+C)=1+1=2 even -> ok.
          Condition2: z = (1+1)/2=1 <= Lca=0? -> no -> skip.

        Case3: all-gamma
          Condition1: (A+B)=1+2=3 -> odd -> skip.

        So no case -> return -1.

        Another example: (2,2,0) with budgets (1,1,1) -> can we get uniform?

        Possibility: 
          We can do:
            AB: (2,2,0) -> (1,1,1) -> then we can do BC: (1,1,1) -> (2,0,0) -> all alpha? 
            Or CA: (1,1,1) -> (0,2,0) -> all beta.

          So we have two ways.

        Let's check:

        Case1: all-alpha
          Condition1: (B+C)=2+0=2 even -> ok.
          Condition2: y = (2+0)/2=1 <= Lbc=1 -> ok.
          x_low = max(0, (2-0)/2)=1.
          x_high = min(Lab=1, Lca - (0-2)/2)=min(1, 1 - (-1)) = min(1, 1+1)=min(1,2)=1.
          Condition4: 2*x_low=2<=A+B=2+2=4 -> ok.
          candidate1 = 2*1+0=2.

        Case2: all-beta
          Condition1: (A+C)=2+0=2 even -> ok.
          Condition2: z = (2+0)/2=1 <= Lca=1 -> ok.
          x_low = max(0, (2-0)/2)=1.
          x_high = min(Lab=1, Lbc - (0-2)/2)=min(1, 1 - (-1)) = min(1,2)=1.
          Condition4: 2*x_low=2<=A+B=2+2=4 -> ok.
          candidate2 = 2*1+0=2.

        Case3: all-gamma
          Condition1: (A+B)=2+2=4 even -> ok.
          Condition2: x = (2+2)/2=2 <= Lab=1? -> no -> skip.

        Then answer = min(2,2)=2.

        But note: we have two ways to get uniform: both take 2 bridges.

        However, we can also get uniform in one bridge? 
          We cannot: because after one bridge we have (1,1,1) -> not uniform.

        So minimum is 2.

        But note: we have two candidates: both 2.

        So we return 2.

        Another example: (3,0,0) -> already uniform? 
          Then we require 0 bridges.

        Case1: all-alpha -> we are already there? 
          Conditions:
            (B+C)=0+0=0 even -> ok.
            y = (0+0)/2=0<=Lbc -> ok.
            x_low = max(0, (0-0)/2)=0.
            x_high = min(Lab, Lca - (0-0)/2)=min(Lab, Lca) -> but we don't know budgets? 

          Actually, we are given budgets. Let budgets be (0,0,0) -> then:
            Condition2: y=0<=0 -> ok.
            x_low=0, x_high = min(0,0)=0 -> ok.
            Condition4: 2*0<=3+0=3 -> ok.
            candidate1 = 2*0+0=0.

          So we return 0.

        But note: we are already uniform -> so 0 bridges.

        Therefore, we must consider that we might already be uniform.

        How do we handle that? 

        Actually, the problem says: "end with a uniform rack", and we start with (3,0,0) -> which is uniform.

        So we require 0 bridges.

        Our case1 for all-alpha: 
          We set the final state to all-alpha: which we are already in.

          How do we model that? 

          We have:
            a_final = A - x + y - z = 3 - x + y - z = 3? -> but we want 3? 
            Actually, we want the final state to be (3,0,0). 

          So we set:
            b_final = 0 -> 0 - x - y + z = 0 -> -x-y+z=0.
            c_final = 0 -> 0 + x - y - z = 0 -> x-y-z=0.

          Then we have:
            -x-y+z=0
            x-y-z=0

          Adding: -2y=0 -> y=0.
          Then from the second: x-z=0 -> x=z.

          Then a_final = 3 - x + 0 - x = 3-2x.

          We require a_final=3 -> 3-2x=3 -> x=0.

          Then z=0.

          So we need x=0,y=0,z=0.

          Conditions:
            Condition1: (B+C)=0 even -> ok.
            Condition2: y=0<=Lbc -> ok.
            x_low = max(0, (0-0)/2)=0.
            x_high = min(Lab, Lca - (0-0)/2)=min(Lab,Lca) -> if Lab>=0 and Lca>=0 then min(Lab,Lca)>=0 -> so if Lab>=0 and Lca>=0 then x_high>=0 -> so x_low<=x_high -> ok.
            Condition4: 2*0<=3+0=3 -> ok.

          candidate1 = 2*0+0=0.

        So it works.

        Therefore, we can use the same formulas.

        Implementation:

        We'll check the three cases. For each case, we check the conditions and compute the candidate k if feasible.

        Then we take the minimum candidate k over the three cases.

        If none is feasible, return -1.

        Note: We must use integer arithmetic and be cautious with the bounds (which are large, up to 2^31).

        Steps:

        Let A, B, C and Lab, Lbc, Lca.

        candidate = a big number (like 2e18? but note k can be as large as T, which is A+B+C, and A+B+C can be up to 3*2^31 -> so we use long long and set candidate to LLONG_MAX)

        Case1: all-alpha
          if ((B+C) % 2 != 0) -> skip.
          Let y = (B+C)/2;
          if (y > Lbc) -> skip.
          Let x_low = max(0LL, (B-C)/2);   // note: (B-C) might be negative -> then (B-C)/2 is negative -> then max(0, negative)=0.
          Let term = (C-B)/2;   // which is an integer because (B+C) even -> (B-C) even -> (C-B) even.
          Let x_high = min({Lab, Lca - term});   // but note: we also have the constraint from a_final: we require 2*x_low<=A+B? -> but we haven't checked x_high yet.

          Actually, we have two constraints on x: 
            x must be at least x_low and at most x_high = min(Lab, Lca - term)
            and also we require 2*x<=A+B -> but we are going to use x_low to compute candidate, so we require 2*x_low<=A+B.

          So:
            if (x_low <= x_high && 2*x_low <= A+B) {
                k_candidate = 2*x_low + C;
                candidate = min(candidate, k_candidate);
            }

        But note: we might have multiple x that work? but we are taking the smallest x to minimize k.

        However, we must also check that x_low is within [x_low, x_high]? -> we have x_low<=x_high by the if condition.

        Case2: all-beta
          if ((A+C) % 2 != 0) -> skip.
          Let z = (A+C)/2;
          if (z > Lca) -> skip.
          Let x_low = max(0LL, (A-C)/2);
          Let term = (C-A)/2;   // integer because (A+C) even -> (A-C) even.
          Let x_high = min({Lab, Lbc - term});
          if (x_low <= x_high && 2*x_low <= A+B) {
              k_candidate = 2*x_low + C;
              candidate = min(candidate, k_candidate);
          }

        Case3: all-gamma
          if ((A+B) % 2 != 0) -> skip.
          Let x = (A+B)/2;
          if (x > Lab) -> skip.
          Let z_low = max(0LL, (A-B)/2);
          Let term1 = (B-A)/2;   // integer because (A+B) even -> (A-B) even.
          Let z_high = min({Lca, Lbc - term1, (A+C)/2});   // note: (A+C)/2 might be fractional? but we are using integer division? -> but we have condition that (A+B) even, but (A+C) might be odd? 
          Actually, we don't require (A+C) even for this case? 
          But note: we have c_final = A+C-2*z>=0 -> so we require z<=(A+C)/2 -> which might be fractional? 

          How to compute z_high? 
            We require z <= Lca
            z <= Lbc - term1
            z <= (A+C)/2   -> but if (A+C) is odd, then (A+C)/2 is not integer -> then we can use floor? 

          However, note: we are going to use z_low = max(0, (A-B)/2) and then we require z_low<=z_high.

          But we defined z_high as the minimum of three terms. The third term is (A+C)/2 -> which might be fractional. 

          We can do: 
            z_high = min(Lca, Lbc - term1);
            z_high = min(z_high, (A+C)/2);   // but if (A+C) is odd, then (A+C)/2 is not integer -> then we can use floor division? 

          Actually, we require z <= (A+C)/2 -> so the maximum integer z is floor((A+C)/2). 

          But note: we are using integers: we can compute floor((A+C)/2) as (A+C)/2 when using integer division? 

          In C++ for nonnegative integers, (A+C)/2 is floor division.

          But note: A, C are nonnegative.

          So we can compute: 
            z_high = min({Lca, Lbc - term1, (A+C)/2});

          Then if (z_low <= z_high) {
              k_candidate = B + 2*z_low;
              candidate = min(candidate, k_candidate);
          }

        However, note: we do not have the condition 2*z_low<=A+C? -> but we have z_low<=z_high and z_high<= (A+C)/2 -> then 2*z_low<=A+C? 
          Since z_high<= (A+C)/2 -> then z_low<= (A+C)/2 -> then 2*z_low<=A+C? -> yes, because 2*z_low <= 2 * ( (A+C)/2 ) = A+C? 
          But if (A+C) is odd, then (A+C)/2 is floor((A+C)/2) -> then 2*z_low<=A+C? 
          Example: A+C=3 -> (A+C)/2=1 -> then z_low<=1 -> then 2*z_low<=2<=3 -> holds.

          So we don't need an extra condition.

        Therefore, code for case3:

          if ((A+B) % 2 != 0) -> skip.
          Let x_val = (A+B)/2;   // integer division: floor? but (A+B) even -> so exact.
          if (x_val > Lab) -> skip.
          Let z_low = max(0LL, (A-B)/2);   // integer: (A-B) even? -> because (A+B) even -> then (A and B same parity) -> (A-B) even -> so integer.
          Let term1 = (B-A)/2;   // integer.
          Let z_high = min({Lca, Lbc - term1, (A+C)/2});   // (A+C)/2 is integer division -> floor if odd? but we want the maximum z such that z<=(A+C)/2 -> so floor is the maximum integer.

          if (z_low <= z_high) {
              k_candidate = B + 2*z_low;
              candidate = min(candidate, k_candidate);
          }

        Finally, if candidate is still LLONG_MAX, return -1, else candidate.

        But note: we must use long long for all variables because A,B,C up to 2^31 -> so we use long long.

        Let me test with (3,0,0) for all-alpha:
          A=3, B=0, C=0.
          Case1: 
            (B+C)=0 even -> ok.
            y = (0+0)/2=0 <= Lbc -> ok.
            x_low = max(0, (0-0)/2)=0.
            term = (0-0)/2=0.
            x_high = min(Lab, Lca - 0)=min(Lab,Lca). 
            If budgets: Lab=0, Lbc=0, Lca=0 -> then x_high=0.
            then 0<=0 -> true.
            and 2*x_low=0<=3+0=3 -> true.
            candidate1 = 2*0+0=0.

        So it works.

        Edge: when (B-C)/2 is negative: 
          Example: B=1, C=3 -> then (B-C)/2 = (1-3)/2 = -1 -> then x_low = max(0,-1)=0.

        Then we require x<= Lca - (C-B)/2 = Lca - (3-1)/2 = Lca - 1.

        So if Lca>=1, then x_high = min(Lab, Lca-1) -> and then we require 0<=x_high -> which is true if Lca>=1.

        Then candidate = 2*0+3=3.

        But let me see: 
          We are in case1: all-alpha.
          We have: 
            y = (B+C)/2 = (1+3)/2=2.
            z = x + (C-B)/2 = 0 + (3-1)/2=1.
          Then:
            a_final = A - x + y - z = 3? (we don't know A) -> actually we are given A, B, C: we have B=1, C=3, and A is given? 

          Actually, we are in a specific state: we don't know A? 

          But the input gives A, B, C.

          Let A be given: say A= something.

          We require: 
            a_final = A - x + y - z = A -0+2-1 = A+1.
            and we require a_final>=0 -> which is true.

          But we also require that the state is (a_final,0,0) -> so we require b_final=0 and c_final=0.

          b_final = B - x - y + z = 1 -0 -2 +1 = 0 -> ok.
          c_final = C + x - y - z = 3+0-2-1=0 -> ok.

          So it works.

          The total bridges k = 2*x+C = 0+3=3.

          But note: k = x+y+z = 0+2+1=3.

          So candidate=3.

        Therefore, the formula holds.

        Code:

        We assume A, B, C, Lab, Lbc, Lca are nonnegative and up to 2^31.

        We use long long for all.

        Steps:

          Read A, B, C.
          Read Lab, Lbc, Lca.

          long long candidate = LLONG_MAX;

          // Case1: all-alpha
          if ((B+C) % 2 == 0) {
              long long y = (B+C)/2;
              if (y <= Lbc) {
                  long long x_low = max(0LL, (B-C)/2);
                  long long term = (C-B)/2;   // note: (C-B) = -(B-C), but we do integer division: it's the same as -(B-C)/2? 
                  // Actually: (C-B)/2 = - (B-C)/2 -> but we computed (B-C)/2 -> so term = - (B-C)/2? 
                  // But we have: z = x + (C-B)/2 = x - (B-C)/2.
                  // Then constraint: z<=Lca -> x - (B-C)/2 <= Lca -> x <= Lca + (B-C)/2.
                  // But note: (B-C)/2 might be negative -> then Lca + (B-C)/2 might be less than Lca.

                  // Actually, we can write: 
                  //   x_high = min(Lab, Lca - term);   // because term = (C-B)/2, so Lca - term = Lca - (C-B)/2.

                  long long x_high = min(Lab, Lca - term);
                  if (x_low <= x_high && 2*x_low <= A+B) {
                      long long k_candidate = 2*x_low + C;
                      if (k_candidate < candidate) {
                          candidate = k_candidate;
                      }
                  }
              }
          }

          // Case2: all-beta
          if ((A+C) % 2 == 0) {
              long long z = (A+C)/2;
              if (z <= Lca) {
                  long long x_low = max(0LL, (A-C)/2);
                  long long term = (C-A)/2;
                  long long x_high = min(Lab, Lbc - term);
                  if (x_low <= x_high && 2*x_low <= A+B) {
                      long long k_candidate = 2*x_low + C;
                      if (k_candidate < candidate) {
                          candidate = k_candidate;
                      }
                  }
              }
          }

          // Case3: all-gamma
          if ((A+B) % 2 == 0) {
              long long x_val = (A+B)/2;
              if (x_val <= Lab) {
                  long long z_low = max(0LL, (A-B)/2);
                  long long term1 = (B-A)/2;
                  long long z_high = min({Lca, Lbc - term1, (A+C)/2});
                  if (z_low <= z_high) {
                      long long k_candidate = B + 2*z_low;
                      if (k_candidate < candidate) {
                          candidate = k_candidate;
                      }
                  }
              }
          }

          if (candidate == LLONG_MAX) {
              cout << -1 << endl;
          } else {
              cout << candidate << endl;
          }

        But note: in case3, we don't check the condition 2*z_low<=A+C? -> we argued it's automatically satisfied.

        Let me test with a small example: 
          A=1, B=1, C=0 -> then we want to get all-gamma? 
          Condition: (A+B)=2 even -> ok.
          x_val = (1+1)/2=1 -> must be <= Lab -> if Lab>=1.
          z_low = max(0, (1-1)/2)=0.
          term1 = (1-1)/2=0.
          z_high = min(Lca, Lbc - 0, (1+0)/2)=min(Lca, Lbc, 0) -> 0.
          then z_low=0<=0 -> ok.
          k_candidate = B + 2*z_low = 1+0=1.

          How does it work?
            We set: 
              x = (A+B)/2=1.
              z = z_low=0.
              y = z + (B-A)/2 = 0 + (1-1)/2=0.
            Then:
              a_final = A - x + y - z = 1-1+0-0=0.
              b_final = B - x - y + z = 1-1-0+0=0.
              c_final = C + x - y - z = 0+1-0-0=1 -> so we have (0,0,1) -> all gamma.

            Bridges: k = x+y+z=1+0+0=1.

          So candidate=1.

        Therefore, it works.

        However, note: we have to be cautious with the min of three terms in case3: we use min({Lca, Lbc - term1, (A+C)/2}) -> which is valid in C++11.

        But if we don't have C++11, we can do:
          long long z_high = min(Lca, min(Lbc - term1, (A+C)/2));

        Let me compile with C++11.

        We'll write the code accordingly.

        Note: the constraints: A,B,C,Lab,Lbc,Lca can be up to 2^31 -> so we use long long.

        We assume that the input integers are within the range of long long.

        Code:

        #include <iostream>
        #include <algorithm>
        #include <climits>
        #include <cctype>
        using namespace std;

        int main() {
            long long A, B, C;
            long long Lab, Lbc, Lca;
            cin >> A >> B >> C;
            cin >> Lab >> Lbc >> Lca;

            long long candidate = LLONG_MAX;

            // Case1: all-alpha
            if ((B+C) % 2 == 0) {
                long long y = (B+C)/2;
                if (y <= Lbc) {
                    long long x_low = max(0LL, (B-C)/2);
                    long long term = (C-B)/2;   // note: (C-B) might be negative -> but integer division is fine.
                    long long x_high = min(Lab, Lca - term);
                    if (x_low <= x_high && 2*x_low <= A+B) {
                        long long k_candidate = 2*x_low + C;
                        candidate = min(candidate, k_candidate);
                    }
                }
            }

            // Case2: all-beta
            if ((A+C) % 2 == 0) {
                long long z = (A+C)/2;
                if (z <= Lca) {
                    long long x_low = max(0LL, (A-C)/2);
                    long long term = (C-A)/2;
                    long long x_high = min(Lab, Lbc - term);
                    if (x_low <= x_high && 2*x_low <= A+B) {
                        long long k_candidate = 2*x_low + C;
                        candidate = min(candidate, k_candidate);
                    }
                }
            }

            // Case3: all-gamma
            if ((A+B) % 2 == 0) {
                long long x_val = (A+B)/2;
                if (x_val <= Lab) {
                    long long z_low = max(0LL, (A-B)/2);
                    long long term1 = (B-A)/2;
                    long long z_high = min(min(Lca, Lbc - term1), (A+C)/2);
                    if (z_low <= z_high) {
                        long long k_candidate = B + 2*z_low;
                        candidate = min(candidate, k_candidate);
                    }
                }
            }

            if (candidate == LLONG_MAX) {
                cout << -1 << endl;
            } else {
                cout << candidate << endl;
            }

            return 0;
        }

        Let me test with the provided examples.

        Example1: (1,2,0) with (1,1,0) -> candidate1=2 -> outputs 2.

        Example2: (1,2,1) with (0,2,0) -> no candidate -> outputs -1.

        Example3: (2,2,0) with (1,1,1) -> candidate1=2, candidate2=2 -> outputs 2.

        Example4: (3,0,0) with (0,0,0) -> candidate1=0 -> outputs 0.

        Example5: (1,1,0) with (1,1,1) -> candidate3: 
          (A+B)=2 even -> ok.
          x_val = (1+1)/2=1 <= Lab=1 -> ok.
          z_low = max(0, (1-1)/2)=0.
          term1 = (1-1)/2=0.
          z_high = min(min(1, 1-0), (1+0)/2)=min(min(1,1),0)=min(1,0)=0.
          then candidate3 = B+2*z_low=1+0=1.

          So outputs 1.

        But note: we can also do:
          Case1: all-alpha: 
            (B+C)=1+0=1 -> odd -> skip.
          Case2: all-beta:
            (A+C)=1+0=1 -> odd -> skip.
          Case3: candidate=1.

        So it works.

        However, note: we might have multiple candidates and we take the minimum.

        We'll submit this.

        But note: the problem constraints: A+B+C>0 -> so we don't have to worry about all zeros initially.

        We assume the input is as described.

        Let me run the example: (0,0,1) -> already all gamma -> then candidate3: 
          (A+B)=0+0=0 even -> ok.
          x_val = (0+0)/2=0<=Lab -> ok.
          z_low = max(0, (0-0)/2)=0.
          term1 = (0-0)/2=0.
          z_high = min(min(Lca, Lbc-0), (0+1)/2)=min(min(Lca,Lbc),0) -> 0.
          candidate3 = B+2*z_low=0+0=0.

        So outputs 0.

        It works.

        We'll write the code accordingly.

        Note: In C++, negative mod: 
          For example: (B-C) might be negative -> then (B-C)/2: in C++ for integers, it truncates toward 0? 
          But note: we require (B+C) even -> then (B-C) is even -> so (B-C)/2 is an integer.

          Example: B=1, C=3 -> (B-C)=-2 -> (-2)/2 = -1 -> then x_low = max(0,-1)=0 -> correct.

          Similarly, (C-B)=2 -> 2/2=1 -> then term=1.

          Then x_high = min(Lab, Lca-1).

        So it works.

        We'll submit.

        However, note: the problem says that the budgets are at most 2^31 -> so we use long long.

        We use min and max with long long.

        We include the necessary headers.

        Final code:
