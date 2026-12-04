*This activity has been created as part of the 42 curriculum by ycao, abouabda.*

# push_swap

Sort a pile of integers using two stacks and a tiny set of moves, and print the
moves. Fewer moves = better and that's the whole concept.

## Description

We get a list of distinct integers (stack **a**) and, an inicially-empty, stack **b**. The only allowed moves are:

| move | what it does |
|------|--------------|
| `sa` `sb` `ss` | swap the top two of a / b / both |
| `pa` `pb` | push the top of b onto a / the top of a onto b |
| `ra` `rb` `rr` | rotate up: top element goes to the bottom |
| `rra` `rrb` `rrr` | rotate down: bottom element goes to the top |

`push_swap` prints the list of moves (one per line) that leaves stack `a` sorted
with the smallest number on top.

One important thing worth mentioning is that we don't just sort, we have to
implement **four strategies** and be able to explain their complexity (counted
in push_swap moves not CPU time). So the binary contains:

| strategy | flag | complexity (in moves) | what we used |
|----------|------|-----------------------|--------------|
| Simple | `--simple` | O(n²) | selection sort |
| Medium | `--medium` | O(n√n) | chunk sort (√n chunks) |
| Complex | `--complex` | O(n log n) | LSD radix sort on ranks |
| Adaptive | `--adaptive` (default) | picks one of the above | depends on the disorder |

## Instructions

### Build

```bash
make          # builds ./push_swap
make clean    # removes object files
make fclean   # removes objects and the binary
make re       # fclean + all
```

Compiled with the command : `cc -Wall -Wextra -Werror`.

### Run

```bash
./push_swap [strategy] [--bench] n1 n2 n3 ...
```

- the first number is the **top** of stack a
- `strategy` is one of `--simple`, `--medium`, `--complex`, `--adaptive`
  (adaptive is the default)
- flags go **before** the numbers
- no numbers = no output

```bash
$ ./push_swap 2 1 3 6 5 8
$ ./push_swap --simple 5 4 3 2 1
$ ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
OK
```

### Benchmark mode

Using the flag `--bench` makes you print extra info on **stderr** (stdout stays clean):

```bash
$ ./push_swap --bench 4 67 3 87 23 > /dev/null
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 13
[bench] sa: 0 sb: 0 ss: 0 pa: 5 pb: 5
[bench] ra: 2 rb: 1 rr: 0 rra: 0 rrb: 0 rrr: 0
```

### Errors

Anything invalid prints `Error` on stderr and stops at the parsing phase before any move is printed:

- not an integer (`one`, `1a`, `+`, `-`, empty string)
- outside the `int` range (`2147483648`)
- duplicates (`3 2 3`, and also `0 -0`)
- unknown flag, or two different strategy flags

```bash
$ ./push_swap --adaptive 0 one 2 3
Error
```

### Quick test with the checker

```bash
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | ./checker_linux $ARG      # should print OK
./push_swap $ARG | wc -l                     # number of moves
```

## Algorithms

### First, the disorder

Disorder tells us how far the input is from being perfectly sorted, it is a metric number that has a value between 0 and 1.
Look at every pair `(i, j)` with `i < j`; if `a[i] > a[j]` that pair is a "mistake".

```
disorder = mistakes / total_pairs        total_pairs = n(n-1)/2
```

Sorted = 0, fully reversed = 1, and a random shuffle is around 0.5 (each pair
is wrong half the time). We compute it **once, before any move**
(`compute_disorder`). It costs O(n²) CPU time but **zero moves**, so it doesn't
count in the push_swap model (Yeah that is in the subject).

Examples:

| input | mistakes | disorder |
|-------|----------|----------|
| `1 2 3 5 4` | 1 / 10 | 0.10 |
| `2 1 3 6 5 8` | 2 / 15 | 0.13 |
| `4 67 3 87 23` | 4 / 10 | 0.40 |
| `3 5 1 4 2` | 6 / 10 | 0.60 |
| `5 4 3 2 1` | 10 / 10 | 1.00 |

### 1. Simple: selection sort, O(n²) (`ps_selection_sort.c`)

**Idea:** find the smallest number in `a` then bring it to the top using the shorter
way (`ra` or `rra`), push it to b. Repeat until a is empty. Then `pa` everything
back.

Why is a sorted at the end? b receives numbers smallest first and each new one
lands on top, so b ends up with the *biggest on top*. Popping b back onto a
reverses that, so a ends with the smallest on top.

Functions: `selection_sort`, `find_index_min`, `ra_to_the_top`,
`rra_to_the_top`, `pa_all_b`.

**Example**: `3 5 1 4 2` (14 moves)

```
ra ra pb      a=[4 2 3 5]  b=[1]          1 was at index 2 -> 2 ra, then pb
ra pb         a=[3 5 4]    b=[2 1]        2 -> 1 ra, pb
pb            a=[5 4]      b=[3 2 1]      3 is already on top
ra pb         a=[5]        b=[4 3 2 1]
pb            a=[]         b=[5 4 3 2 1]
pa x5         a=[1 2 3 4 5]
```

