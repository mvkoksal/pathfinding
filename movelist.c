#include "movelist.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Initialize a movelist. The m parameter points to space that holds a movelist
void movelist_init(movelist_t* m) {
  m->capacity = 0;
  m->moves = NULL;
}

// Clean up allocated memory in a movelist.
void movelist_destroy(movelist_t* m) {
  free (m->moves);
  m->moves = NULL;
  m->capacity = 0;
}

// Peek at the value at the front of movelist m. Returns EMPTY if the list is empty
dir_t movelist_peek_front(const movelist_t* m) {
  if (m->capacity == 0) {
    return EMPTY;
  } else {
    dir_t front_value = m->moves[0];
    return front_value;
  }
}

// Take the value at the front of movelist m. Returns EMPTY if the list is empty
dir_t movelist_take_front(movelist_t* m) {
  if (m->capacity == 0) {
    return EMPTY;
  } else {
    dir_t taken_value = m->moves[0];
    // Move all elements one index to the left.
    for (int i=0; i < (m->capacity-1); i++) {
      m->moves[i] = m->moves[i+1];
    }
    m->moves = realloc(m->moves, (m->capacity-1) * sizeof(dir_t));
    m->capacity -= 1;
    return taken_value;
  }
}

// Peek at the value at the back of movelist m. Returns EMPTY if the list is empty
dir_t movelist_peek_back(const movelist_t* m) {
  if (m->capacity == 0) {
    return EMPTY;
  } else {
    dir_t back_value = m->moves[m->capacity-1];
    return back_value;
  }
}

// Take the value at the back of movelist m. Returns EMPTY if the list is empty
dir_t movelist_take_back(movelist_t* m) {
  if (m->capacity == 0) {
    return EMPTY;
  } else {
    dir_t taken_value = m->moves[m->capacity-1];
    m->moves = realloc(m->moves, (m->capacity-1) * sizeof(dir_t));
    m->capacity -= 1;
    return taken_value;
  }
}

// Add a move to the front of movelist m
void movelist_add_front(movelist_t* m, dir_t d) {
  // Move all elements one index to the right
  m->moves = realloc (m->moves, (m->capacity+1) * sizeof(dir_t));
  for (int i = m->capacity; i > 0; i--) {
    m->moves[i] = m->moves[i-1];
  }
  m->moves[0] = d;
  m->capacity += 1;
}

// Add a move to the back of movelist m
void movelist_add_back(movelist_t* m, dir_t d) {
  m->moves = realloc (m->moves, (m->capacity+1) * sizeof(dir_t));
  m->moves[m->capacity] = d;
  m->capacity += 1;
}

// Empty the movelist m
void movelist_clear(movelist_t* m) {
  free (m->moves);
  m->moves = NULL;
  m->capacity = 0;
}