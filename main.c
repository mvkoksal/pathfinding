#include <ncurses.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

#include "map.h"
#include "movelist.h"
#include "util.h"
#include "main.h"

#define FRAME_RATE 30
// Set the player move speed in steps per second
#define MOVE_SPEED 10
#define UNEXPLORED 99


// Add a coord to the queue.
void queue_add (queue_t *q, coord_t new_coord) {
  q->queue = realloc (q->queue, sizeof(coord_t) * (q->capacity + 1));
  q->queue[q->capacity] = new_coord;
  q->capacity += 1;
}

// Reset the queue.
void queue_reset (queue_t *q) {
  free (q->queue);
  q->queue = NULL;
  q->capacity = 0;
}

// Return true if a coordinate on a map is a valid place to move and if it is unexplored.
bool unexplored_canmove (coord_t next_coord, int *exp_arr, map_t map) {
  int next_coord_i = (next_coord.y*map.width)+next_coord.x;
  if ((exp_arr[next_coord_i] == UNEXPLORED) && (can_move(map, next_coord))) {
    return true;
  } else {
    return false;
  }
}

// Set a queue of coords to explored in the 2D exploration array by marking them as their distance from the origin.
void set_explored (int *exp_arr, int map_width, queue_t *q, int distance) {
  for (int i = 0; i < q->capacity; i++) {
    coord_t coord = q->queue[i];
    exp_arr[(coord.y*map_width)+coord.x] = distance;
  }
}

// Check if the neighbors of the given coord are valid places to move, if so add them to the queue.
void neighbor_check (coord_t current_coord, queue_t *q, int *exp_arr, map_t map) {
  // Calculate the coords of the four neighbors of the given coord
  coord_t east = {current_coord.x+1, current_coord.y};
  coord_t west = {current_coord.x-1, current_coord.y};
  coord_t south = {current_coord.x, current_coord.y+1};
  coord_t north = {current_coord.x, current_coord.y-1};

  if (unexplored_canmove (east, exp_arr, map)) {
    queue_add (q, east);
  }
  if (unexplored_canmove (west, exp_arr, map)) {
    queue_add (q, west);
  }
  if (unexplored_canmove (south, exp_arr, map)) {
    queue_add (q, south);
  }
  if (unexplored_canmove (north, exp_arr, map)) {
    queue_add (q, north);
  }
}

// Take the coords of the current queue and update the queue with their corresponding neighboring coords that are valid places to move.
void neighbor_check_all(queue_t *q, int *exp_arr, map_t map) {
  // Make a copy of the current queue array.
  coord_t *queue_temp = malloc (q->capacity * sizeof(coord_t));
  for (int i=0; i < q->capacity; i++) {
    queue_temp[i] = q->queue[i];
  }
  // Make a copy of the current queue array's capacity.
  int capacity_temp = q->capacity;
  // Reset queue.
  queue_reset(q);
  // Move the frontier of the coords in the current queue forward, updating the queue with the new frontier.
  for (int i=0; i < capacity_temp; i++) {
    neighbor_check(queue_temp[i], q, exp_arr, map);
  }
  free(queue_temp);
}

// Return true if the destination is in the queue.
bool reached_dest (queue_t *q, coord_t dest) {
  for (int i=0; i < q->capacity; i++) {
    if ((q->queue[i].x == dest.x) && (q->queue[i].y == dest.y)) {
      return true;
    }
  }
  return false; 
}

// Find the shortest path to the origin from the current coord, update movelist with this path.
// To find the shortest path, search for the number one less than the total moves made to get to the current coord in coords neighboring it.

void shortest_path (coord_t dest, int *exp_arr, int map_width, movelist_t* moves) {
  // Total moves made to get to the destination.
  int total_moves = exp_arr[dest.y*map_width+dest.x];
  // Loop until the origin is reached.
  for (int i=1; i <= total_moves; i++) {
    if (exp_arr[dest.y*(map_width)+(dest.x+1)] == total_moves-i) {
      // Add the move needed to get to the next coord to the movelist.
      movelist_add_front(moves, DIR_W);
      // Move the destination coord to the next coord.
      dest.x += 1;
    } else if (exp_arr[dest.y*(map_width)+(dest.x-1)] == total_moves-i) {
      movelist_add_front(moves, DIR_E);
      dest.x -= 1;
    } else if (exp_arr[(dest.y+1)*(map_width)+dest.x] == total_moves-i) {
      movelist_add_front(moves, DIR_N);
      dest.y += 1;
    } else if (exp_arr[(dest.y-1)*(map_width)+dest.x] == total_moves-i) {
      movelist_add_front(moves, DIR_S);
      dest.y -= 1;
    }
  }
}

