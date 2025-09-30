# 🤖 Robot in Knossos - Maze Game

An interactive C++ console game where a robot must navigate through a dynamically generated labyrinth while avoiding the Minotaur and collecting special items to aid in the escape.

## 📑 Table of Contents

- [Overview](#overview)
- [The Legend](#the-legend)
- [Game Features](#game-features)
- [Technical Implementation](#technical-implementation)
- [Installation](#installation)
- [Usage](#usage)
- [Game Mechanics](#game-mechanics)
  - [Movement](#movement)
  - [Special Items](#special-items)
  - [The Minotaur](#the-minotaur)
- [Algorithm Details](#algorithm-details)
- [Performance](#performance)
- [Technical Requirements](#technical-requirements)
- [License](#license)

## 🎯 Overview

Robot in Knossos is an interactive console-based game implemented in C++ that combines elements of strategy, randomness, and real-time interaction. The player controls a robot navigating through a procedurally generated maze while avoiding the mythical Minotaur and collecting special items with unique abilities.

## 🏛️ The Legend

The labyrinth of Knossos on the island of Crete was an infamous structure of Minoan civilization created by one of the greatest inventors from ancient myths - Daedalus. This labyrinth was an impossible mission for ordinary people of that time, and according to legend, many perished within its walls. An additional challenge was the mythical creature, the Minotaur, who wandered the labyrinth and posed a deadly threat to all who attempted to find the exit.

In this project, you'll use programming skills to create Theseus's robot that can successfully find the exit in such a labyrinth.

## ✨ Game Features

- **Dynamic Maze Generation** → Procedurally generated labyrinths using Randomized Prim's Algorithm
- **Configurable Dimensions** → Minimum 15x15, scalable to any size via command-line arguments
- **Interactive Robot Control** → Keyboard movement through the console interface
- **Enemy** → Minotaur with random movement and chase behavior
- **Special Power-Ups** → Four unique items with time-limited effects (3 turns each)
- **Fog of War** → Limited visibility mode that restricts view to 3x3 area
- **Real-time Rendering** → ANSI escape sequences for smooth console updates
- **Game State Persistence** → Automatic saving of final game state to timestamped files
- **Performance Metrics** → Built-in maze generation time measurement

## 🛠️ Technical Implementation

### Key Technologies

- **Language:** C++
- **Paradigm:** Object-Oriented Programming
- **Algorithm:** Randomized Prim's Algorithm for maze generation
- **Data Structures:** std::vector for efficient maze storage
- **UI:** ANSI escape sequences for console manipulation

### Core Components

- **Labyrinth Class** → Maze generation and state management
- **Game Class** → Game flow control and user interaction
- **Item Hierarchy** → Polymorphic special items system
- **Movement System** → Robot and Minotaur pathfinding

## 🚀 Installation

### Prerequisites

- C++11 or higher
- GCC/Clang compiler or MSVC
- Terminal with ANSI escape sequence support

### Build Instructions

```bash
# Clone the repository
git clone https://github.com/re-pixel/maze-game.git
cd maze-game

# Compile the project
g++ -std=c++11 -o maze_game main.cpp labyrinth.cpp game.cpp items.cpp -O2

```

## 🎮 Usage

### Running the Game

```bash
# Basic usage with default settings (15x15 maze, 5 items)
./maze_game

# Custom maze dimensions and item count
./maze_game <width> <height> <num_items>

# Example: 30x30 maze with 12 items
./maze_game 30 30 12
```

### Command-Line Arguments

| Argument | Description | Default | Minimum |
|----------|-------------|---------|---------|
| width | Maze width | 15 | 15 |
| height | Maze height | 15 | 15 |
| num_items | Number of special items | 5 | 0 |

## 🕹️ Game Mechanics

### Movement

Control the robot using keyboard commands:
   
- **⬆️** → Move up
- **⬅️** → Move left
- **⬇️** → Move down
- **➡️** → Move right
- **Q** → Quit game

The robot cannot pass through walls unless the **Hammer** item is active.

### Special Items

Each item lasts for **3 turns** after activation:

| Item | Symbol | Effect |
|------|--------|--------|
| **Fog of War** | 🌫️ | Restricts visibility to 3x3 area around robot |
| **Sword** | ⚔️ | Allows robot to destroy the Minotaur on contact |
| **Shield** | 🛡️ | Deflects Minotaur away on contact |
| **Hammer** | 🔨 | Enables passage through interior walls |

Items are randomly placed throughout the maze and are collected automatically when the robot moves over them.

### The Minotaur

The Minotaur has two behavioral modes:

1. **Patrol Mode** → Moves randomly when robot is far away
2. **Chase Mode** → Actively pursues robot when in close range

**Game Over Conditions:**
- Robot reaches the exit → **Victory!**
- Minotaur catches robot (without Shield) → **Defeat**
- Player quits → Game state saved



## 🧮 Algorithm Details

### Maze Generation - Randomized Prim's Algorithm

The maze is generated using a modified Randomized Prim's Algorithm:

1. Start with a grid of walls
2. Choose a random cell as the starting point
3. Add neighboring walls to a frontier list
4. Randomly select a wall from the frontier
5. If the wall connects to an unvisited cell, make it a passage
6. Repeat until all cells are connected

**Advantages:**
- Guarantees connectivity (path from entrance to exit always exists)
- Creates balanced mazes with good branching
- Efficient implementation
- Natural randomization

### Collision Detection

- Grid-based collision using 2D coordinate system
- Wall detection prevents invalid movements
- Minotaur detection with shield/sword interaction logic

### Effect Management

- Turn-based counter system
- Each player move decrements all active effects
- Automatic deactivation after 3 turns

## ⚡ Performance

Performance measurements on standard hardware:

| Maze Size | Generation Time | Memory Usage |
|-----------|----------------|--------------|
| 15x15 | ~11ms | Minimal |
| 30x30 | ~113ms | Low |
| 50x50 | ~535ms | Moderate |
| 100x100 | ~4260ms | Higher |

**Optimizations:**
- ANSI escape sequences for selective screen updates
- Vector-based storage for efficient memory management
- Iterative algorithm implementation where possible
- Smart cursor positioning to avoid full screen refreshes

## 💻 Technical Requirements

### Code Standards

- Modern C++ practices
- Proper memory management (no memory leaks)
- Modular class architecture
- Clear separation of concerns
- Comprehensive error handling

## 📄 License

This project is developed as part of the Object-Oriented Programming course at the Faculty of Technical Sciences, University of Novi Sad.

**Student:** Relja Brdar  
**Index:** SV30/2023  
**Course:** Object-Oriented Programming  
**Date:** July 2025

---

## 🎓 Academic Context

This project was developed as an examination assignment for the Object-Oriented Programming course. It demonstrates practical application of:

- Object-oriented design principles
- Algorithm implementation and analysis
- Dynamic memory management
- User interface design
- Software testing methodologies
- Performance optimization techniques
