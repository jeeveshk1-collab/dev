#include <iostream>
#include <algorithm>
using namespace std;

using int64 = long long;
const long long INFINITE = (1LL << 62);

/* 
 * Shard Transformation Problem Solver
 * 
 * This program solves the shard transformation problem where we have three types
 * of shards (alpha, beta, gamma) and can perform bridge operations between them.
 * Each bridge operation consumes one shard and transforms the other into the
 * third type, reducing the total count by 1.
 * 
 * The goal is to find the minimum number of operations to make all remaining
 * shards of the same type, while respecting budget constraints on each operation type.
 */

/**
 * @brief Checks feasibility and minimal steps to end with all alpha shards.
 *
 * @param initialAlpha Initial alpha count.
 * @param initialBeta Initial beta count.
 * @param initialGamma Initial gamma count.
 * @param alphaBetaBudget Budget for alpha–beta bridges.
 * @param betaGammaBudget Budget for beta–gamma bridges.
 * @param gammaAlphaBudget Budget for gamma–alpha bridges.
 * @param minimalSteps Receives minimal steps if feasible.
 * @return True if feasible within budgets, false otherwise.
 */
bool canConvertToAllAlpha(long long initialAlpha, long long initialBeta, long long initialGamma,
                         long long alphaBetaBudget, long long betaGammaBudget, long long gammaAlphaBudget,
                         long long &minimalSteps) {
    // Check if total non-alpha shards is even (required for pairing)
    if ((initialBeta + initialGamma) % 2 != 0) return false;
    
    // Calculate required beta-gamma bridges to balance beta and gamma
    long long requiredBetaGammaBridges = (initialBeta + initialGamma) / 2;
    if (requiredBetaGammaBridges > betaGammaBudget) return false;
    
    // Handle the difference between beta and gamma counts
    if (initialBeta >= initialGamma) {
        // Need alpha-beta bridges to balance excess beta
        long long requiredAlphaBetaBridges = (initialBeta - initialGamma) / 2;
        if (requiredAlphaBetaBridges > alphaBetaBudget) return false;
    } else {
        // Need gamma-alpha bridges to balance excess gamma
        long long requiredGammaAlphaBridges = (initialGamma - initialBeta) / 2;
        if (requiredGammaAlphaBridges > gammaAlphaBudget) return false;
    }
    
    // Steps needed equals the maximum of beta or gamma (whichever is larger)
    minimalSteps = max(initialBeta, initialGamma);
    return true;
}

/**
 * @brief Checks feasibility and minimal steps to end with all beta shards.
 *
 * @param initialAlpha Initial alpha count.
 * @param initialBeta Initial beta count.
 * @param initialGamma Initial gamma count.
 * @param alphaBetaBudget Budget for alpha–beta bridges.
 * @param betaGammaBudget Budget for beta–gamma bridges.
 * @param gammaAlphaBudget Budget for gamma–alpha bridges.
 * @param minimalSteps Receives minimal steps if feasible.
 * @return True if feasible within budgets, false otherwise.
 */
bool canConvertToAllBeta(long long initialAlpha, long long initialBeta, long long initialGamma,
                        long long alphaBetaBudget, long long betaGammaBudget, long long gammaAlphaBudget,
                        long long &minimalSteps) {
    // Check if total non-beta shards is even (required for pairing)
    if ((initialAlpha + initialGamma) % 2 != 0) return false;
    
    // Calculate required gamma-alpha bridges to balance alpha and gamma
    long long requiredGammaAlphaBridges = (initialAlpha + initialGamma) / 2;
    if (requiredGammaAlphaBridges > gammaAlphaBudget) return false;
    
    // Handle the difference between alpha and gamma counts
    if (initialAlpha >= initialGamma) {
        // Need alpha-beta bridges to balance excess alpha
        long long requiredAlphaBetaBridges = (initialAlpha - initialGamma) / 2;
        if (requiredAlphaBetaBridges > alphaBetaBudget) return false;
    } else {
        // Need beta-gamma bridges to balance excess gamma
        long long requiredBetaGammaBridges = (initialGamma - initialAlpha) / 2;
        if (requiredBetaGammaBridges > betaGammaBudget) return false;
    }
    
    // Steps needed equals the maximum of alpha or gamma (whichever is larger)
    minimalSteps = max(initialAlpha, initialGamma);
    return true;
}

/**
 * @brief Checks feasibility and minimal steps to end with all gamma shards.
 *
 * @param initialAlpha Initial alpha count.
 * @param initialBeta Initial beta count.
 * @param initialGamma Initial gamma count.
 * @param alphaBetaBudget Budget for alpha–beta bridges.
 * @param betaGammaBudget Budget for beta–gamma bridges.
 * @param gammaAlphaBudget Budget for gamma–alpha bridges.
 * @param minimalSteps Receives minimal steps if feasible.
 * @return True if feasible within budgets, false otherwise.
 */
