Name: Jose Rodriguez
PID: 6492614
Section: COP 4610 U02
FIU Email: jrodr1621@fiu.edu

Assignment: COP 4610 – Assignment 4
Title: Banker's Algorithm Resource Allocation System

Implementation Description:
This project implements the complete Banker’s Algorithm in C using the modular framework provided in the A4_PROVIDED_FILES package. The implementation strictly follows the assignment specification, textbook algorithm procedures, and the expected output formatting rules required by the autograder.

The goal of this assignment is to safely manage resource allocation requests in a multi-threaded environment while avoiding deadlock. This is achieved through computation of the Need matrix, the Available vector, the Safety check, and the Resource Request logic.

Implemented Components:

1. calculate_need() – need.c  
   - Computes Need[i][j] = Max[i][j] – Allocation[i][j].  
   - Foundation for the Safety Algorithm and request handling.

2. calculate_available() – available.c  
   - Computes Available[j] = Total[j] – Σ Allocation[i][j].  
   - Tracks real-time availability of resources across all threads.

3. is_safe_state() – safety.c  
   - Implements the full Safety Algorithm.  
   - Builds a deterministic safe sequence (if one exists).  
   - Uses Work and Finish arrays for simulation of process completion.

4. thread_resource_request() – request.c  
   - Handles both allocation and release of resources.  
   - Validates requests against Need, Available, and Allocation.  
   - Performs tentative allocation, calls is_safe_state(), and commits or rolls back based on system safety.

Algorithm Behavior:
- Mirrors the specification’s step-by-step Banker’s Algorithm.  
- Safe sequences are always deterministic (thread order 0 → n–1).  
- All state transitions are printed using the exact format required by banker_driver.c.  
- Handles valid/invalid allocations, releases, and zero-value requests.

Testing:
- Compiled with strict A4-required flags:  
  gcc -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Werror -g -O0
- Verified locally against:
  • Default SYSTEM_STATE.txt + TESTCASES.txt  
  • Level-1 (simple) testcases  
  • Level-2 (moderate) testcases  
  • Level-3 (rigorous) testcases
- Output matched expected results exactly using:
  diff EXPECTED_OUTPUT.txt STUDENT_OUTPUT.txt

Compilation:
make clean
make

Execution:
./banker

Autograder:
chmod +x autograder_bankers.sh
chmod +x batchgrader_bankers.sh
./autograder_bankers.sh

Submission Files (required by the assignment):
need.c
available.c
safety.c
request.c
README.txt

Notes:
- All implementation and testing followed the required order: Need → Available → Safety → Request.
- Outputs were validated for correctness on all provided test levels.
- No additional files are included in the submission ZIP, as required by the A4 specification.

