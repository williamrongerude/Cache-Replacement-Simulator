#include "store.h"
#include <stdlib.h>
#include <string.h>

// Initialize a memory store with the given number of pages
void store_init(store_t *store, int numpages) {
  // RAM abstraction
  // Memory for the pages is allocated and is set with
  // unique page numbers in the store
  // Each page is initially set to 0
  // We initialize the pages in the store so they
  // can be read into a cache entry
  store->numpages = numpages;
  store->pages = malloc(sizeof(page_t) * numpages);

  for (int i = 0; i < numpages; i++) {
    store->pages[i].pageno = i;
    memset(store->pages[i].bytes, 0, PAGESIZE);
  }
}
// Free the memory allocated for the store
void store_free(store_t *store) {
  free(store->pages);
  store->pages = NULL;
  store->numpages = 0;
}
// Return the page corresponding to the given memory location
page_t *store_get(store_t *store, int location) {
  int pageno = location / PAGESIZE;
  return &store->pages[pageno];
}
