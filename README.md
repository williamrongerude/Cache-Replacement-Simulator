# Cache Simulator

A cache simulator that models how latency changes with certain page replacement policies.

## Build

```bash
make
```

## Usage

```bash
./cache_sim -s 16 -c 4 -p fifo
```

Write a memory address for each line, and press Ctrl+D to signal end of file and check total latency.

```
0
1024
4096
4
5120
```

Output will show total latency for all memory accesses, including cache hits and cache misses.

## Options

- `-s` store size (number of pages in main memory)
- `-c` cache size (number of pages the cache can hold)
- `-p` replacement policy: `fifo`, `lru`, `mru`, `random`