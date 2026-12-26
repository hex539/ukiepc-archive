// Note: This code was generated via Gemini.
use std::io::{self};
use std::cmp::{max, min};

/// Solves a single test case for the "Get Good" problem.
fn solve() {
    // Read the five integer inputs for the test case.
    let mut line = String::new();
    io::stdin().read_line(&mut line).unwrap();
    
    // Parse inputs into 128-bit integers to prevent overflow with large constraints.
    let parts: Vec<i128> = line
        .split_whitespace()
        .map(|s| s.parse().expect("Failed to parse input"))
        .collect();
    
    let n = parts[0]; // Total days available
    let a = parts[1]; // Skill points per day (fresh)
    let b = parts[2]; // Skill points per day (tired)
    let x = parts[3]; // Duration of fresh work before getting tired
    let y = parts[4]; // Duration of break

    // Helper closure to calculate the score for a given number of days,
    // assuming we start fresh and take no breaks.
    let score_without_breaks = |days: i128| -> i128 {
        if days <= 0 {
            return 0;
        }
        let fresh_days = min(days, x);
        let tired_days = days - fresh_days;
        fresh_days * a + tired_days * b
    };

    // --- Strategy 1: Never take a break (k=0 breaks) ---
    let score_k0 = score_without_breaks(n);
    
    // Initialize the answer with the score from the simplest strategy.
    let mut max_score = score_k0;

    let cycle_duration = x + y;

    // --- Strategy 2: Take the maximum possible number of breaks (k=k_max breaks) ---
    // k_max is the number of full (work x, break y) cycles that fit in n days.
    let k_max = n / cycle_duration;

    // This strategy is only distinct from the k=0 strategy if at least one cycle can be completed.
    if k_max > 0 {
        // Score from the k_max full cycles. Each yields x*a points.
        let score_from_cycles = k_max * x * a;

        // Days remaining after the full cycles are completed.
        let remaining_days = n % cycle_duration;
        
        // Calculate the score for the remaining days, starting fresh.
        let score_from_remainder = score_without_breaks(remaining_days);
        
        let score_k_max = score_from_cycles + score_from_remainder;

        // The optimal score is the maximum of the two strategies.
        max_score = max(max_score, score_k_max);
    }
    
    println!("{}", max_score);
}

/// Main function to handle the number of test cases.
fn main() {
    let mut line = String::new();
    io::stdin().read_line(&mut line).unwrap();
    let t: i32 = line.trim().parse().expect("Failed to parse number of test cases");
    
    for _ in 0..t {
        solve();
    }
}
