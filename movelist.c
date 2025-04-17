#include "movelist.h"

#include <stdlib.h>
#include <string.h>

// Initialize a movelist. The m parameter points to space that holds a movelist
void movelist_init(movelist_t* m) {
  // TODO
}

// Clean up allocated memory in a movelist.
void movelist_destroy(movelist_t* m) {
  // TODO
}

// Peek at the value at the front of movelist m. Returns EMPTY if the list is empty
dir_t movelist_peek_front(const movelist_t* m) {
  // TODO
  return EMPTY;
}

// Take the value at the front of movelist m. Returns EMPTY if the list is empty
dir_t movelist_take_front(movelist_t* m) {
  // TODO
  return EMPTY;
}

// Peek at the value at the back of movelist m. Returns EMPTY if the list is empty
dir_t movelist_peek_back(const movelist_t* m) {
  // TODO
  return EMPTY;
}


// Take the value at the back of movelist m. Returns EMPTY if the list is empty
dir_t movelist_take_back(movelist_t* m) {
  // TODO
  return EMPTY;
}

// Add a move to the front of movelist m
void movelist_add_front(movelist_t* m, dir_t d) {
  // TODO
}

// Add a move to the back of movelist m
void movelist_add_back(movelist_t* m, dir_t d) {
  // TODO
}

// Empty the movelist m
void movelist_clear(movelist_t* m) {
  // TODO
}
