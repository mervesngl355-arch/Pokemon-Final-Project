# Pokemon Battle Game

A turn-based Pokemon Battle Game developed in C for the Computer Programming III Final Project.

## Project Description

This project is a two-player Pokemon battle game played on a 10x10 grid board. Each player receives 6 randomly selected Pokemon. Players take turns choosing actions such as attacking, changing Pokemon, or moving on the board.

The game continues until one player's entire Pokemon team is defeated.

## Features

- Two-player turn-based battle system.
- Random selection of 6 unique Pokemon for each player.
- 10x10 game board.
- Pokemon movement using Manhattan Distance.
- Physical and Special attack categories.
- Attack range based on move category.
- Pokemon type effectiveness and STAB damage calculation.
- Pokemon switching system.
- HP and battle status tracking.
- Round-by-round battle history.
- Dynamic memory allocation using `malloc`, `realloc`, and `free`.

## Technologies Used

- C Programming Language
- Structures and Enumerations
- Pointers
- Dynamic Memory Allocation
- File Handling
- Arrays
- Functions
- Random Number Generation

## Project Files

| File | Description |
|---|---|
| `main.c` | Main function and game initialization |
| `game.c` | Game logic and battle mechanics |
| `game.h` | Structures, enums, and function declarations |
| `types.txt` | Pokemon type effectiveness data |
| `moves.txt` | Pokemon move information |
| `pokemon.txt` | Pokemon statistics and type data |

## How to Compile

Make sure GCC is installed on your computer.

Open a terminal in the project directory and run:

```bash
gcc -Wall -Werror -Wextra main.c game.c -o project
```

## How to Run

**Windows:**

```bash
project.exe
```

**Linux / macOS:**

```bash
./project
```

Make sure that `types.txt`, `moves.txt`, and `pokemon.txt` are in the same directory as the executable when running the game.

## Gameplay

Each player can choose one of the following actions during their turn:

1. **Attack:** Select one of the available moves to attack the opponent.
2. **Change Pokemon:** Switch to another available Pokemon.
3. **Move:** Change the player's position on the board.

Attack damage depends on Pokemon statistics, move power, type effectiveness, and STAB (Same Type Attack Bonus).

The game ends when all six Pokemon of one player are defeated.

## Memory Management

Dynamic memory allocation is used to store move and Pokemon data. The `realloc()` function is used to manage battle history, and allocated memory is released using `free()`.

## Author

Developed as part of the Computer Programming III Final Project.# Pokemon-Final-Project
Pokemon Battle Game developed in C for the Computer Programming III Final Project.