**Complexity:** each round costs at most n/2 rotations (cause we pick the shorter
direction) plus 1 `pb`, and there are n rounds, then n `pa`.
Total ≤ n²/4 + 2n = **O(n²)** moves. Extra memory: O(1) (just the two stacks).

Honest note: it does the same amount of work even if the input is almost
sorted, it doesn't "see" the order. It's simple and fine for small or nearly
sorted inputs, that's why it's used for low disorder.

### 2. Medium: chunk sort, O(n√n) (`ps_chunk_sort.c`, `ps_chunk_sort2.c`)

**Idea:** first replace every number by its **rank**, given that 0 = smallest, n-1 = biggest, so we only think about the ranks when we are sorting. Then cut the ranks into nearly √n chunks of size `s = ⌈√n⌉` (`get_chunk_size`) to reduce the number of numbers we are dealing with each time.

1. **a → b:** for chunk 0, then chunk 1, ... : rotate `a` until the top
   belongs to the current chunk, `pb` it. Repeat until the chunk is fully in b.
   Since later chunks land on top, b ends up as: biggest chunk on top, smallest
   at the bottom, each chunk unordered inside.
2. **b → a:** n times: find the biggest number in b, rotate b the short way
   (`rb` / `rrb`) to bring it up, `pa`.

Functions: `chunk_sort`, `put_a_to_b`, `push_chunk`, `handle_top_num`,
`put_b_back_a`, `get_chunk_size`, `find_index_max`, `rb_to_the_top`,
`rrb_to_the_top`.

**Example**: `7 3 9 1 5 8 2 6 4` (n = 9, so chunks of 3 = values 1-3, 4-6,
7-9), 31 moves

```
phase 1 (a -> b), 15 moves:
  chunk 1-3 :  ra pb ra pb ra ra pb          b=[2 1 3]
  chunk 4-6 :  pb pb ra ra pb                b=[5 4 6 2 1 3]
  chunk 7-9 :  pb pb pb                      b=[9 7 8 5 4 6 2 1 3]  a is empty

phase 2 (b -> a), 16 moves, always grab the max of b:
  pa            a=[9]
  rb pa         a=[8 9]            8 was 1 step down
  rrb pa        a=[7 8 9]          7 was at the bottom, rrb brings it up
  rb rb pa      a=[6 7 8 9]
  rrb rrb pa    a=[5 6 7 8 9]
  pa            a=[4 5 6 7 8 9]
  rrb pa pa pa  a=[1 2 3 4 5 6 7 8 9]
```

**Complexity:**

- Phase 1: for each chunk one pass through a is enough (we only use `ra`), so
  ≤ |a| `ra` + s `pb`. With about √n chunks that's ≤ √n · n + n = O(n√n).
- Phase 2: the rotations in phase 2 never change the *cyclic order* of b, only
  where "the top" is. The biggest remaining number is always inside the window
  of the chunk we're currently emptying, which has at most s elements, so it is
  at most s steps from the top (in one direction or the other). That's ≤ s + 1
  moves per number, n numbers: O(n√n).

Total **O(n√n)** moves. Memory: the two stacks, plus two rank arrays of size n
in our code (O(n)).

### 3. Complex: radix sort, O(n log n) (`ps_radix_sort.c`)