bool canConvertToAllGamma(long long initialAlpha, long long initialBeta, long long initialGamma,
                         long long alphaBetaBudget, long long betaGammaBudget, long long gammaAlphaBudget,
                         long long &minimalSteps) {
    // Check if total non-gamma shards is even (required for pairing)
    if ((initialAlpha + initialBeta) % 2 != 0) return false;
    
    // Calculate required alpha-beta bridges to balance alpha and beta
    long long requiredAlphaBetaBridges = (initialAlpha + initialBeta) / 2;
    if (requiredAlphaBetaBridges > alphaBetaBudget) return false;
    
    // Handle the difference between alpha and beta counts
    if (initialAlpha >= initialBeta) {
        // Need gamma-alpha bridges to balance excess alpha
        long long requiredGammaAlphaBridges = (initialAlpha - initialBeta) / 2;
        if (requiredGammaAlphaBridges > gammaAlphaBudget) return false;
    } else {
        // Need beta-gamma bridges to balance excess beta
        long long requiredBetaGammaBridges = (initialBeta - initialAlpha) / 2;
        if (requiredBetaGammaBridges > betaGammaBudget) return false;
    }
    
    // Steps needed equals the maximum of alpha or beta (whichever is larger)
    minimalSteps = max(initialAlpha, initialBeta);
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read initial shard counts
    long long initialAlpha, initialBeta, initialGamma;
    long long alphaBetaBudget, betaGammaBudget, gammaAlphaBudget;
    
    if (!(cin >> initialAlpha >> initialBeta >> initialGamma)) return 0;
    if (!(cin >> alphaBetaBudget >> betaGammaBudget >> gammaAlphaBudget)) return 0;

    // Check if already uniform (only one type has positive count) - requires zero steps
    if ((initialAlpha > 0) + (initialBeta > 0) + (initialGamma > 0) == 1) {
        cout << 0 << "\n";
        return 0;
    }

    // Try all three conversion strategies and find the minimum cost
    long long bestResult = INFINITE;
    long long currentSteps;

    // Try converting everything to alpha shards
    if (canConvertToAllAlpha(initialAlpha, initialBeta, initialGamma, alphaBetaBudget, betaGammaBudget, gammaAlphaBudget, currentSteps)) {
        bestResult = min(bestResult, currentSteps);
    }
    
    // Try converting everything to beta shards
    if (canConvertToAllBeta(initialAlpha, initialBeta, initialGamma, alphaBetaBudget, betaGammaBudget, gammaAlphaBudget, currentSteps)) {
        bestResult = min(bestResult, currentSteps);
    }
    
    // Try converting everything to gamma shards
    if (canConvertToAllGamma(initialAlpha, initialBeta, initialGamma, alphaBetaBudget, betaGammaBudget, gammaAlphaBudget, currentSteps)) {
        bestResult = min(bestResult, currentSteps);
    }

    // Output result: -1 if impossible, otherwise the minimum steps required
    cout << (bestResult == INFINITE ? -1 : bestResult) << "\n";
    return 0;
}

/*
 * STEP-BY-STEP EXAMPLE:
 * 
 * Input: A=1, B=2, C=0, L_ab=1, L_bc=1, L_ca=0
 * 
 * Step 1: Check if already uniform
 * - We have alpha=1, beta=2, gamma=0 (not uniform)
 * 
 * Step 2: Try converting to all alpha
 * - Need to eliminate beta and gamma
 * - Beta+Gamma = 2+0 = 2 (even, so possible)
 * - Required beta-gamma bridges = (2+0)/2 = 1
 * - Beta >= Gamma, so need alpha-beta bridges = (2-0)/2 = 1
 * - Check budgets: 1 <= 1 (alpha-beta), 1 <= 1 (beta-gamma), 0 <= 0 (gamma-alpha)
 * - Steps needed = max(2, 0) = 2
 * 
 * Step 3: Try converting to all beta
 * - Need to eliminate alpha and gamma
 * - Alpha+Gamma = 1+0 = 1 (odd, so impossible)
 * 
 * Step 4: Try converting to all gamma
 * - Need to eliminate alpha and beta
 * - Alpha+Beta = 1+2 = 3 (odd, so impossible)
 * 
 * Result: Only alpha conversion is feasible with 2 steps
 * Output: 2
 * 
 * COMPLEXITY ANALYSIS:
 * - Time Complexity: O(1) - constant time operations
 * - Space Complexity: O(1) - constant space usage
 * - The solution uses mathematical formulas instead of simulation
 */