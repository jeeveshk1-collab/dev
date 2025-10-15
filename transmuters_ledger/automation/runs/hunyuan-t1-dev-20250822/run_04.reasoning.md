 We are going to model the problem as follows:

 We have three types: A (alpha), B (beta), C (gamma).
 We can perform three operations:
   Operation AB: bridge alpha and beta -> consumes one alpha and one beta, produces one gamma. So: (A, B, C) -> (A-1, B-1, C+1)
   Operation BC: bridge beta and gamma -> (A, B, C) -> (A+1, B-1, C-1)
   Operation CA: bridge gamma and alpha -> (A, B, C) -> (A-1, B+1, C-1)

 However, note that the problem states that we must end with a uniform rack (all shards of one kind).

 Let the final state be (X, 0, 0) for all alpha, or (0, X, 0) for all beta, or (0, 0, X) for all gamma.

 We are allowed at most L_ab AB operations, L_bc BC operations, and L_ca CA operations.

 Note: Each operation reduces the total number of shards by 1.

 Therefore, if we start with total T = A+B+C, and we end with X, then we have performed T - X operations.

 We want to minimize the number of bridges? Actually, we are required to compute the minimum number of bridges to reach a uniform rack.

 But note: we are allowed to choose which uniform rack we end with (any of the three). And we want the minimum number of bridges over the three possibilities? 
 However, note: the problem says "if so, compute the minimum number of bridges needed". So we are to find the minimum number of bridges among the three that is achievable? 
 But note: we might not be able to achieve all three. Also, we are minimizing the total bridges? Actually, we are required to use the minimum number of bridges to get to a uniform rack.

 However, observe: the problem does not require to choose the final type arbitrarily. We can choose the final type arbitrarily as long as we end uniform.

 So we have three candidate goals: 
   Goal 1: (X, 0, 0) for some X>=1.
   Goal 2: (0, X, 0) for some X>=1.
   Goal 3: (0, 0, X) for some X>=1.

 How do we relate the operations to the counts?

 Let:
   x = number of AB operations (alpha-beta)
   y = number of BC operations (beta-gamma)
   z = number of CA operations (gamma-alpha)

 Then we have:
   A_final = A - x - z + y   [because AB consumes A, CA consumes A, BC produces A]
   B_final = B - x - y + z   [AB consumes B, BC consumes B, CA produces B]
   C_final = C + x - y - z   [AB produces C, BC consumes C, CA consumes C]

 For Goal 1: (X,0,0)
   We require:
      A - x - z + y = X
      B - x - y + z = 0
      C + x - y - z = 0

   And we also have the constraints: x<=L_ab, y<=L_bc, z<=L_ca.

   Also, note that the total operations: x+y+z = T - X = (A+B+C) - X.

   We can solve the system:

      B - x - y + z = 0   ... (1)
      C + x - y - z = 0   ... (2)

   Adding (1) and (2): B + C = 2*(x - z)   => x - z = (B+C)/2.

   Also, from (1): z = x + y - B.

   Then: x - (x+y-B) = (B+C)/2  => -y+B = (B+C)/2  => y = B - (B+C)/2 = (B-C)/2.

   Similarly, we can express x and z in terms of known quantities.

   Alternatively, we can write:

      From (1): z = x + y - B.
      Plug into (2): C + x - y - (x+y-B) = 0 -> C + x - y - x - y + B = 0 -> C + B - 2y = 0 -> y = (B+C)/2.

   Then from (1): z = x + (B+C)/2 - B = x + (C-B)/2.

   Now, from the first equation: A - x - z + y = X.
      => A - x - [x + (C-B)/2] + (B+C)/2 = X
      => A - 2x - (C-B)/2 + (B+C)/2 = X
      => A - 2x + ( -C+B + B+C )/2 = X
      => A - 2x + (2B)/2 = X
      => A - 2x + B = X
      => X = A+B - 2x.

   But we also know that the total operations: x+y+z = x + (B+C)/2 + (x + (C-B)/2) = 2x + (B+C+C-B)/2 = 2x + (2C)/2 = 2x+C.

   And total operations = T - X = (A+B+C) - (A+B-2x) = C+2x.

   So consistent: 2x+C = C+2x.

   Therefore, for Goal 1 to be achievable, we require:
      (i) (B+C) must be even (so that y = (B+C)/2 is integer).
      (ii) (C-B) must be even? Actually, we have y = (B+C)/2 and then z = x + (C-B)/2. So (C-B) must be even? 
           But note: if (B+C) is even then (C-B) = (B+C) - 2B is even? Actually, (B+C) even => (C-B) = (B+C) - 2B is even? 
           Because 2B is even, so (B+C) even implies (C-B) even? 
           However, note: (C-B) = (C+B) - 2B -> so if (B+C) is even then (C-B) is even? Yes, because 2B is even.

      So we require (B+C) even.

      Then we have:
          y = (B+C)/2
          z = x + (C-B)/2   [which is an integer because (C-B) is even]

      Now, we also have the constraints:
          x >= 0, y>=0, z>=0, and x<=L_ab, y<=L_bc, z<=L_ca.

      And we have the equation for A_final: X = A+B-2x, which must be nonnegative? Actually, we require at least one shard so X>=1? 
      But note: the problem says "uniform rack", meaning at least one shard. So we require X>=1.

      However, note: we are free to choose x? Actually, we have one free variable: x.

      But note: we have expressed everything in terms of x. However, we have constraints on x:

          y = (B+C)/2 must be <= L_bc.
          z = x + (C-B)/2 must be between 0 and L_ca.

          Also, x must be at least max(0, -(C-B)/2) and at most ...? 

          And we require X = A+B-2x >= 1.

      But note: we are not forced to a particular x. We can choose x as long as the constraints hold and then we get a valid state.

      However, we are not required to compute the state, only to check if there exists an x such that:
          x >= max(0, ceil(-(C-B)/2))? Actually, since integers: x >= max(0, (B-C)/2) [because (C-B)/2 might be negative]?
          Actually: z = x + (C-B)/2 >= 0  => x >= (B-C)/2   [if (C-B)/2 is negative then we require x >= positive number?]

          Let d = (C-B)/2. Then z = x + d >=0 => x >= -d = (B-C)/2.

          But note: (B-C)/2 might be negative? Then x>= negative number -> always true? 

          So: x >= max(0, (B-C)/2) ? Actually, we require x>=0 and x>= (B-C)/2? So x>= max(0, (B-C)/2).

          And also: z = x + (C-B)/2 <= L_ca => x <= L_ca - (C-B)/2 = L_ca + (B-C)/2.

          And we have y = (B+C)/2 <= L_bc.

          And x <= L_ab.

          And we require X = A+B-2x >= 1 -> x <= (A+B-1)/2.

      So we need an integer x in the interval:
          L_x = [ max(0, (B-C)/2), min(L_ab, L_ca + (B-C)/2, (A+B-1)/2) ]

      But note: (B-C)/2 must be an integer? Actually, we already have (B+C) even, so (B-C) is even? 
          Because: (B+C) mod 2 = (B-C) mod 2? Actually, (B+C) mod2 = (B mod2 + C mod2) mod2, and (B-C) mod2 = (B mod2 - C mod2) mod2 = (B mod2 + C mod2) mod2? 
          Since -1 mod2 = 1 mod2? Actually, subtraction mod2 is the same as addition. So (B-C) mod2 = (B+C) mod2. Therefore, (B-C) is even.

      So we can write:

          Let y0 = (B+C)/2;
          Let d = (C-B)/2;   // then z = x + d, and we require x >= -d and x <= L_ca - d.

          But note: -d = (B-C)/2, so x >= (B-C)/2? Actually, we require x>= -d = (B-C)/2? 
          But (B-C)/2 might be negative? Then we take max(0, (B-C)/2) as the lower bound? Actually, we require x>=0 and x>= (B-C)/2? 
          So the lower bound is max(0, (B-C)/2). However, note: (B-C)/2 might be negative? Then we take 0.

          Alternatively, we can set:
             low_x = max(0, (B-C+1)/2? ...) -> no, because (B-C)/2 is integer. So we can use integer arithmetic.

          Actually, we can write: 
             low_x = max(0, (B-C)/2);   // but if (B-C) is negative, then (B-C)/2 is negative -> then low_x=0.

          But wait: if (B-C) is negative, then (B-C)/2 is negative -> then we require x>=0? which is already the case.

          So: 
             x_min = max(0, (B-C)/2);   // but note: (B-C)/2 might be fractional? -> no, because (B-C) is even.

          Similarly, 
             x_max = min( L_ab, L_ca - (C-B)/2, (A+B-1)/2 ); 
          But note: (C-B)/2 = - (B-C)/2, so L_ca - (C-B)/2 = L_ca + (B-C)/2.

          However, we must be cautious: integer division? Since (B-C) is even, (B-C)/2 is integer.

      Therefore, if there exists an integer x in [x_min, x_max] then Goal 1 is achievable.

      And the total number of bridges for Goal 1 is: x+y+z = x + y0 + (x + d) = 2*x + y0 + d = 2*x + (B+C)/2 + (C-B)/2 = 2*x + (B+C+C-B)/2 = 2*x + (2C)/2 = 2*x + C.

      Alternatively, we know total operations = T - X = (A+B+C) - (A+B-2x) = C+2x.

      So the number of bridges is C+2x.

      We want the minimum number of bridges? Then we would choose the smallest x in the interval? 
          Because bridges = C+2x, which is linear in x -> so we take the smallest x: x_min.

      Then bridges for Goal1 = C + 2*x_min.

      But note: we are not forced to choose the minimal x? Actually, we are minimizing the total bridges. So we choose the minimal x that satisfies the constraints.

      However, note: we are considering Goal1. We have to check all three goals and then take the minimum bridges over the goals that are achievable.

 Similarly, we can derive for Goal2: (0, X, 0)

   Equations:
      A - x - z + y = 0
      B - x - y + z = X
      C + x - y - z = 0

   From the first and third:
        A - x - z + y = 0   ... (1)
        C + x - y - z = 0   ... (3)

   Adding (1) and (3): A+C = 2*( -x + y - z + ...) -> actually, let's solve:

        (1): y = x + z - A
        Plug into (3): C + x - (x+z-A) - z = 0 -> C + x - x - z + A - z = 0 -> A+C - 2z = 0 -> z = (A+C)/2.

        Then y = x + (A+C)/2 - A = x + (C-A)/2.

        Then from the first equation: A - x - (A+C)/2 + (x + (C-A)/2) = 0 -> 
            A - x - (A+C)/2 + x + (C-A)/2 = 0 -> 
            A - (A+C)/2 + (C-A)/2 = 0 -> 
            (2A - A - C + C - A)/2 = 0 -> 0=0.

        Now, the second equation: B - x - y + z = X -> 
            B - x - [x + (C-A)/2] + (A+C)/2 = X
            -> B - 2x - (C-A)/2 + (A+C)/2 = X
            -> B - 2x + ( -C+A + A+C )/2 = X
            -> B - 2x + (2A)/2 = X
            -> B - 2x + A = X -> X = A+B-2x.

        Total operations: x+y+z = x + [x+(C-A)/2] + (A+C)/2 = 2x + (C-A+A+C)/2 = 2x + (2C)/2 = 2x+C.

        But also: T - X = (A+B+C) - (A+B-2x) = C+2x -> same.

        Conditions:
          (i) (A+C) must be even -> so that z is integer.
          (ii) Then we have:
                z = (A+C)/2 <= L_ca
                y = x + (C-A)/2 -> so x >= (A-C)/2   [because y>=0 -> x>= (A-C)/2? Actually: y = x + (C-A)/2 >=0 -> x>= (A-C)/2? 
                     But note: (C-A)/2 = - (A-C)/2, so y = x - (A-C)/2 >=0 -> x>= (A-C)/2.

          And x>=0 -> so x>= max(0, (A-C)/2).

          Also, z = (A+C)/2 <= L_ca -> already checked.

          And y = x + (C-A)/2 <= L_bc -> x <= L_bc - (C-A)/2 = L_bc + (A-C)/2.

          And x<=L_ab.

          And X = A+B-2x>=1 -> x<= (A+B-1)/2.

        Then we require an integer x in:
            x_min = max(0, (A-C)/2)
            x_max = min( L_ab, L_bc + (A-C)/2, (A+B-1)/2 )

        And the total bridges = 2*x + C? Actually, total operations = 2*x + C? 
            But note: we have total operations = 2*x + C? 
            Actually, we have: total operations = x+y+z = 2*x + C? 
            But wait: we computed above: 2*x + C? 
            However, note: in Goal2, we have the same expression? 

        Alternatively, we know: bridges = T - X = (A+B+C) - (A+B-2x) = C+2x.

        So bridges = C+2*x.

        Then we take the minimal x: x_min -> bridges = C + 2*x_min.

 For Goal3: (0,0,X)

   Equations:
      A - x - z + y = 0
      B - x - y + z = 0
      C + x - y - z = X

   From the first two:
        (1): A - x - z + y = 0
        (2): B - x - y + z = 0

        Add (1) and (2): A+B = 2*( -x + ...) -> 
        Actually: (1)+(2): A+B = 2*(-x) + (y - z) + (-y+z) -> no, let's do:

        (1): y = x + z - A
        (2): B - x - (x+z-A) + z = 0 -> B - x - x - z + A + z = 0 -> A+B - 2x = 0 -> x = (A+B)/2.

        Then y = (A+B)/2 + z - A = z + (B-A)/2.

        Then from the third: C + x - y - z = X -> 
            C + (A+B)/2 - [z + (B-A)/2] - z = X
            -> C + (A+B)/2 - z - (B-A)/2 - z = X
            -> C + (A+B - B + A)/2 - 2z = X
            -> C + (2A)/2 - 2z = X
            -> C + A - 2z = X -> X = A+C-2z.

        Total operations: x+y+z = (A+B)/2 + [z+(B-A)/2] + z = (A+B)/2 + (B-A)/2 + 2z = (A+B+B-A)/2 + 2z = (2B)/2 + 2z = B+2z.

        Also: T - X = (A+B+C) - (A+C-2z) = B+2z -> same.

        Conditions:
          (i) (A+B) must be even -> so x is integer.
          (ii) Then we have:
                x = (A+B)/2 <= L_ab
                y = z + (B-A)/2 -> so z >= (A-B)/2   [because y>=0 -> z>= (A-B)/2? 
                     Actually: y = z + (B-A)/2 = z - (A-B)/2 >=0 -> z>= (A-B)/2.

          And z>=0 -> so z>= max(0, (A-B)/2).

          Also, y = z + (B-A)/2 <= L_bc -> z <= L_bc - (B-A)/2 = L_bc + (A-B)/2.

          And z<=L_ca.

          And X = A+C-2z>=1 -> z<= (A+C-1)/2.

        Then we require an integer z in:
            z_min = max(0, (A-B)/2)
            z_max = min( L_ca, L_bc + (A-B)/2, (A+C-1)/2 )

        And the total bridges = B+2*z.

        Then we take the minimal z: z_min -> bridges = B + 2*z_min.

 Therefore, we can check for each goal:

   Goal1: (X,0,0) is achievable if:
        (a) (B+C) is even.
        (b) y0 = (B+C)/2 <= L_bc.
        (c) There exists an integer x in [max(0, (B-C)/2), min(L_ab, L_ca + (B-C)/2, (A+B-1)/2)].

        Then the number of bridges for this goal is: C + 2 * (max(0, (B-C)/2))? 
            But note: we can choose any x in the interval. We want the minimal bridges -> so we choose the minimal x: x0 = max(0, (B-C)/2).
            Then bridges = C + 2*x0.

        However, wait: what if the interval is empty? Then we skip.

   Similarly for Goal2 and Goal3.

 Then we take the minimum bridges over the three goals that are achievable.

 But note: it is possible that multiple goals are achievable? Then we take the minimal bridges.

 However, what if none is achievable? Then output -1.

 But note: the problem says "compute the minimum number of bridges needed", meaning the minimum over the achievable goals.

 However, let's test with the example: 
      Input: "1 2 0" and "1 1 0"

      Goal1: (X,0,0)
          Condition (a): (B+C)=2+0=2 -> even -> ok.
          Condition (b): y0 = (2+0)/2 = 1 <= L_bc=1 -> ok.
          Condition (c): 
               x_min = max(0, (B-C)/2) = max(0, (2-0)/2)=max(0,1)=1.
               x_max = min( L_ab=1, L_ca + (B-C)/2 = 0+1=1, (A+B-1)/2 = (1+2-1)/2= (2)/2=1 ) -> so x_min=1, x_max=1 -> exists.

          Then bridges = C + 2*x_min = 0 + 2*1 = 2.

      Goal2: (0,X,0)
          Condition (a): (A+C)=1+0=1 -> odd -> skip.

      Goal3: (0,0,X)
          Condition (a): (A+B)=1+2=3 -> odd -> skip.

      So we get 2.

      Another example: "1 2 1" and "0 2 0"

      Goal1: (X,0,0)
          (a) (B+C)=2+1=3 -> odd -> skip.

      Goal2: (0,X,0)
          (a) (A+C)=1+1=2 -> even -> ok.
          (b) z0 = (A+C)/2 = 1 -> but L_ca=0 -> condition fails? Actually, condition (b) for Goal2: we require z0<=L_ca -> 1<=0 -> false -> skip.

      Goal3: (0,0,X)
          (a) (A+B)=1+2=3 -> odd -> skip.

      So output -1.

 However, note: in Goal2 for the second example, we have:
        Condition (b): z0 = (A+C)/2 = (1+1)/2=1 -> must be <= L_ca -> but L_ca=0 -> fails.

      So we skip.

 Therefore, we can code accordingly.

 But note: the expressions for the bounds must be computed with integer arithmetic and we must be cautious about negative numbers.

 However, note: the constraints say that A,B,C,L_ab,L_bc,L_ca are nonnegative and up to 2^31.

 We have to avoid overflow? But note: we are doing additions and subtractions that might be large? But we are using integers and the constraints are 2^31, so we have to use 64-bit? 
      Actually, the problem says up to 2^31 -> so we can use long long (which is 64-bit) to avoid overflow.

 Steps:

   Read A, B, C and Lab, Lbc, Lca.

   We consider three goals.

   For each goal, we check:

      Goal1: (X,0,0)
          if (B+C) % 2 != 0 -> skip.
          y0 = (B+C)/2;
          if (y0 > Lbc) -> skip.

          Let d1 = (B-C)/2;   // this is an integer because (B+C) even => (B-C) even.
          x_min = max(0LL, d1);   // d1 might be negative -> then we take 0.
          // But note: d1 = (B-C)/2 -> if (B-C) is negative then d1 is negative -> then x_min=0.

          Let term1 = L_ab;
          Let term2 = Lca + d1;   // because L_ca - (C-B)/2 = L_ca + (B-C)/2 = L_ca + d1? 
                Actually: (C-B)/2 = -d1 -> so L_ca - (C-B)/2 = L_ca + d1.

          Let term3 = (A+B-1)/2;   // note: we require X>=1 -> A+B-2x>=1 -> x<=(A+B-1)/2.

          But note: (A+B-1)/2 might not be integer? We are doing integer division: we want the floor? 
                Actually, we require x <= (A+B-1)/2. Since x is integer, we can use floor division? 
                But note: (A+B-1) might be odd -> then (A+B-1)/2 is integer division (truncated). 
                However, we are in integers: we can compute as (A+B-1)/2 using integer arithmetic.

          Then x_max = min({term1, term2, term3});

          If x_min <= x_max, then Goal1 is achievable with bridges = C + 2*x_min.

      Similarly for Goal2: (0,X,0)
          if (A+C) % 2 != 0 -> skip.
          z0 = (A+C)/2;
          if (z0 > Lca) -> skip.

          Let d2 = (C-A)/2;   // then y = x + d2 -> so we require x>= -d2 = (A-C)/2 -> so x_min = max(0, (A-C)/2) = max(0, -d2) = max(0, (A-C)/2) [but note: (A-C)/2 = -d2]

          Actually: we have y = x + (C-A)/2 = x - (A-C)/2 -> so we require x>= (A-C)/2? 
          But note: (A-C)/2 might be negative -> then we take 0.

          Alternatively, we can write: 
             x_min = max(0LL, (A-C)/2);   // but (A-C)/2 is integer? because (A+C) even => (A-C) even.

          Then:
             term1 = L_ab;
             term2 = Lbc + (A-C)/2;   // because constraint: y<=L_bc -> x + (C-A)/2 <= L_bc -> x <= L_bc - (C-A)/2 = L_bc + (A-C)/2.
             term3 = (A+B-1)/2;        // because X = A+B-2x>=1 -> x<=(A+B-1)/2.

          Then x_max = min({term1, term2, term3});

          If x_min<=x_max, then bridges = C + 2*x_min? 
                But wait: total bridges = C+2*x? -> yes, as derived.

      Goal3: (0,0,X)
          if (A+B) % 2 != 0 -> skip.
          x0 = (A+B)/2;
          if (x0 > Lab) -> skip.

          Let d3 = (B-A)/2;   // then y = z + d3 -> so we require z>= -d3 = (A-B)/2 -> so z_min = max(0, (A-B)/2).

          Then:
             term1 = L_ca;
             term2 = Lbc + (A-B)/2;   // because y = z + (B-A)/2 = z - (A-B)/2 <= L_bc -> z <= L_bc + (A-B)/2.
             term3 = (A+C-1)/2;        // because X = A+C-2z>=1 -> z<=(A+C-1)/2.

          Then z_max = min({term1, term2, term3});

          If z_min<=z_max, then bridges = B + 2*z_min.

   Then we take the minimum bridges over the goals that are achievable.

   If none is achievable, output -1.

 However, note: we are computing the minimal bridges for each goal by taking the minimal x (or z) that satisfies the constraints? 
      Why minimal? Because the total bridges is linear and increasing in x (or z). So minimal x gives minimal bridges.

   Example: Goal1: bridges = C+2*x -> so we take the smallest x.

   But note: what if we take a larger x? then bridges increases -> so we want the smallest x.

 Implementation:

   We'll initialize ans = a very large number (like 1LL<<62).

   For Goal1: if conditions hold and x_min<=x_max, then candidate = C + 2*x_min -> update ans = min(ans, candidate).

   Similarly for Goal2: candidate = C + 2*x_min -> update.

   For Goal3: candidate = B + 2*z_min -> update.

   Then if ans remains the very large number, output -1, else output ans.

 But note: what if the minimal bridges for one goal is negative? 
      However, bridges must be nonnegative. 
      For Goal1: candidate = C + 2*x_min -> C>=0, x_min>=0 -> nonnegative.

      Similarly for others.

 Let's test with the examples.

 Example1: (1,2,0) and (1,1,0) -> Goal1: candidate = 0 + 2*1 = 2 -> ans=2.

 Example2: (1,2,1) and (0,2,0) -> no goal -> output -1.

 Another test: (2,2,0) and (1,1,0) -> can we make uniform?

   Possibilities: 
        Goal1: (X,0,0)
            (B+C)=2+0=2 even -> ok.
            y0 = (2+0)/2=1 <= Lbc=1 -> ok.
            d1 = (2-0)/2=1 -> x_min = max(0,1)=1.
            term1 = Lab=1 -> ok.
            term2 = Lca + d1 = 0+1=1 -> ok.
            term3 = (A+B-1)/2 = (2+2-1)/2 = 3/2 = 1 (in integer division) -> so x_min=1<=1 -> candidate = 0+2*1=2.

        Goal2: (0,X,0)
            (A+C)=2+0=2 even -> ok.
            z0 = (2+0)/2=1 -> but Lca=0 -> skip.

        Goal3: (0,0,X)
            (A+B)=2+2=4 even -> ok.
            x0 = (2+2)/2=2 -> but Lab=1 -> skip.

        So candidate=2.

        But let's simulate: 
            Start: (2,2,0)
            We can do:
                AB: (1,1,1) -> then we have two choices: 
                    BC: (2,0,0) -> uniform alpha -> 2 bridges -> matches.

        So 2 is correct.

 However, note: we could also do:
        BC: not possible initially because we have no gamma? 
        CA: not possible initially because we have no gamma.

        So only AB first -> then we have (1,1,1). Then we can do AB again? 
            AB: (0,0,2) -> uniform gamma -> that would be 2 bridges as well.

        But wait: we did two AB operations? 
            Operation1: AB -> (1,1,1)
            Operation2: AB -> (0,0,2) -> that's two AB operations.

        But our constraints: Lab=1 -> we can only do one AB? -> so that sequence is not allowed.

        Therefore, the only sequence is AB then BC: 
            AB: (1,1,1) -> then BC: (2,0,0) -> which uses one AB and one BC -> within constraints.

        So the minimal bridges is 2.

        How does our Goal1 account for that? 
            In Goal1: we set x = number of AB = 1, then y = (B+C)/2 = (2+0)/2=1 -> but wait, we computed y0=1? 
            Actually, in Goal1 we have y = (B+C)/2 = 1 -> that is the total BC operations? 
            But in the sequence we did one BC -> so that matches.

            Then z = x + (C-B)/2 = 1 + (0-2)/2 = 1 + (-1) = 0 -> so CA=0.

            Then state: 
                A_final = A - x - z + y = 2 - 1 - 0 + 1 = 2 -> but we ended with 2? 
                Actually, we ended with (2,0,0) -> so A_final=2 -> matches.

            And bridges = C+2*x = 0+2*1=2.

        So it matches.

        But note: we could also have considered Goal3? 
            Goal3: (0,0,X) -> we skipped because (A+B)=4 even -> but then x0 = (A+B)/2=2 -> which is > Lab=1 -> skip.

        So we don't consider Goal3.

        However, note: the sequence that ends at gamma: 
            Operation1: AB -> (1,1,1)
            Operation2: AB -> (0,0,2) -> but we did two AB -> which exceeds Lab=1 -> not allowed.

        So we cannot do that.

        Therefore, our solution is consistent.

 Edge: when (B-C)/2 is negative? 
        Example: A=1, B=0, C=2 -> Goal1: (X,0,0)
            (B+C)=0+2=2 even -> ok.
            y0 = (0+2)/2=1 -> but Lbc? we don't know Lbc -> but if Lbc>=1 then:
            d1 = (0-2)/2 = -1 -> so x_min = max(0,-1)=0.
            Then we require:
                x=0: 
                y = (B+C)/2 = 1 -> must be <= Lbc -> so if Lbc>=1 -> ok.
                z = x + (C-B)/2 = 0 + (2-0)/2=1 -> must be <= Lca -> so if Lca>=1 -> ok.
                And X = A+B-2x = 1+0-0=1 -> nonnegative -> ok.

            Then bridges = C+2*x = 2+0=2.

            How? 
                Start: (1,0,2)
                We can do:
                    CA: bridge gamma and alpha -> (0,1,1) -> then BC: bridge beta and gamma -> (1,0,0) -> two bridges.

            So that works.

        But note: we could also do:
                BC: not possible initially because we have no beta? 
                So only CA first: (0,1,1) -> then BC: (1,0,0).

            So that's two bridges.

        Therefore, our formula for bridges = 2 + 2*0 = 2 -> correct.

 Code:

   We'll use long long for all variables.

   Steps:

      ll A, B, C;
      ll Lab, Lbc, Lca;

      vector<ll> candidates;

      // Goal1: (X,0,0)
      if ((B+C) % 2 == 0) {
          ll y0 = (B+C)/2;
          if (y0 <= Lbc) {
              ll d1 = (B-C)/2;   // integer because (B+C) even -> (B-C) even.
              ll x_min = max(0LL, d1);
              ll term1 = Lab;
              ll term2 = Lca + d1;   // because L_ca - (C-B)/2 = L_ca + (B-C)/2 = L_ca + d1.
              ll term3 = (A+B-1)/2;   // integer division: floor((A+B-1)/2) -> but note: if (A+B-1) is negative? but A,B>=0 -> nonnegative.

              if (x_min <= term1 && x_min <= term2 && x_min <= term3) {
                  // Actually, we need x_min <= min(term1, term2, term3)
                  ll x_max = min({term1, term2, term3});
                  if (x_min <= x_max) {
                      ll bridges = C + 2*x_min;
                      candidates.push_back(bridges);
                  }
              }
          }
      }

      // Goal2: (0,X,0)
      if ((A+C) % 2 == 0) {
          ll z0 = (A+C)/2;
          if (z0 <= Lca) {
              ll d2 = (C-A)/2;   // integer
              // We require x >= (A-C)/2 -> which is -d2 -> so x_min = max(0, (A-C)/2) = max(0, -d2)
              ll x_min = max(0LL, (A-C)/2);   // (A-C)/2 is integer because (A+C) even -> (A-C) even.

              ll term1 = Lab;
              ll term2 = Lbc + (A-C)/2;   // because constraint: x <= L_bc + (A-C)/2
              ll term3 = (A+B-1)/2;        // because X>=1 -> x<=(A+B-1)/2

              ll x_max = min({term1, term2, term3});
              if (x_min <= x_max) {
                  ll bridges = C + 2*x_min;
                  candidates.push_back(bridges);
              }
          }
      }

      // Goal3: (0,0,X)
      if ((A+B) % 2 == 0) {
          ll x0 = (A+B)/2;
          if (x0 <= Lab) {
              ll d3 = (B-A)/2;   // integer
              // We require z >= (A-B)/2 -> which is -d3 -> so z_min = max(0, (A-B)/2) = max(0, -d3)
              ll z_min = max(0LL, (A-B)/2);

              ll term1 = Lca;
              ll term2 = Lbc + (A-B)/2;   // because constraint: z <= L_bc + (A-B)/2
              ll term3 = (A+C-1)/2;        // because X>=1 -> z<=(A+C-1)/2

              ll z_max = min({term1, term2, term3});
              if (z_min <= z_max) {
                  ll bridges = B + 2*z_min;
                  candidates.push_back(bridges);
              }
          }
      }

      if (candidates.empty()) {
          cout << -1 << endl;
      } else {
          ll ans = *min_element(candidates.begin(), candidates.end());
          cout << ans << endl;
      }

 However, note: the above for Goal2: we have bridges = C + 2*x_min -> but is that always the minimal bridges for Goal2? 
        Yes, because bridges = C+2*x -> and we take the minimal x.

 But wait: in Goal2, we have total bridges = C+2*x -> but note: the derivation: total operations = 2*x + C -> so yes.

 But let me test Goal2 with an example:

        Start: (2,2,0) -> Goal2: (0,X,0) -> we skip because (A+C)=2+0=2 even -> but then z0 = (2+0)/2=1 -> if Lca>=1 then:

        Then: 
            d2 = (0-2)/2 = -1.
            x_min = max(0, (2-0)/2) = max(0,1)=1.

            term1 = Lab (if Lab>=1) -> say Lab=1 -> ok.
            term2 = Lbc + (2-0)/2 = Lbc+1 -> if Lbc>=0 then ok.
            term3 = (2+2-1)/2 = 3/2=1 -> so x_min=1<=1 -> candidate = 0+2*1=2.

        How does it work?
            We do x=1 (AB operation) and then we have:
                y = x + d2 = 1 + (-1)=0 -> so no BC.
                z = ? -> actually, we don't use z in the state? 
            But note: the state after:
                A_final = A - x - z + y -> but we don't have z? 
            Actually, we have: 
                z = (A+C)/2 = 1 -> so we must have done one CA? -> but wait, we set z0 = (A+C)/2 = 1 -> but that was for the initial condition? 

            Actually, in Goal2 we have:
                z = (A+C)/2 = 1 -> so we do one CA operation.

            Then total operations: x+y+z = 1+0+1=2 -> bridges=2.

            The state: 
                A_final = 2 - 1 - 1 + 0 = 0.
                B_final = 2 - 1 - 0 + 1 = 2 -> wait, that doesn't look like (0,X,0) -> we have (0,2,0) -> which is uniform beta -> that's Goal2? 
                Actually, Goal2 is (0,X,0) -> so that's uniform beta -> so it is.

            How did we get (0,2,0)? 
                Start: (2,2,0)
                Operation1: AB -> (1,1,1)
                Operation2: CA -> (0,2,0) -> that's two bridges.

            So that works.

        Therefore, the formula for Goal2: bridges = C+2*x_min = 0+2*1=2 -> correct.

        But note: we could also have done:
                Operation1: CA -> (1,3, -1) -> wait, that's not allowed? 
                Actually, we cannot do CA initially because we have no gamma? 

            So the sequence must be: AB then CA.

        So the minimal bridges is 2.

        However, note: we have two operations: AB and CA -> which uses Lab=1 and Lca=1 -> within constraints.

        So our solution for Goal2 is correct.

 One more: Goal3: (0,0,X) -> example: (2,2,0) -> 
        Condition: (A+B)=4 even -> ok.
        x0 = (2+2)/2=2 -> if Lab>=2 -> then:
            d3 = (2-2)/2=0.
            z_min = max(0, (2-2)/2)=0.
            term1 = Lca (if Lca>=0 -> ok)
            term2 = Lbc + (2-2)/2 = Lbc+0 -> ok.
            term3 = (2+0-1)/2 = (1)/2=0 -> so z_min=0<=0 -> candidate = B + 2*z_min = 2+0=2.

        Then we do z=0 -> no CA? 
            Then y = z + d3 = 0+0=0 -> no BC? 
            Then state: 
                A_final = 2 - 2 - 0 + 0 = 0.
                B_final = 2 - 2 - 0 + 0 = 0.
                C_final = 0 + 2 - 0 - 0 = 2 -> (0,0,2) -> uniform gamma.

            How? 
                We do two AB operations: 
                    First: (1,1,1)
                    Second: (0,0,2) -> but wait, the second AB: 
                         AB: alpha and beta -> but we have (1,1,1): 
                         After AB: (0,0,2) -> that's two AB operations.

            But we require Lab>=2 -> so if Lab=2, then it's allowed.

            Then bridges = 2.

            Our formula: candidate = 2 -> correct.

        But note: we did two AB operations -> which is x=2 -> but in Goal3 we didn't use x? 
            Actually, in Goal3 we set x0 = (A+B)/2 = 2 -> which is the total AB operations? 
            But then we have y and z? 
            We computed: 
                x = (A+B)/2 = 2 -> that's the AB operations? 
                Then y = z + (B-A)/2 = 0 + (2-2)/2=0 -> so no BC.
                Then z=0 -> no CA.

            So total operations: x+y+z=2 -> bridges=2.

            And the formula: bridges = B + 2*z_min = 2+0=2 -> but wait, why is it B? 
            Actually, we derived: total bridges = B+2*z -> and z=0 -> so 2.

        So it matches.

 Therefore, we code accordingly.

 However, note: the expressions for the bounds in Goal2 and Goal3: we must be cautious about the integer division and the signs.

 But note: we are using (A-C)/2 and (A-B)/2: these are integers because the conditions (A+C even and A+B even) hold.

 Let me test with negative d2: 
        Goal2: d2 = (C-A)/2 -> if C-A is negative then d2 is negative -> then x_min = max(0, (A-C)/2) = max(0, -d2) -> which is positive if d2<0.

        Example: A=3, C=1 -> then d2 = (1-3)/2 = -1 -> then x_min = max(0, (3-1)/2)=max(0,1)=1.

        Then we require: 
            z0 = (3+1)/2=2 -> must be <= Lca -> if Lca>=2 -> ok.

        Then candidate = C + 2*x_min = 1+2*1=3.

        How? 
            We do x=1 (AB) and z= (A+C)/2=2 -> so two CA? 
            Then state: 
                A_final = 3 - 1 - z + y -> but we don't have y? 
            Actually, we have: 
                y = x + d2 = 1 + (-1)=0.

            Then:
                A_final = 3 - 1 - 2 + 0 = 0.
                B_final = 2? -> we don't have B? 
            Actually, we didn't specify B -> let B be given: say B=2.

            Then: 
                Start: (3,2,1)
                Operation1: AB -> (2,1,2)
                Operation2: CA -> (1,2,1) -> then Operation3: CA -> (0,3,0) -> but that's three operations? 

            Alternatively, we have two CA operations: 
                Operation1: AB -> (2,1,2)
                Operation2: CA -> (1,2,1)
                Operation3: CA -> (0,3,0) -> three operations -> bridges=3 -> matches candidate=3.

            But wait: we have two CA operations -> that's z=2 -> and one AB -> x=1 -> total operations=3.

            And the state: (0,3,0) -> uniform beta -> Goal2.

            So that works.

        Therefore, the formula holds.

 Code:

   We'll write the code accordingly.

   Note: We must use long long for all variables because numbers can be up to 2^31 and we do additions that might be up to 2^32.

   Let me test with large numbers? 

   Example: A = 2^31, B=2^31, C=2^31 -> then total T = 3*(2^31) -> which is about 2^33 -> we are storing in long long (64-bit) -> safe.

   We do: 
        Goal1: (B+C)=2^31+2^31=2^32 -> even -> then y0 = 2^31 -> which must be <= Lbc -> if Lbc>=2^31 -> then proceed.
        d1 = (2^31 - 2^31)/2=0 -> x_min=0.
        term1 = Lab -> if Lab>=0 -> ok.
        term2 = Lca + 0 -> if Lca>=0 -> ok.
        term3 = (A+B-1)/2 = (2^31+2^31-1)/2 = (2^32-1)/2 = 2^31-1 -> so x_min=0<=min(Lab,Lca,2^31-1) -> candidate = C+0 = 2^31.

        Then we output 2^31 -> which is the minimal bridges for Goal1.

        How? 
            We do x=0, y= (B+C)/2=2^31, z=0+ (C-B)/2=0 -> so we do 2^31 BC operations.

            Then state: 
                A_final = A - x - z + y = 2^31 -0-0+2^31 = 2^32 -> which is huge? 

            But wait: we started with (2^31,2^31,2^31) -> then we do 2^31 BC operations:

                Each BC: (A, B, C) -> (A+1, B-1, C-1)

                After 2^31 BC: 
                    A = 2^31 + 2^31 = 2^32
                    B = 2^31 - 2^31 = 0
                    C = 2^31 - 2^31 = 0

            So we end with (2^32,0,0) -> uniform alpha.

            And bridges = 2^31 -> matches.

        So it's correct.

   Therefore, we code accordingly.

   Note: We must be cautious about the integer division: (A+B-1)/2 -> if A+B-1 is negative? but A,B>=0 -> nonnegative.

   Code:

      #include <iostream>
      #include <vector>
      #include <algorithm>
      #include <climits>
      #include <cctype>
      #include <cmath>
      using namespace std;

      typedef long long ll;

      int main() {
          ll A, B, C;
          cin >> A >> B >> C;
          ll Lab, Lbc, Lca;
          cin >> Lab >> Lbc >> Lca;

          vector<ll> candidates;

          // Goal1: (X,0,0)
          if ((B+C) % 2 == 0) {
              ll y0 = (B+C)/2;
              if (y0 <= Lbc) {
                  ll d1 = (B-C)/2;   // integer because (B+C) even -> (B-C) even.
                  ll x_min = max(0LL, d1);
                  ll term1 = Lab;
                  ll term2 = Lca + d1;   // because L_ca - (C-B)/2 = L_ca + (B-C)/2 = L_ca + d1.
                  ll term3 = (A+B-1)/2;   // integer division: floor((A+B-1)/2) -> but nonnegative.

                  if (x_min <= term1 && x_min <= term2 && x_min <= term3) {
                      // Actually, we can compute the max of the terms and then compare with x_min.
                      ll x_max = min({term1, term2, term3});
                      if (x_min <= x_max) {
                          ll bridges = C + 2*x_min;
                          candidates.push_back(bridges);
                      }
                  }
              }
          }

          // Goal2: (0,X,0)
          if ((A+C) % 2 == 0) {
              ll z0 = (A+C)/2;
              if (z0 <= Lca) {
                  ll d2 = (C-A)/2;   // integer
                  ll x_min = max(0LL, (A-C)/2);   // (A-C)/2 is integer because (A+C) even -> (A-C) even.

                  ll term1 = Lab;
                  ll term2 = Lbc + (A-C)/2;   // because constraint: x <= L_bc + (A-C)/2
                  ll term3 = (A+B-1)/2;        // because X>=1 -> x<=(A+B-1)/2

                  ll x_max = min({term1, term2, term3});
                  if (x_min <= x_max) {
                      ll bridges = C + 2*x_min;
                      candidates.push_back(bridges);
                  }
              }
          }

          // Goal3: (0,0,X)
          if ((A+B) % 2 == 0) {
              ll x0 = (A+B)/2;
              if (x0 <= Lab) {
                  ll d3 = (B-A)/2;   // integer
                  ll z_min = max(0LL, (A-B)/2);   // (A-B)/2 is integer.

                  ll term1 = Lca;
                  ll term2 = Lbc + (A-B)/2;   // because constraint: z <= L_bc + (A-B)/2
                  ll term3 = (A+C-1)/2;        // because X>=1 -> z<=(A+C-1)/2

                  ll z_max = min({term1, term2, term3});
                  if (z_min <= z_max) {
                      ll bridges = B + 2*z_min;
                      candidates.push_back(bridges);
                  }
              }
          }

          if (candidates.empty()) {
              cout << -1 << endl;
          } else {
              ll ans = *min_element(candidates.begin(), candidates.end());
              cout << ans << endl;
          }

          return 0;
      }

 Let me test with the provided examples.

 Example1: "1 2 0" and "1 1 0"
        Goal1: 
            (B+C)=2+0=2 even -> y0=1<=1 -> true.
            d1 = (2-0)/2=1 -> x_min = max(0,1)=1.
            term1=Lab=1, term2=Lca+d1=0+1=1, term3=(1+2-1)/2=2/2=1 -> x_max=1 -> candidate = 0+2*1=2.

        Goal2: (A+C)=1+0=1 -> odd -> skip.
        Goal3: (A+B)=1+2=3 -> odd -> skip.

        Output: 2 -> correct.

 Example2: "1 2 1" and "0 2 0"
        Goal1: (B+C)=2+1=3 -> odd -> skip.
        Goal2: (A+C)=1+1=2 even -> z0= (1+1)/2=1 -> but Lca=0 -> skip.
        Goal3: (A+B)=1+2=3 -> odd -> skip.

        Output: -1 -> correct.

 Therefore, we output the code.

 Note: We assume that the integer division for nonnegative numbers is standard (floor division).

 However, note: (A+B-1)/2: if A+B-1 is negative? but A,B>=0 -> nonnegative.

 But what if A+B==0? then (A+B-1)/2 = (-1)/2 -> in C++ for nonnegative integers, but if A+B==0 then we have no shards? 
        But the constraint: A+B+C>0 -> so at least one shard. 
        However, if A+B==0 then we have C>0 -> then Goal3: (0,0,X) -> but we skip Goal3 if (A+B) %2 !=0 -> 0%2==0 -> so we enter.

        Then x0 = (0+0)/2=0 -> if Lab>=0 -> true.
        Then d3 = (0-0)/2=0 -> z_min = max(0, (0-0)/2)=0.
        term1 = Lca -> if Lca>=0 -> ok.
        term2 = Lbc + (0-0)/2 = Lbc -> ok.
        term3 = (0+C-1)/2 -> if C>0 then (C-1)/2 -> which is nonnegative if C>=1.

        Then candidate = B + 2*z_min = 0+0=0.

        But we start with (0,0,C) -> already uniform -> so we need 0 bridges -> correct.

        However, note: the problem says "without exceeding any budget" -> we did 0 bridges -> so we don't exceed.

        So that's correct.

        But what if we have (0,0,1) -> then we output 0.

        How about (0,0,2)? 
            Goal3: 
                (A+B)=0 even -> ok.
                x0=0 -> if Lab>=0 -> true.
                z_min = max(0, (0-0)/2)=0.
                term3 = (0+2-1)/2 = (1)/2=0 -> so z_min=0<=0 -> candidate = 0+2*0=0.

            Then we output 0 -> which is correct because we start uniform.

        Therefore, the code handles the already uniform case.

        But note: the problem says "end with a uniform rack", and we start uniform -> so 0 bridges.

        So we are good.

 Final code:
