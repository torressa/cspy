# Benchmark Results

## Beasley and Christofides (1989)

### Comparison against `r_c_shortest_paths`

All times are in ms

#### v1.1.0

Average times in milliseconds for 100 repetitions of each instance (CPU time of one thread, from `clock()`).
All the algorithms use their default parameters, unless stated otherwise.
The `v1.0.3` columns are the previous release, benchmarked with the same code and the same settings.

Machine: Intel(R) Core(TM) Ultra 7 155H (22 logical CPUs, up to 4.8 GHz), 62 GB of RAM, Rocky Linux 8.9, GCC 8.5.0 (`-O3`), CMake 3.26, Boost 1.92.0.
Both versions ran one after the other, alone on the machine and pinned to the same fast core.

##### Beasley and Christofides (1989)

Default `both` and `forward` (`fwd`) searches against `r_c_shortest_paths` (`boost`). `best` is the smaller of `both` and `fwd`.

|instance|v1.0.3 both|v1.0.3 fwd|v1.0.3 best|both|fwd|best|boost|best speedup|
|---|---|---|---|---|---|---|---|---|
|1|4.17|3.01|3.01|3|2|2|3.01|1.5x|
|2|4|3|3|3|2|2|3|1.5x|
|3|4|4|4|3|3|3|2.18|1.3x|
|4|4|4|4|3|3|3|2.02|1.3x|
|5|88.18|60.83|60.83|2|1|1|142.47|60.8x|
|6|71.75|46.31|46.31|2|1|1|91.04|46.3x|
|7|41.01|49.43|41.01|31.83|36.78|31.83|60.01|1.3x|
|8|18|15.11|15.11|15.01|11.03|11.03|15.06|1.4x|
|9|1|1|1|1|1|1|1|1.0x|
|10|1|1|1|1|1|1|1|1.0x|
|11|9.33|8.01|8.01|7|5|5|6|1.6x|
|12|9.02|8|8|6|5|5|6|1.6x|
|13|4.04|4|4|3|2|2|3.01|2.0x|
|14|3|2|2|3.04|1.34|1.34|1.01|1.5x|
|15|24|36.07|24|20.03|26.15|20.03|37.7|1.2x|
|16|11.94|10|10|9.02|7.06|7.06|9|1.4x|
|17|36|30.22|30.22|11.02|9|9|36.71|3.4x|
|18|35.14|30.07|30.07|11.06|9.06|9.06|32.26|3.3x|
|19|22|19|19|16|14|14|14.12|1.4x|
|20|21.01|18.04|18.04|15.02|13.09|13.09|14.06|1.4x|
|21|5|54.11|5|4|6|4|65.27|1.2x|
|22|3|25|3|2|5.03|2|22.27|1.5x|
|23|823.89|1600.65|823.89|740.75|1299.81|740.75|5324.75|1.1x|
|24|170.98|209.14|170.98|99.29|101.23|99.29|286.55|1.7x|
|average|58.98|93.42|55.65|42.17|65.23|41.19|257.48|1.4x|

On average the best of the two searches is 1.4x faster than in v1.0.3.

###### Searching in both directions and finding the critical resource (`find_critical_res`)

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
./build -s
cat ../../build_boost/results_boost.txt
cat ../../build_boost/results_both.txt
cat ../../build_boost/results_fwd.txt
```
