# Benchmark Results

## Beasley and Christofides (1989)

### Comparison against `r_c_shortest_paths`

All times are in ms

#### v1.1.0

Average times in milliseconds for 100 repetitions of each instance (CPU time of one thread, from `clock()`, **not rounded**).
All the algorithms use their default parameters, unless stated otherwise.

Machine: Intel(R) Core(TM) Ultra 7 155H (22 logical CPUs, up to 4.8 GHz), 62 GB of RAM, Rocky Linux 8.9, CMake 3.26, Boost 1.92.0.
cspy and Boost are compiled with GCC 8.5.0 (`-O3`), PathWyse with GCC 15.2 (`-O3`, it needs C++20).
All the columns ran one after the other, alone on the machine and pinned to the same core.

What is timed (the same for all the solvers): the solve, not the construction of the input.

- cspy: `run()` (graph already loaded).
- `r_c_shortest_paths`: the call (graph already loaded).
- PathWyse: `setupAlgorithms()` (includes preprocessing) and `solve()` (problem already read).

The cost found is checked against the known optimum for every instance and repetition.

##### Beasley and Christofides (1989)

Default `both` and `forward` (`fwd`) searches against `r_c_shortest_paths`
(`boost`) and PathWyse (`pathwyse`, default parameters, except for `verbosity =
0`, `problem/decimal_digits = 0` since the costs are integers and no
parallelism).  `best` is the smaller of `both` and `fwd`. In instance 14 there
is no feasible path.

|instance|both|fwd|best|boost|pathwyse|
|---|---|---|---|---|---|
|1|1.04|0.79|0.79|1.22|0.56|
|2|1|0.74|0.74|1.19|0.51|
|3|1.18|0.95|0.95|0.88|0.62|
|4|1.17|0.95|0.95|0.82|0.55|
|5|0.55|0.41|0.41|63.13|30.15|
|6|0.84|0.4|0.4|40.1|22.73|
|7|14.43|16.5|14.43|26.36|33.36|
|8|6.55|4.92|4.92|6.27|11.83|
|9|0.08|0.09|0.08|0.06|0.13|
|10|0.09|0.06|0.06|0.04|0.12|
|11|2.77|2.12|2.12|2.29|1.81|
|12|2.54|2.11|2.11|2.27|1.77|
|13|1.12|0.77|0.77|1.08|1.04|
|14|0.97|0.46|0.46|0.43|0.71|
|15|9.07|11.75|9.07|16.49|23.35|
|16|4.01|3.14|3.14|3.83|8.16|
|17|4.79|3.68|3.68|15.42|8.22|
|18|4.52|3.66|3.66|13.96|7.9|
|19|6.75|5.87|5.87|6.12|4.74|
|20|6.6|5.72|5.72|5.86|4.26|
|21|1.44|2.53|1.44|29|2.28|
|22|0.79|2.17|0.79|9.73|1.32|
|23|355.67|785.28|355.67|4516.55|498.54|
|24|44.17|48.16|44.17|147.74|122.37|
|average|19.67|37.63|19.27|204.62|32.79|

###### Searching in both directions and finding the critical resource (`find_critical_res`)

_Measured with the previous (rounded) timer, see the note above; the `v1.0.3` and `v1.1.0` columns are comparable with each other only._

|instance|v1.0.3|both + find_critical_res|speedup|
|---|---|---|---|
|1|10.08|8.03|1.3x|
|2|9.77|8|1.2x|
|3|4.96|3|1.7x|
|4|4|3.02|1.3x|
|5|171.82|72.86|2.4x|
|6|141.1|73.1|1.9x|
|7|44.18|37|1.2x|
|8|48.68|34.01|1.4x|
|9|22.9|22.14|1.0x|
|10|23.02|22.1|1.0x|
|11|10.01|7.02|1.4x|
|12|10|7|1.4x|
|13|397.67|388.63|1.0x|
|14|396.91|404.67|1.0x|
|15|34.53|28.13|1.2x|
|16|16.1|14.11|1.1x|
|17|369.87|359.96|1.0x|
|18|370.45|340.69|1.1x|
|19|23.09|17|1.4x|
|20|22.02|17.06|1.3x|
|21|3371.23|3288.95|1.0x|
|22|3336.02|3279.14|1.0x|
|23|642.22|245.7|2.6x|
|24|138.09|32.08|4.3x|
|average|400.78|363.06|1.1x|

###### Forward search with bounds pruning

_Measured with the previous (rounded) timer, see the note above; the `v1.0.3` and `v1.1.0` columns are comparable with each other only._

Bounds pruning is now on by default, and it was fixed: v1.0.3 returned a wrong cost for instances 5, 6, 13 so no time is reported for them.

|instance|v1.0.3|fwd + bounds pruning|speedup|
|---|---|---|---|
|1|3|2.01|1.5x|
|2|3|2|1.5x|
|3|4|3|1.3x|
|4|4|3|1.3x|
|5|wrong cost|1|-|
|6|wrong cost|1|-|
|7|37.44|36.52|1.0x|
|8|14.01|11.01|1.3x|
|9|1|1|1.0x|
|10|1|1|1.0x|
|11|6.01|5|1.2x|
|12|6.01|5|1.2x|
|13|wrong cost|2|-|
|14|2|1.28|1.6x|
|15|26.06|26.22|1.0x|
|16|9|7|1.3x|
|17|11|9|1.2x|
|18|11.05|9.01|1.2x|
|19|18.19|14|1.3x|
|20|18|13.09|1.4x|
|21|7.15|6|1.2x|
|22|7.05|5.01|1.4x|
|23|1116.28|1294.55|0.9x|
|24|87.36|101.79|0.9x|
|average (21 instances where v1.0.3 is correct)|66.31|74.12|0.9x|


#### v1.0.1

instance | both | fwd | best | boost
-- | -- | -- | -- | --
1 | 6 | 5 | 5 | 5
2 | 6 | 5 | 5 | 4
3 | 6 | 5 | 5 | 2
4 | 6 | 5 | 5 | 2
5 | 119 | 79 | 79 | 120
6 | 94 | 63 | 63 | 79
7 | 57 | 68 | 57 | 50
8 | 26 | 22 | 22 | 14
9 | 1 | 1 | 1 | 1
10 | 1 | 1 | 1 | 1
11 | 14 | 12 | 12 | 6
12 | 14 | 11 | 11 | 6
13 | 6 | 6 | 6 | 3
14 | 5 | 3 | 3 | 1
15 | 35 | 52 | 35 | 36
16 | 17 | 16 | 16 | 10
17 | 52 | 45 | 45 | 39
18 | 52 | 45 | 45 | 33
19 | 32 | 28 | 28 | 15
20 | 30 | 27 | 27 | 13
21 | 6 | 77 | 6 | 60
22 | 4 | 39 | 4 | 23
23 | 1148 | 2268 | 1148 | 4629
24 | 240 | 291 | 240 | 330
average | 82.38 | 132.25 | 77.875 | 228.42

### Replicate results

```bash
cd tools/dev/
./build -s    # cspy and boost -> ../../build_boost/results_{both,fwd,boost}.txt
./build -w    # cspy and PathWyse -> ../../build_pathwyse/results_{both,fwd,pathwyse}.txt
```

The benchmark tests read the instances from `/root/benchmarks/` and write the results to `/root/build/`, i.e. they are meant to run inside
the docker container. PathWyse (GPLv3) is not distributed with cspy: CMake fetches and builds it from source at a pinned
commit (needs a C++20 compiler, the container has one).

The PathWyse benchmark is `test/cc/test_benchmarks_pathwyse.cc`; it converts the instances to the PathWyse format itself.