// Find shortest path to destination, update movelist with the necessary moves the player should make.
void plan_route(map_t map, coord_t player, coord_t dest, movelist_t* moves) {

  // Initialize a pointer to a queue.
  queue_t my_queue;
  queue_t* q = &my_queue;
  
  // Initialize a queue.
  q->capacity = 0;
  q->queue = NULL;
  
  // Initialize the 2D exploration array to keep track of the smallest amount of moves to all coordinates on the map.
  // Set all indexes to unexplored.
  int exploration[map.width*map.height];
  for (int i=0; i < map.width*map.height; i++) {
      exploration[i] = UNEXPLORED;
  }
  
  // Add the starting coord to the queue.
  queue_add(q, player);
  // Set the starting coord to explored.
  int player_index = player.y*(map.width)+player.x;
  exploration[player_index] = 0;

  int counter = 1;

  while (1) {
    // Take the coords of the current queue, push the frontier forward 
    // and update the queue with the coords of the pushed frontier.
    neighbor_check_all(q, exploration, map);

    // Break if destination is unreachable and there are no possible moves.
    if (q->capacity == 0) {
      break;
    }
    // Set the coords of the new frontier to explored.
    set_explored (exploration, map.width, q, counter);

    // Break if destination is reached.
    if (reached_dest(q, dest)) {
      break;
    }
    // Increase distance counter.
    counter++;
  }
  // Find the shortest path to the origin from the current coord, update movelist with this path.
  shortest_path (dest, exploration, map.width, moves);
}


int main(int argc, char** argv) {
  // Check for an argument
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <map file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Load a map
  map_t map;
  if (!load_map(argv[1], &map)) {
    fprintf(stderr, "Failed to load map %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Set up ncurses
  initscr();              // Initialize the standard window
  noecho();               // Don't display keys when they are typed
  nodelay(stdscr, true);  // Set up non-blocking input with getch()
  keypad(stdscr, true);   // Allow arrow keys
  curs_set(false);        // Hide the cursor

  // Accept mouse clicks
  mousemask(BUTTON1_CLICKED, NULL);

  // Set up colors for each cell type in the mapp
  start_color();
  init_pair(CELL_BLANK, COLOR_WHITE, COLOR_BLACK);
  init_pair(CELL_GRASS, COLOR_BLACK, COLOR_GREEN);
  init_pair(CELL_WALL, COLOR_BLACK, COLOR_WHITE);
  init_pair(CELL_LAKE, COLOR_BLACK, COLOR_BLUE);

  // Keep track of the player position
  coord_t player = map.start;

  // Keep track of where the current view is
  coord_t viewport = {0, 0};

  // Keep a list of moves
  movelist_t moves;
  movelist_init(&moves);

  // Keep track of how many frames the player must wait before moving again
  size_t frames_until_move = 0;

  // Start the game loop
  bool running = true;
  while (running) {
    // Check for user input
    int input;
    while ((input = getch()) != ERR) {
      if (input == 'q') {
        // Exit when the user types q
        running = false;
      
      } else if (input == KEY_UP) {
        // Clear the move queue and add one move north
        movelist_clear(&moves);
        movelist_add_front(&moves, DIR_N);
      
      } else if (input == KEY_DOWN) {
        // Clear the move queue and add one move south
        movelist_clear(&moves);
        movelist_add_front(&moves, DIR_S);
      
      } else if (input == KEY_LEFT) {
        // Clear the move queue and add one move west
        movelist_clear(&moves);
        movelist_add_front(&moves, DIR_W);

      } else if (input == KEY_RIGHT) {
        // Clear the move queue and add one move east
        movelist_clear(&moves);
        movelist_add_front(&moves, DIR_E);

      } else if (input == KEY_MOUSE) {
        // A mouse click was detected. Get the coordinates
        MEVENT m_event;
        if (getmouse(&m_event) == OK) {
          // Clear the movelist
          movelist_clear(&moves);

          // Calculate the destination the player should move to
          coord_t dest;
          dest.x = m_event.x / 2 + viewport.x;
          dest.y = m_event.y + viewport.y;

          // Plan a route to the destination
          plan_route(map, player, dest, &moves);
        }
      }
    }

    // Is it time to move?
    if (frames_until_move == 0) {
      // Yes. Grab a move if we have one
      dir_t move = movelist_take_front(&moves);
      if (move != EMPTY) {
        // Calculate the next player position
        coord_t next = player;
        if (move == DIR_N) {
          next.y--;
        } else if (move == DIR_E) {
          next.x++;
        } else if (move == DIR_S) {
          next.y++;
        } else if (move == DIR_W) {
          next.x--;
        }

        // Can the player move to the new position?
        if (can_move(map, next)) {
          // Yes. Update the player position.
          player = next;

          // Set a delay before the next move
          frames_until_move = FRAME_RATE / MOVE_SPEED;
        
        } else {
          // Clear the whole movelist when there's a collision
          movelist_clear(&moves);
        }
      }

    } else {
      // No. Decrement the frame count
      frames_until_move--;
    }

    // Display the map and player
    display_map(map, player, &viewport);

    // Display everything
    refresh();

    // Pause to limit frame rate
    sleep_ms(1000 / FRAME_RATE);
  }

  // Shut down
  endwin();

  // Clean up the movelist
  movelist_destroy(&moves);

  // Clean up the map
  free_map(&map);
}