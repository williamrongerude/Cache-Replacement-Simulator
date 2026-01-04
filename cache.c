#include "cache.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

void cache_init(cache_t *cache, int size, store_t *store, policy_t policy) {
  cache->size = size;
  cache->policy = policy;
  cache->store = store;
  cache->entries = malloc(cache->size * sizeof(entry_t));

  // New cache entries get null pages and no time value
  // until the entry is accessed
  for (int i = 0; i < cache->size; i++) {
    cache->entries[i].page = NULL;
    cache->entries[i].time = 0;
  }
}

void cache_free(cache_t *cache) {
  cache->size = 0;
  cache->policy = 0;
  cache->store = NULL;
  free(cache->entries);
}

// Return the value in memory corresponding to the given memory location.
// This function looks up whether the page exists in the cache first.
// If it does, it retrieves the Page from the cache, and updates the cache,
// and returns the value.
// If the Page is not present, it goes to the store to retrieve the page,
// updates the cache and returns the value.
// The time required for the get is set in the latency pointer.
unsigned char cache_get(cache_t *cache, int memory_location, int *latency) {
  int offset = memory_location % PAGESIZE;
  int pageno = memory_location / PAGESIZE;
  static int time = 0;
  time++;
  page_t *page;
  bool got = false;
  // Cache hit
  for (int i = 0; i < cache->size; i++) {
    if (cache->entries[i].page != NULL) {
      int location = cache->entries[i].page->pageno;
      if (location == pageno) {
        page = cache->entries[i].page;
        got = true;
        if (cache->policy != FIFO) {
          cache->entries[i].time = time;
        }
        break;
      }
    }
  }
  // cache miss
  if (!got) {
    page = store_get(cache->store, memory_location);
    *latency = STORE_LATENCY;

    for (int i = 0; i < cache->size; i++) {
      if (cache->entries[i].page == NULL) {
        cache->entries[i].page = page;
        cache->entries[i].time = time;
        return page->bytes[offset];
      }
    }
    // no empty entry
    // determine which cache entry / page to evict based
    // on policy and insert the memory_location page
    int evicted = 0;

    if (cache->policy == FIFO || cache->policy == LRU || cache->policy == MRU) {
      for (int i = 1; i < cache->size; i++) {
        if (cache->policy == MRU) {
          if (cache->entries[i].time > cache->entries[evicted].time) {
            evicted = i;
          }
        } else if (cache->policy == LRU || cache->policy == FIFO) {
          if (cache->entries[i].time < cache->entries[evicted].time) {
            evicted = i;
          }
        }
      }
    }

    if (cache->policy == RANDOM) {
      evicted = rand() % cache->size;
    }
    cache->entries[evicted].page = page;
    cache->entries[evicted].time = time;
  } else {
    *latency = CACHE_LATENCY;
  }
  return page->bytes[offset];
}
// Return true if the page with page_no is present in the cache
bool cache_contains(cache_t *cache, int page_no) {
  for (int i = 0; i < cache->size; i++) {
    if (cache->entries[i].page != NULL) {
      if (cache->entries[i].page->pageno == page_no) {
        return true;
      }
    }
  }
  return false;
}
