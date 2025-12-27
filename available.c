/*****************************************************************************************************************************************
 * File: available.c
 *
 * Purpose:
 * Student implementation of calculate_available() function for Banker's Algorithm.
 * This function calculates the available resources from total and allocated resources.
 *****************************************************************************************************************************************/

#include "banker_header.h"

/* =======================================================================================================================================*/
/**
 * Calculate the Available resources for Banker's Algorithm
 * Formula: Available[j] = Total[j] - Σ(Allocation[i][j]) for all threads i
 * @param allocation: Current allocation matrix [threads][resources]
 * @param total_resources: Total instances of each resource type
 * @param available: Available resources array to be calculated
 * @param n: Number of threads
 * @param m: Number of resources
 */
void calculate_available(int allocation[][MAX_RESOURCES], 
                         int total_resources[], 
                         int available[], 
                         int n, 
                         int m) {
    
    /* For each resource type j:
     *   1. Sum allocation[i][j] over all threads i
     *   2. Available[j] = Total[j] - sum_allocation
     */
    for (int j = 0; j < m; j++) {
        int allocated_sum = 0;

        // Sum the allocated instances of resource j across all threads
        for (int i = 0; i < n; i++) {
            allocated_sum += allocation[i][j];
        }

        // Compute the available instances of resource j
        available[j] = total_resources[j] - allocated_sum;
    }
}

