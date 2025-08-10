# set_partitions
Algorithms for Set Partitions

This repository contains the code to benchmark 4 set partitioning algorithms to determine which is the fastest and how this relates to their speeds stated in their respective papers.
Set partitions are just ways to divide a collection into non-overlapping, non-empty subsets. For example, for the set {1, 2, 3}, some valid partitions are: {1}, {2, 3} || {1, 2}, {3} || {1}, {2}, {3}. The number of set partitions for a set of size n is given by the Bell numbers: B(1) = 1, B(2) = 2, B(3) = 5, B(4) = 15, B(5) = 52 … B(10) = 115975. You can see how fast it explodes. By the time we hit 15 elements, we're looking at over 1.3 billion partitions. So the need for efficient algorithms is not just academic - it's essential.

We implemented the following 4 papers:
1. Hutchinson (George Hutchinson. Partioning algorithms for finite sets. Commun. ACM 6, 10 (Oct. 1963), 613–614. https://doi.org/10.1145/367651.367661)
2. Semba (Ichiro Semba. An efficient algorithm for generating all partitions of the set {1, 2,..., n}. Journal of information processing, 7(1), 41-42, 1984. https://ipsj.ixsq.nii.ac.jp/records/59907)
3. Er (M. C. Er. A Fast Algorithm for Generating Set Partitions, The Computer Journal, Volume 31, Issue 3, 1988, Pages 283–284, https://doi.org/10.1093/comjnl/31.3.283)
4. Djokic (B. Djokic, M. Miyakawa, S. Sekiguchi, I. Semba, I. Stojmenovic. Short Note: A Fast Iterative Algorithm for Generating Set Partitions, The Computer Journal, Volume 32, Issue 3, 1989, Pages 281–282, https://doi.org/10.1093/comjnl/32.3.281)

These algorithms were implemented and benchmarked initially in Python and then in C for speed.

This code is primarily for experiments and benchmarking.
