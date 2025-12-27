/*****************************************************************************************************************************************
 * File: safety.c
 *
 * Purpose:
 * Student implementation of is_safe_state() function for Banker's Algorithm.
 * This function implements the safety algorithm to check if the system is in a safe state.
 *
 *****************************************************************************************************************************************/

#include "banker_header.h"

/* =======================================================================================================================================*/
/**
 * Check if the system is in a safe state using Banker's Algorithm
 * 
 * Safety Algorithm:
 * 1. Initialize Work = Available and Finish[i] = false for all threads
 * 2. Find a thread i such that Finish[i] == false and Need[i] <= Work
 * 3. If found: Work = Work + Allocation[i], Finish[i] = true, add i to safe_sequence
 * 4. Repeat step 2-3 until all threads finish or no progress can be made
 * 5. Return true if all threads finished (safe), false otherwise (unsafe)
 * 
 * @param allocation: Current allocation matrix [threads][resources]
 * @param need: Need matrix [threads][resources]
 * @param available: Available resources array
 * @param safe_sequence: Array to store the safe sequence (caller allocated)
 * @param n: Number of threads
 * @param m: Number of resources
 * @return: true if safe state exists, false otherwise
 */
bool is_safe_state(int allocation[][MAX_RESOURCES], 
                   int need[][MAX_RESOURCES], 
                   int available[], 
                   int safe_sequence[], 
                   int n, 
                   int m) {
    
    // Work vector: copy of Available
    int work[MAX_RESOURCES];

    // Finish array: track which threads can finish
    bool finish[n];

    // 1. Initialize Work = Available and Finish[i] = false
    for (int j = 0; j < m; j++) {
        work[j] = available[j];
    }

    for (int i = 0; i < n; i++) {
        finish[i] = false;
    }

    int finished_count = 0;

    // 2–4. Try to find a sequence where all threads can finish
    while (finished_count < n) {
        bool progress_made = false;

        for (int i = 0; i < n; i++) {
            // Skip threads that are already able to finish
            if (finish[i]) {
                continue;
            }

            // Check if Need[i][j] <= Work[j] for all resources j
            bool can_finish = true;
            for (int j = 0; j < m; j++) {
                if (need[i][j] > work[j]) {
                    can_finish = false;
                    break;
                }
            }

            // If this thread can finish, simulate its completion
            if (can_finish) {
                // Work = Work + Allocation[i]
                for (int j = 0; j < m; j++) {
                    work[j] += allocation[i][j];
                }

                finish[i] = true;

                // Record this thread in the safe sequence
                safe_sequence[finished_count] = i;
                finished_count++;

                progress_made = true;
            }
        }

        // If in this pass we couldn't find any thread that can finish,
        // then no safe sequence exists.
        if (!progress_made) {
            break;
        }
    }

    // 5. If all threads could finish, the state is safe
    if (finished_count == n) {
        return true;
    } else {
        return false;
    }
}

