#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_N 15

// Global counter to track number of partitions generated
int partition_count = 0;

// Function to process a partition without storing it
// This ensures the partition is fully generated and "used"
void process_partition(int *a, int n) {
    // Do some minimal work to ensure partition is fully computed
    // Calculate a simple checksum to prevent compiler optimization
    int checksum = 0;
    for (int i = 1; i <= n; i++) {
        checksum += a[i] * i;  // Simple computation using the partition
    }

    // Use the checksum in a way that prevents optimization
    if (checksum > 0) {
        partition_count++;
    }
}

// Function to find maximum value in array from index 1 to k
int find_max(int *arr, int k) {
    int max_val = arr[1];
    for (int i = 2; i <= k; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    return max_val;
}

// Hutchinson's algorithm for generating all set partitions
int hutchinson_partitions(int n) {
    if (n <= 0) return 0;

    partition_count = 0;

    int a[MAX_N + 1];  // 1-indexed array
    int b[MAX_N + 1];  // b[i] = max{a[1], a[2], ..., a[i-1]}
    int r = 1;

    // Initialize arrays
    for (int i = 1; i <= n; i++) {
        a[i] = 1;
        b[i] = 1;
    }

    while (1) {
        // Record current partition
        process_partition(a, n);

        // Set i = n
        int i = n;

        // Find increasible coordinate
        while (i >= 1) {
            if (a[i] > b[i]) {
                i--;
                if (i == 1) {
                    return partition_count;  // Stop - no more partitions
                }
                continue;
            } else {
                break;
            }
        }

        if (i == 0) break;

        // Increase a[i] by 1
        a[i]++;
        r = (a[i] > b[i]) ? a[i] : b[i];

        // Set coordinates to the right
        if (i == n) {
            // Update b values for next iteration
            for (int j = 2; j <= n; j++) {
                b[j] = find_max(a, j - 1);
            }
        } else {
            // Set a[i+1], ..., a[n] equal to 1
            for (int j = i + 1; j <= n; j++) {
                a[j] = 1;
            }

            // Set b[i+1], ..., b[n] equal to r
            for (int j = i + 1; j <= n; j++) {
                b[j] = r;
            }
        }
    }

    return partition_count;
}

// Semba's algorithm for generating all partitions
int semba_partition_algorithm(int n) {
    if (n == 0) return 0;
    if (n == 1) {
        partition_count = 0;
        int a[2] = {0, 1};
        process_partition(a, 1);  // Fixed: was add_partition(a, 1)
        return 1;
    }

    partition_count = 0;

    int a[MAX_N + 1];  // a[i] = class assignment for element i
    int g[MAX_N + 1];  // g[i] = number of classes at level i

    // Initialize arrays
    for (int i = 0; i <= n; i++) {
        a[i] = 0;
        g[i] = 0;
    }

    // Initialization
    a[1] = 1;
    g[1] = 1;
    int k = 1;

    while (k > 0) {
        // Case 1: Move to first son if k < n
        while (k < n) {
            k++;
            a[k] = 1;
            g[k] = g[k - 1];
        }

        process_partition(a, k);

        // Case 2: If a[k] <= g[k], output a solution and move right
        while (a[k] <= g[k]) {
            a[k]++;
            process_partition(a, k);
        }

        // Case 3: Backtrack
        while (1) {
            k--;
            if (k == 1) {
                return partition_count;
            }
            if (g[k - 1] == g[k]) {
                break;
            }
        }

        a[k]++;
        if (a[k] > g[k]) {
            g[k] = a[k];
        }
    }

    return partition_count;
}

// ERS algorithm for generating set partitions
void SP(int m, int p, int n, int *c) {
    if (p > n) {
        process_partition(c, n);
    } else if (p < n) {
        // First loop: assign to existing parts
        for (int i = 1; i <= m; i++) {
            c[p] = i;
            SP(m, p + 1, n, c);
        }

        // Create new part
        c[p] = m + 1;
        SP(m + 1, p + 1, n, c);
    } else if (p == n) {
        // Last position: can assign to any existing part or create new one
        for (int i = 1; i <= m + 1; i++) {
            c[p] = i;
            process_partition(c, n);
        }
    }
}

int ers_set_partitions(int n) {
    partition_count = 0;
    int c[MAX_N + 1];

    // Initialize array
    for (int i = 0; i <= n; i++) {
        c[i] = 0;
    }

    SP(0, 1, n, c);

    return partition_count;
}

// Djokic's algorithm for generating all set partitions
int djokic_partitioning(int n) {
    if (n <= 0) return 0;

    partition_count = 0;

    int r = 1;
    int c[MAX_N + 1];  // c[1] to c[n]
    int j = 0;
    int b[MAX_N + 1];  // backtrack positions
    int n1 = n - 1;

    // Initialize arrays
    for (int i = 0; i <= n; i++) {
        c[i] = 0;
        b[i] = 0;
    }

    c[1] = 1;
    b[0] = 1;

    while (1) {
        // Inner loop: generate codewords
        while (r < n1) {
            r++;
            c[r] = 1;
            j++;
            b[j] = r;
        }

        // Generate and process codewords for position n
        for (int j_val = 1; j_val <= n - j; j_val++) {
            c[n] = j_val;
            process_partition(c, n);
        }

        // Backtrack
        r = b[j];
        c[r]++;

        if (c[r] > r - j) {
            j--;
        }

        if (r == 1) {
            break;
        }
    }

    return partition_count;
}

// Function to measure execution time of an algorithm
double measure_time(int (*algorithm)(int), int n) {
    clock_t start = clock();
    algorithm(n);  // We don't need to store the result
    clock_t end = clock();

    double elapsed = ((double)(end - start)) / CLOCKS_PER_SEC;
    return elapsed * 1000.0;  // Convert to milliseconds
}

int main() {
    const int nSize = 15;  // Adjust this single line to change the test size

    int hutchinson_times[nSize], semba_times[nSize], ers_times[nSize], djokic_times[nSize];

    // Function pointer array for algorithms
    int (*algorithms[4])(int) = {
        hutchinson_partitions,
        semba_partition_algorithm,
        ers_set_partitions,
        djokic_partitioning
    };

    int *all_times[4] = {hutchinson_times, semba_times, ers_times, djokic_times};
    const char *labels[] = {"Hutchinson", "Semba", "ERS", "Djokic"};

    printf("Running timing tests...\n\n");

    for (int i = 1; i <= nSize; i++) {
        printf("Testing n = %d\n", i);
        for (int j = 0; j < 4; j++) {
            double elapsed = measure_time(algorithms[j], i);
            all_times[j][i-1] = (int)elapsed;
        }
    }

    // Display results
    printf("\n=== TIMING RESULTS (milliseconds) ===\n\n");

    printf("n values: ");
    for (int i = 1; i <= nSize; i++) {
        printf("%8d", i);
    }
    printf("\n");

    for (int i = 0; i < 4; i++) {
        printf("%-10s", labels[i]);
        for (int j = 0; j < nSize; j++) {
            printf("%8d", all_times[i][j]);
        }
        printf("\n");
    }

    return 0;
}