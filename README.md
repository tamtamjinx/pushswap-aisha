# Push_swap

This project has been created as part of the 42 curriculum by **tlafi** and **abaninas**.

## Description

**Push_swap** is a sorting project from the 42 curriculum, written in C.

The goal is to sort a sequence of unique integers in ascending order using two stacks (`a` and `b`) and a limited set of stack operations. The program prints the sequence of operations required to sort the numbers.

- Stack A initially contains all the supplied numbers.
- Stack B starts empty.
- The first supplied number is the top of Stack A.
- The final result must have Stack A sorted in ascending order and Stack B empty.

The main objective is to generate a correct sorting sequence while minimizing the number of operations.

Our implementation uses singly linked lists to represent the stacks and supports four sorting strategies: Simple, Medium, Complex, and Adaptive.

## Instructions

### Compilation

```bash
make        # Compile the project
make clean  # Remove object files
make fclean # Remove object files and the executable
make re     # Clean and recompile
```

The project is compiled using:

```bash
cc -Wall -Wextra -Werror
```

### Usage

```bash
./push_swap 4 2 5 1 3
```

The program uses Adaptive mode by default.

You can also select a specific strategy:

```bash
./push_swap --simple 4 2 5 1 3
./push_swap --medium 4 2 5 1 3
./push_swap --complex 4 2 5 1 3
./push_swap --adaptive 4 2 5 1 3
```

### Strategy options

| Flag | Algorithm | Target complexity |
|---|---|---|
| `--simple` | Selection Sort adaptation | O(n²) |
| `--medium` | Chunk-based sorting | O(n√n) |
| `--complex` | Binary LSD Radix Sort | O(n log n) |
| `--adaptive` | Selects an algorithm based on disorder | Depends on selected algorithm |
| No flag | Adaptive (default) | Depends on selected algorithm |

## Input validation and errors

The program validates the supplied arguments before starting the sorting process.

It checks for:

- Invalid characters and malformed integers.
- Values outside the integer range.
- Duplicate numbers.
- Invalid strategy options.
- Missing numbers after an option.

If invalid input is detected, the program prints:

```text
Error
```

The error message is written to standard error (`stderr`).

If no arguments are supplied, the program exits without printing anything.

## Sorting algorithms

### 1. Simple — Selection Sort adaptation

The Simple strategy repeatedly finds the smallest number in Stack A and moves it to Stack B.

The process continues until only three elements remain in Stack A. Those elements are sorted using a dedicated function, and then the elements in Stack B are pushed back to Stack A.

The algorithm also chooses between forward rotation (`ra`) and reverse rotation (`rra`) to move the minimum element to the top using fewer operations.

**Target complexity:** O(n²).

### 2. Medium — Chunk-based sorting

The Medium strategy divides the ranked numbers into smaller groups called chunks.

It pushes elements belonging to the current chunk from Stack A to Stack B, then moves the elements back to Stack A in the appropriate order.

This reduces the number of operations compared with a basic quadratic approach on larger inputs.

**Target complexity:** O(n√n).

### 3. Complex — Binary LSD Radix Sort

The Complex strategy uses Radix Sort to sort the numbers according to their binary representation.

Before sorting, each original number is assigned an index based on its position in ascending order. The smallest number receives index `0`, the next smallest receives index `1`, and so on.

Radix Sort operates on these indexes rather than the original values. This allows the algorithm to handle negative and large integers using a limited range of non-negative indexes.

For each bit position:

- If the current bit is `0`, the element is pushed from Stack A to Stack B using `pb`.
- If the current bit is `1`, Stack A is rotated using `ra`.
- After processing all elements, everything in Stack B is pushed back to Stack A using `pa`.

The process repeats for every required bit, starting with the least significant bit.

**Target complexity:** O(n log n) in terms of sorting passes and stack operations.

### 4. Adaptive — Disorder-based selection

The Adaptive strategy calculates the initial disorder of the input and selects a sorting algorithm based on how unsorted the stack is.

Disorder is calculated using the number of inversions divided by the total number of possible pairs.

The strategy uses the following thresholds:

| Disorder | Selected algorithm |
|---|---|
| Less than 0.2 | Simple |
| 0.2 to less than 0.5 | Medium |
| 0.5 or greater | Complex |

This allows the program to choose an appropriate algorithm based on the input instead of always using the same strategy.

## Stack operations

The program uses the following allowed operations:

