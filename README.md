# MPI Programming

This repository contains my implementation of a custom `YOUR_Reduce` function for the **Introduction to Big Data Systems** course at **Tsinghua University**.  
The goal is to implement MPI reduction **without using `MPI_Reduce`**, relying only on point-to-point communication primitives (`MPI_Send`, `MPI_Recv`, `MPI_Isend`, `MPI_Irecv`, `MPI_Sendrecv`).

The program supports **NP = 2** and **NP = 4** processes, and handles problem sizes from **1 element up to 268,435,456 integers**.


## Implementation Details

### Case NP = 2

**Process 1 → Process 0:**

- Process 1 sends its array to Process 0.  
- Process 0 receives the array and performs **element-wise addition** into `recvbuf`.

This is a simple **centralized reduction** pattern.

---

### Case NP = 4

A **tree-based reduction** pattern is used to reduce communication time.

#### Stage 1:
    P1 --> P0      (pair 1)
    P3 --> P2      (pair 2)

#### Stage 2:
    P2 --> P0

Steps:
- P1 sends → P0, and P3 sends → P2 (in parallel).
- P0 and P2 locally sum the received data with their own.
- P2 sends its partially aggregated data → P0.
- P0 performs the final element-wise addition.
- This reduces the communication depth from 3 steps to 2.

### Parallelized Version (Bonus)
The element-wise addition loops are parallelized using **OpenMP**:


## Results and Analysis
### Performance comparison between MPI_Reduce and YOUR_Reduce for 4 nodes
| Data (int)    | MPI_Reduce (µs) | YOUR_Reduce (µs) | Speedup (x) |
|--------------:|----------------:|-----------------:|------------:|
| 65,536        | 1,645           | 829              | 1.98×       |
| 1,048,576     | 13,395          | 8,947            | 1.50×       |
| 16,777,216    | 147,270         | 100,489          | 1.47×       |
| 268,435,456   | 2,258,593       | 1,479,252        | 1.53×       |

### Performance comparison between MPI_Reduce and YOUR_Reduce for 2 nodes

| Data (int)    | MPI_Reduce (µs) | YOUR_Reduce (µs) | Speedup (x) |
|--------------:|----------------:|-----------------:|------------:|
| 65,536        | 582             | 353              | 1.65×       |
| 1,048,576     | 6,800           | 5,757            | 1.18×       |
| 16,777,216    | 76,137          | 51,570           | 1.48×       |
| 268,435,456   | 1,121,502       | 728,537          | 1.54×       |

### Performance of multi-threaded YOUR_Reduce (with Parallelization) vs MPI_Reduce for 256M elements
| Nodes | Threads | MPI_Reduce (µs) | YOUR_Reduce (µs) | Speed-up (x) |
|------:|--------:|----------------:|-----------------:|-------------:|
| 2     | 1       | 1,108,450       | 702,934          | 1.58×        |
| 2     | 2       | 1,112,984       | 612,143          | 1.82×        |
| 2     | 3       | 1,109,362       | 573,822          | 1.93×        |
| 2     | 4       | 1,109,759       | 596,774          | 1.86×        |
| 4     | 1       | 2,260,411       | 1,440,423        | 1.57×        |
| 4     | 2       | 2,253,816       | 1,423,184        | 1.58×        |
| 4     | 3       | 2,248,267       | 1,452,770        | 1.55×        |
| 4     | 4       | 2,244,468       | 1,440,003        | 1.56×        |



## Environment

The assignment is tested on the Tsinghua course cluster:

- **C++ compiler:** g++ 9.3.0  
- **MPI version:** Open MPI 4.0.3  
- **Cluster execution:** via `srun`  

To compile, you must load the MPI environment and simply run:

```bash
make

