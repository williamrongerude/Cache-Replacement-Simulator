#include "cache.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv) {
  int total_latency = 0;
  int cachesize = 4;
  int storesize = 16;
  policy_t policy = FIFO;

  // store and cache options must be provided
  if (argc < 2) {
    printf("Usage: ./cache_sim [-s storesize] ");
    printf("[-c cachesize] [-p policy]\n");
    return 0;
  }
  // parse options to build the store, cache and eviction policy
  int opt;
  while ((opt = getopt(argc, argv, "s:c:p:")) != -1) {
    switch (opt) {
    case 's':
      storesize = atoi(optarg);
      break;
    case 'c':
      cachesize = atoi(optarg);
      break;
    case 'p':
      if (strcmp(optarg, "fifo") == 0) {
        policy = FIFO;
      } else if (strcmp(optarg, "lru") == 0) {
        policy = LRU;
      } else if (strcmp(optarg, "mru") == 0) {
        policy = MRU;
      } else if (strcmp(optarg, "random") == 0) {
        policy = RANDOM;
      } else {
        return 0;
      }
      break;
    default:
      printf("Usage: ./cache_sim [-s storesize])");
      printf("[-c cachesize] [-p policy]\n");
      return 0;
    }
  }
  store_t store;
  cache_t cache;
  store_init(&store, storesize);
  cache_init(&cache, cachesize, &store, policy);
  int memory_location;
  int latency;

  // read input memory addresses and try to access from the cache (cache_get)
  while (scanf("%d", &memory_location) == 1) {
    cache_get(&cache, memory_location, &latency);
    total_latency += latency;
  }
  printf("Total latency=%d\n", total_latency);
  cache_free(&cache);
  store_free(&store);
  return 0;
}
