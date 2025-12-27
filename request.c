/*****************************************************************************************************************************************
 * File: request.c
 *
 * Purpose:
 * Student implementation of thread_resource_request() function for Banker's Algorithm.
 * This function processes resource allocation and deallocation requests.
 *
 *****************************************************************************************************************************************/

#include "banker_header.h"

/* =======================================================================================================================================*/
/**
 * Process a resource request from a thread
 * 
 * Algorithm:
 * 1. Validate thread_id bounds
 * 2. Handle resource requests (positive = allocate, negative = release):
 *    a. For allocation: Check if request <= need (don't exceed remaining need)
 *       For release: Check if thread has enough allocated resources
 *    b. Check if request <= available (resources must be available)
 * 3. Temporarily apply the changes:
 *    a. Update available resources: available[j] -= request[j]
 *    b. Update allocation: allocation[thread_id][j] += request[j]
 *    c. Update need: need[thread_id][j] -= request[j]
 * 4. Check if resulting state is safe using is_safe_state()
 * 5. If safe, keep allocation; if unsafe, rollback and deny
 * 
 * @param thread_id: ID of the requesting thread (0 to n-1)
 * @param request: Array of requested resources (positive = allocate, negative = release)
 * @param allocation: Current allocation matrix (may be modified)
 * @param need: Need matrix (may be modified)
 * @param available: Available resources array (may be modified)
 * @param n: Number of threads
 * @param m: Number of resources
 * @return: true if request is granted, false if denied
 */
bool thread_resource_request(int thread_id, int request[], 
                            int allocation[][MAX_RESOURCES], 
                            int need[][MAX_RESOURCES], 
                            int available[], int n, int m) {
    
    /* ======================================= */
    /* 1. Validate thread_id                   */
    /* ======================================= */
    if (thread_id < 0 || thread_id >= n) {
        return false;
    }

    /* Save original state for rollback */
    int original_available[MAX_RESOURCES];
    int original_allocation[MAX_THREADS][MAX_RESOURCES];
    int original_need[MAX_THREADS][MAX_RESOURCES];

    for (int j = 0; j < m; j++) {
        original_available[j] = available[j];
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            original_allocation[i][j] = allocation[i][j];
            original_need[i][j] = need[i][j];
        }
    }

    /* ======================================= */
    /* 2. Validate request against need/alloc  */
    /* ======================================= */

    for (int j = 0; j < m; j++) {

        /* Allocation request (positive) */
        if (request[j] > 0) {

            /* Cannot exceed remaining need */
            if (request[j] > need[thread_id][j]) {
                return false;
            }

            /* Cannot exceed available resources */
            if (request[j] > available[j]) {
                return false;
            }
        }

        /* Release request (negative) */
        if (request[j] < 0) {

            /* Ensure thread has enough allocated resources to release */
            int release_amount = -request[j];
            if (release_amount > allocation[thread_id][j]) {
                return false;
            }
        }
    }

    /* ======================================= */
    /* 3. Tentatively apply request            */
    /* ======================================= */

    for (int j = 0; j < m; j++) {
        available[j] -= request[j];
        allocation[thread_id][j] += request[j];
        need[thread_id][j] -= request[j];
    }

    /* ======================================= */
    /* 4. Safety check                         */
    /* ======================================= */

    int safe_sequence[MAX_THREADS];
    bool safe = is_safe_state(allocation, need, available, safe_sequence, n, m);

    /* ======================================= */
    /* 5. Commit or rollback                   */
    /* ======================================= */

    if (!safe) {
        /* Rollback */
        for (int j = 0; j < m; j++) {
            available[j] = original_available[j];
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                allocation[i][j] = original_allocation[i][j];
                need[i][j] = original_need[i][j];
            }
        }
        return false;
    }

    return true;
}

