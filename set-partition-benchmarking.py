import csv
import time
def hutchinson_partitions(n: int):
    """
    Generate all set partitions using Hutchinson's algorithm for unrestricted partitions Q.
    
    Args:
        n: Size of the set to partition
    
    Returns:
        List of tuples representing all partitions
    """
    if n <= 0:
        return []
    
    partitions = []
    
    # Step 1: Initialize arrays
    a = [1] * (n + 1)  # 1-indexed array (ignore index 0)
    b = [1] * (n + 1)  # b[i] = max{a[1], a[2], ..., a[i-1]}
    r = 1
    
    while True:
        # Step 2: Record current partition
        partitions.append(tuple(a[1:n+1]))
        
        # Step 3: Set i = n
        i = n
        
        # Steps 4-6: Find increasible coordinate
        while i >= 1:
            # Step 4: Compare a[i] and b[i]
            if a[i] > b[i]:
                # Step 6: Decrease i
                i -= 1
                if i == 1:
                    return partitions  # Stop - no more partitions
                continue
            else:
                # For Q (unrestricted), if a[i] <= b[i], go to step 7
                break
        
        if i == 0:
            break
            
        # Step 7: Increase a[i] by 1
        a[i] += 1
        r = max(a[i], b[i])
        
        # Step 8: Set coordinates to the right
        if i == n:
            # Update b values for next iteration
            for j in range(2, n + 1):
                b[j] = max(a[k] for k in range(1, j))
        else:
            # Set a[i+1], ..., a[n] equal to 1
            for j in range(i + 1, n + 1):
                a[j] = 1
            
            # Set b[i+1], ..., b[n] equal to r
            for j in range(i + 1, n + 1):
                b[j] = r
    
    return partitions

def semba_partition_algorithm(n):
    """
    Semba's algorithm for generating all partitions of the set {1, 2, ..., n}
    using an iterative tree traversal approach.
    
    Args:
        n (int): size of the set to partition

    Returns:
        List[List[List[int]]]: all partitions, each as a list of classes (lists)
    """
    if n == 0:
        return [[]]

    if n == 1:
        return [[1]]

    partitions = []

    # Arrays are 1-indexed according to the algorithm
    a = [0] * (n + 1)  # a[i] = class assignment for element i
    g = [0] * (n + 1)  # g[i] = number of classes at level i

    # Initialization
    a[1] = 1
    g[1] = 1
    k = 1

    while k > 0:
        # Case 1: Move to first son if k < n
        while k < n:
            k += 1
            a[k] = 1
            g[k] = g[k - 1]

        partitions.append(build_partition(a, k))

        # Case 2: If a[k] <= g[k], output a solution and move right
        while a[k] <= g[k]:
            a[k] += 1
            partitions.append(build_partition(a, k))

        # Case 3: Backtrack
        while True:
            k -= 1
            if k == 1:
                return partitions
            if g[k - 1] == g[k]:
                break

        a[k] += 1
        if a[k] > g[k]:
            g[k] = a[k]
def build_partition(a, n):
    """
    Convert array 'a' into a partition representation.
    Args:
        a (List[int]): class assignments for elements 1 to n
        n (int): number of elements

    Returns:
        List[List[int]]: partition as list of lists (each a class)
    """
    partition = {}
    for i in range(1, n + 1):
        class_id = a[i]
        if class_id not in partition:
            partition[class_id] = []
        partition[class_id].append(i)
    return list(partition.values())
    
def ers_set_partitions(n: int) -> int:
    """
    Implementation that follows the pseudocode more literally
    Returns the number of partitions generated.
    """
    c = [0] * (n + 1)  # 1-indexed array
    all_partitions = []
    
    def print_partition_from_codeword():
        """
        Print partition based on current codeword
        """
        m = max(c[1:n+1]) if n > 0 else 0
        partition = [[] for _ in range(m)]
        
        for i in range(1, n + 1):
            partition[c[i] - 1].append(i)
        
        partition = [part for part in partition if part]
        return partition
    
    def SP(m: int, p: int) -> None:
        """
        Following the pseudocode structure more closely
        """
        if p > n:
            all_partitions.append(print_partition_from_codeword())
        elif p < n:
            # First loop: assign to existing parts
            for i in range(1, m + 1):
                c[p] = i
                SP(m, p + 1)
            
            # Create new part
            c[p] = m + 1
            SP(m + 1, p + 1)
        elif p == n:
            # Last position: can assign to any existing part or create new one
            for i in range(1, m + 2):
                c[p] = i
                all_partitions.append(print_partition_from_codeword())
    
    SP(0, 1)
    
    return all_partitions

def djokic_partitioning(n: int):
    """
    Djokic's algorithm for generating all set partitions of {1, 2, ..., n}
    Returns list of all partitions and their count
    """
    if n <= 0:
        return [], 0
    
    # Initialize variables
    r = 1
    c = [0] * (n + 1)  # c[1] to c[n], 0-indexed but we'll use 1-indexed
    c[1] = 1
    j = 0
    b = [0] * (n + 1)  # backtrack positions
    b[0] = 1
    n1 = n - 1
    
    partitions = []
    
    while True:
        # Inner loop: generate codewords
        while r < n1:
            r = r + 1
            c[r] = 1
            j = j + 1
            b[j] = r
        
        # Generate and process codewords for position n
        for j_val in range(1, n - j + 1):
            c[n] = j_val
            
            # Convert codeword to partition and store it
            partition = codeword_to_partition(c, n)
            partitions.append(partition)
        
        # Backtrack
        r = b[j]
        c[r] = c[r] + 1
        
        if c[r] > r - j:
            j = j - 1
        
        if r == 1:
            break
    
    return partitions
def codeword_to_partition(c: list[int], n: int):
    """
    Convert a codeword to its corresponding set partition
    c[i] indicates which subset element i belongs to
    """
    # Find maximum subset number
    max_subset = max(c[1:n+1])
    
    # Create subsets
    subsets = [[] for _ in range(max_subset)]
    
    for i in range(1, n + 1):
        subsets[c[i] - 1].append(i)
    
    # Remove empty subsets and sort
    partition = [tuple(sorted(subset)) for subset in subsets if subset]
    return tuple(sorted(partition))

hutchinson_times, semba_times, ers_times, djokic_times = [], [], [], []
all_times = [hutchinson_times, semba_times, ers_times, djokic_times]
for i in range(1, 13):
    algorithm_list = [hutchinson_partitions, semba_partition_algorithm, ers_set_partitions, djokic_partitioning]
    for j in range(len(algorithm_list)):
        start = time.process_time()
        partitions = algorithm_list[j](i)
        end = time.process_time()

        elapsed = end - start
        ms = round(elapsed * 1000)
        all_times[j].append(ms)
labels = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12]

# Write CSV
with open("partition_timings.csv", "w", newline="") as csvfile:
    writer = csv.writer(csvfile)

    # Write header
    writer.writerow(["n Values"] + labels)

    # Write rows
    writer.writerow(["Hutchinson"] + hutchinson_times)
    writer.writerow(["Semba"] + semba_times)
    writer.writerow(["Er"] + ers_times)
    writer.writerow(["Djokic"] + djokic_times)

print("Saved timings to partition_timings.csv")