| Operation | Effect |
|---|---|
| `sa` | Swap the top two elements of Stack A |
| `sb` | Swap the top two elements of Stack B |
| `ss` | Perform `sa` and `sb` together |
| `pa` | Push the top element of B onto A |
| `pb` | Push the top element of A onto B |
| `ra` | Rotate A: move the top element to the bottom |
| `rb` | Rotate B: move the top element to the bottom |
| `rr` | Perform `ra` and `rb` together |
| `rra` | Reverse-rotate A: move the bottom element to the top |
| `rrb` | Reverse-rotate B: move the bottom element to the top |
| `rrr` | Perform `rra` and `rrb` together |

Each operation prints its instruction to standard output (`stdout`).

## Data structure

Each stack is represented as a singly linked list.

Every node contains:

- **value:** The original integer supplied by the user.
- **next:** A pointer to the next node in the stack.
- **index:** The rank of the original value in ascending order, used by the Complex strategy.

For example, the input:

```text
40 10 90 20
```

Receives the following indexes:

```text
Original values: 40 10 90 20
Indexes:         2  0  3  1
```

Indexing transforms arbitrary signed integers into unique values ranging from `0` to `n - 1`. The original values remain unchanged and travel with their indexes when nodes are moved between stacks.

## Benchmarking

The project includes a `--bench` option for displaying information about the sorting process.

The benchmark output includes:

- Initial disorder.
- Selected sorting strategy.
- Total number of operations.
- Number of operations by instruction type.

Benchmark information is written to standard error (`stderr`), keeping it separate from the sorting instructions printed to standard output.

Example:

```bash
./push_swap --complex --bench 4 2 5 1 3
```

## Performance targets

The subject defines the following operation-count targets for random inputs:

| Input size | Minimum passing target | Good | Excellent |
|---|---:|---:|---:|
| 100 numbers | Fewer than 2,000 | Fewer than 1,500 | Fewer than 700 |
| 500 numbers | Fewer than 12,000 | Fewer than 8,000 | Fewer than 5,500 |

## Testing

The generated operations can be checked using the provided checker, when available.

For example, on a compatible Linux system:

```bash
ARG="4 2 5 1 3"
./push_swap --complex $ARG | ./checker_linux $ARG
```

A successful sort should produce:

```text
OK
```

The number of generated operations can also be counted using:

```bash
ARG="4 2 5 1 3"
./push_swap --complex $ARG | wc -l
```

## Resources

- [Selection Sort](https://medium.com/karuna-sehgal/an-introduction-to-selection-sort-f27ae31317dc)
- [Chunk-based Sorting](https://satyadeepmaheshwari.medium.com/sorting-large-datasets-with-limited-memory-the-chunked-merge-sort-approach-318275275c81)
- [Radix Sort](https://www.youtube.com/watch?v=XiuSW_mEn7g)
- [Big O Notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [Data Structures and Algorithms Slides](https://drive.google.com/drive/folders/1wGLKg0ZWaXxGxPmOLreXgsOy1PWC86Eu)

## AI Usage

AI tools were used as a learning and development aid throughout the project. They helped organize the README, discuss algorithmic approaches, review code logic, identify potential edge cases, and support testing and debugging.

The team studied and adapted the implementations, reviewed the code, and made decisions about the algorithms and project structure.

## Team Contributions

### tlafi

- Implemented argument parsing and input validation, including integer conversion, range checking, and duplicate detection.
- Implemented the Simple strategy using a Selection Sort approach, including minimum-element extraction and sorting the remaining three elements.
- Implemented the Complex strategy using binary LSD Radix Sort.
- Implemented index assignment, converting the original values into unique ranks for Radix Sort.
- Worked on the stack operations implementation, including pointer manipulation and moving nodes between stacks.
- Worked on the main program structure and the integration of the sorting components.
- Reviewed and tested the implemented functions and worked on understanding and handling edge cases.

### abaninas

- Implemented the Medium sorting strategy using a chunk-based approach.
- Implemented the disorder calculation used to measure how unsorted the input is.
- Implemented the Adaptive strategy, selecting the sorting algorithm based on the calculated disorder.
- Implemented the benchmarking functionality and its statistics output.
- Worked on the stack operations implementation together with [Your Name].
- Helped review the project logic, identify errors, and verify that the implementation follows the subject requirements.
- Participated in testing and improving the sorting strategies and overall project performance.

Both team members collaborated on reviewing, testing, debugging, and improving the overall project.