**Idea:** LSD radix sort, but it uses the **ranks** too (so negative numbers and big
gaps don't matter). For each bit, starting from the lowest one:

- look at the top of a: bit = 0 → `pb`, bit = 1 → `ra`
- when all n numbers were looked at, `pa` everything from b back to a

It is stable (numbers keep their relative order inside each group), and that's
exactly what makes LSD radix work: after sorting by bit 0, then bit 1, ... up
to the highest bit, everything is sorted.

Functions: `radix_sort`, `radix_pass`, `handle_top_num`, `put_b_back_a`,
`get_max_bits`, `fill_rank_num_a`, `get_rank`.

**Example**: `5 3 2 4 1`, ranks are `4 2 1 3 0`, need 3 bits (25 moves)

```
pass on bit 0:  pb pb ra ra pb   then pa pa pa    ranks in a: 4 2 0 1 3
pass on bit 1:  pb ra pb pb ra   then pa pa pa    ranks in a: 4 0 1 2 3
pass on bit 2:  ra pb pb pb pb   then pa pa pa pa ranks in a: 0 1 2 3 4  -> sorted
```

Look at the first pass: ranks with bit 0 = 0 are 4, 2, 0 (they go to b), ranks
with bit 0 = 1 are 1, 3 (they stay in a). After the `pa`s the zeros are back on
top *in the same order as before* (4, 2, 0), followed by the ones (1, 3).

**Complexity:** the number of bits is ⌈log₂ n⌉. Each pass does n moves
(`pb` or `ra`) plus at most n `pa`, so ≤ 2n per pass:
≤ 2n⌈log₂ n⌉ = **O(n log n)** moves. Memory: O(n) (stacks + rank arrays).

### 4. Adaptive: pick the strategy from the disorder

```
disorder < 0.2          ->  selection sort   O(n²)
0.2 <= disorder < 0.5   ->  chunk sort       O(n√n)
disorder >= 0.5         ->  radix sort       O(n log n)
```

The thresholds are the ones fixed by the subject. Our reasoning for the
mapping:

- **< 0.2, almost sorted:** few pairs are wrong, so the numbers are close to
  where they belong. The "grab the minimum with the shortest rotation" trick is
  cheap and has no setup cost (no ranks, no extra arrays).
- **0.2 to 0.5, half messy:** too messy for the simple approach (its cost grows
  with n²), but not as bad as a random shuffle, so the √n chunks do a good job
  with fewer moves than radix on mid-size inputs.
- **>= 0.5, as messy as random or worse:** a random shuffle has a disorder of
  about 0.5. Radix doesn't care about the initial order, its cost is always the
  same ~n log n, and that's the best bound we have for this case.

The upper bounds are the ones proved above, each regime uses its own algorithm:

| regime | algorithm | moves (upper bound) | extra space |
|--------|-----------|---------------------|-------------|
| disorder < 0.2 | selection | ≤ n²/4 + 2n = O(n²) | O(1) |
| 0.2 ≤ disorder < 0.5 | chunk | O(n√n) | O(n) rank arrays |
| disorder ≥ 0.5 | radix | ≤ 2ni ⌈log₂ n⌉ = O(n log n) | O(n) rank arrays |

Computing the disorder uses no push_swap move, so it doesn't change these
bounds. In the model, the memory is just stack a + stack b = n elements.

Examples of what adaptive picks:

| input | disorder | strategy |
|-------|----------|----------|
| `2 1 3 6 5 8` | 0.13 | selection (simple) |
| `4 67 3 87 23` | 0.40 | chunk (medium) |
| `5 4 3 2 1` | 1.00 | radix (complex) |

### Small stacks

`sort_2` ... `sort_5` (`ps_sort.c`) are hardcoded helpers for 2 to 5 numbers
(`sort_3` handles the 5 possible mixed-up cases by hand, `sort_4` and `sort_5`
push the minimum to b, sort what is left, and push it back).

## Project layout

| file | what is inside |
|------|----------------|
| `ps_main.c` | `main`, error printing, dispatch |
| `ps_parse_flags.c` | reads `--simple`, `--medium`, `--complex`, `--adaptive`, `--bench` |
| `ps_parsing.c` | checks and converts the numbers (integer, range, duplicates) |
| `ps_operations*.c`, `ps_helpers.c` | the 11 moves and the low-level stack functions |
| `ps_compute_disorder.c` | the disorder metric |
| `ps_selection_sort.c` | simple strategy |
| `ps_chunk_sort*.c` | medium strategy |
| `ps_radix_sort.c`, `ps_helpers2.c` | complex strategy and the rank helpers |
| `ps_adaptive.c` | adaptive strategy |
| `ps_sort.c` | hardcoded sorts for 2 to 5 numbers |
| `push_swap.h` | prototypes and the `t_config` / `t_ctx` structs |
| `ft_*.c`, `printf_helpers*.c` | our own libft and printf pieces |

Technical choices worth knowing:

- **No globals** (forbidden). The chosen strategy and the bench flag live in a
  `t_config` struct, and the sorting helpers share their state through a
  `t_ctx` struct (both stacks, both sizes, both rank arrays). That also keeps
  every function under the Norm's 4-parameter limit.
- **Stacks are plain `long` arrays** with a separate size, index 0 = top. Both
  arrays are allocated with room for *all* n numbers, so a push can never
  overflow (a number is always in exactly one of the two stacks).
- **Everything is validated before the first move is printed**, so an error
  never leaves half a list of moves on stdout.

## Benchmarks

Measured with one random run each (numbers vary a bit from run to run), moves
counted with `wc -l` and checked with our own simulator:

| n | selection | chunk | radix |
|---|-----------|-------|-------|
| 100 | ~1500 | ~800 | ~1080 |
| 500 | ~33000 | ~8000 | ~6800 |

Targets from the subject: 100 numbers under 700 = excellent, 500 numbers under
5500 = excellent.

## Contributions

- **ycao:** selection, chunk, radix, disorder, parsing, nagging
- **abouabda:** flags, bench, README, parsing, cleaning/reformating, !(precrastinating)

## Resources

- 42 subject: *Push_swap* 
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort) (Wikipedia)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort) (Wikipedia)
- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation) (Wikipedia)

### How we used AI

In this project, artificial intelligence tools were used as an aid for writing auxiliary scripts—specifically for test automation and debugging. All the code was created by us and underwent our personal review: We studied and tested it, and verified its correctness in accordance with École 42 standards