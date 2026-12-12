# so_long

A small 2D game written in C with MiniLibX. It is a 42 curriculum project. You move a character around a map, collect all the potions and leave through the door.

![Gameplay](images/so_long_demo.gif)

## Screenshots

<p>
  <img src="images/so_long_start.png" width="49%" alt="Start of the game">
  <img src="images/so_long_collecting.png" width="49%" alt="Collecting potions">
</p>

## How to play

- Move with `W` `A` `S` `D`
- Collect every potion, then walk to the door
- Quit with `ESC` or the window close button
- The number of steps is printed in the terminal

## Features

- Reads the map from a `.ber` file
- Checks the map before the game starts: it must be a rectangle, closed by walls, with exactly one player, one exit and at least one potion
- Uses a flood fill from the player's position to check the map
- Prints `Error` and a message if the arguments, the file or the map are wrong
- Pixel art sprites for the floor, walls, character, potions and door
- Step counter

## Map format

| Character | Meaning |
|-----------|---------|
| `1` | Wall |
| `0` | Empty floor |
| `P` | Player start |
| `C` | Potion (collectible) |
| `E` | Exit door |

Example: `maps/map.ber`

## Build and run

You need Linux, `gcc`, `make` and the X11 development libraries:

```
sudo apt install gcc make libx11-dev libxext-dev libbsd-dev zlib1g-dev
```

Then:

```
make
./so_long maps/map.ber
```

## Project structure

```
so_long_ecole/
├── Makefile
├── maps/          # example map
├── pixel/         # sprites
├── source/        # game code
│   ├── so_long.c      # entry point
│   ├── read.c         # reads the map file
│   ├── check.c        # map checks and flood fill
│   ├── error_check.c  # error handling
│   ├── game.c         # window and game setup
│   ├── render.c       # draws the map
│   ├── cont_player.c  # keys and player movement
│   └── so_long.h
└── lib/           # libft and MiniLibX
```
