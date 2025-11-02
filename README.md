# Pathfinding - Terminal Version

This is a terminal-based **pathfinding** simulation project, where the program calculates and follows the shortest path on a map with obstacles.  

## Game Overview
- The game features **multiple maps** with walls and water blocking the way.  
- The player has a **starting position** on the map.  
- By selecting a destination point, the program calculates the **shortest path** to that location.  
- The player then follows the path step by step, avoiding obstacles.  
- The path is determined by traversing the map, calculating step numbers, and then tracing the optimal route back.  

## How to Use
1. Run the program in your terminal.  
2. Select a destination point on the map.  
3. The program calculates the shortest path around obstacles.  
4. The player follows the path to reach the target.  

## Features
- Multiple maps with walls and water obstacles  
- Shortest path calculation using step numbering  
- Tracing back to follow the optimal path  
- Clear terminal display for easy visualization  

## Requirements
- C compiler (clang recommended for the Makefile)
- **ncurses** library installed  
- Terminal or command-line interface  

## How to Run
```bash
make
./pathfinding <mapname>
# Example:
./pathfinding castle.map
