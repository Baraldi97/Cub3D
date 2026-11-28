*This project was created as part of the 42 curriculum by rcosta, bdavid-b.*

# cub3D

## Description

cub3D is a small raycasting engine written in C with the MiniLibX graphics
library, inspired by Wolfenstein 3D. It reads a scene description from a
`.cub` file and renders a first-person view of a maze: textured walls that
depend on the direction they face, a solid floor and ceiling color, and a
player who can walk and look around in real time.

The goal of the project is to learn the basics of computer graphics without a
3D library: casting one ray per screen column, finding where it hits a wall on
a 2D grid, and turning that distance into the height of a vertical stripe on
the screen. The other half of the work is robust input handling: the program
must reject any malformed scene with a clear error instead of crashing.

The work was split in two halves that meet in a single function:

- **Rendering engine** (rcosta): window and image buffer, DDA raycasting,
  wall textures, floor and ceiling, keyboard events, movement with collision,
  and clean shutdown.
- **Parser** (bdavid-b): reading and validating the `.cub` file (the six
  elements, RGB colors, texture paths, map characters, a single player spawn,
  and a map closed by walls).
- **Shared**: `parse_scene`, the bridge between the two halves, the Makefile,
  memory management and the Norm.

### Features

- 1280 x 720 window, one ray per column, distance corrected for the fisheye
  effect.
- Four wall textures chosen by the face that was hit (`NO`, `SO`, `WE`, `EA`).
- Floor and ceiling colors from the `F` and `C` lines.
- `W` `A` `S` `D` to move, left and right arrows to look around. Movement is
  continuous while a key is held and scaled by the frame time, so speed does
  not depend on the machine.
- Collision with walls, with a small margin so the camera never enters a wall.
- `ESC` or the window's close button exit cleanly, freeing everything.
- Every invalid scene prints `Error` followed by an explicit message and exits
  without leaks.

## Instructions

### Requirements

Linux with the X11 development files. On Debian or Ubuntu:

```bash
sudo apt-get install gcc make xorg libxext-dev libbsd-dev
```

The project's own `libft` is in `libft/`. The MiniLibX is not included in
this repository: download it into `minilibx-linux/` before the first build.

```bash
git clone https://github.com/42Paris/minilibx-linux.git minilibx-linux
```

The main Makefile then builds `libft`, the MiniLibX and the program.

### Compilation

```bash
make
```

| Rule          | Description                                                  |
|---------------|--------------------------------------------------------------|
| `make`        | Builds `libft`, the MiniLibX and the `cub3D` executable.     |
| `make clean`  | Removes the object files.                                    |
| `make fclean` | Removes the object files, `libft.a` and the executable.      |
| `make re`     | Rebuilds everything from scratch.                            |

The code is compiled with `cc -Wall -Wextra -Werror`, and running `make` again
without changes does not relink.

### Usage

```bash
./cub3D maps/subject.cub
```

| Key                 | Action                 |
|---------------------|------------------------|
| `W` / `S`           | Move forward / back    |
| `A` / `D`           | Move left / right      |
| `Left` / `Right`    | Turn the camera        |
| `ESC` or close (X)  | Quit                   |

### Scene file (`.cub`)

```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 225,30,0

        1111111111111111111111111
        1000000000110000000000001
        1011000001110000000000001
        1001000000000000000000001
111111111011000001110000000000001
100000000011000001110111111111111
11110111111111011100000010001
11110111111111011101010010001
11000000110101011100000010001
10000000000000001100000010001
10000000000000001101010010001
11000001110101011111011110N0111
11110111 1110101 101111010001
11111111 1111111 111111111111
```

- The six elements can come in any order, separated by any number of empty
  lines, and must all appear before the map.
- Textures must be readable `.xpm` files. Colors are `R,G,B` with each value
  from 0 to 255.
- The map uses `0` (floor), `1` (wall), spaces, and exactly one of `N`, `S`,
  `E`, `W` for the player's start position and direction. It must be the last
  thing in the file, with no empty line inside it, and it must be closed by
  walls. Lines may have different lengths.

### Tests

`maps/` contains the subject's map, a valid map with the elements shuffled and
14 invalid scenes (`maps/invalid_*.cub`): wrong colors, missing or duplicated
elements, a texture that does not exist, an open map, a hole made of spaces,
two players, no player, an empty line inside the map, content after the map,
and more. Every one of them should print `Error` and a message. To check for
leaks:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./cub3D maps/invalid_open.cub
```

The textures in `textures/` are simple placeholders (one color per direction)
that make it easy to see which face is being drawn.

## Technical choices

- **DDA (Digital Differential Analyzer).** Each ray walks the grid one cell
  border at a time, always stepping to the nearest border in x or y, until it
  enters a wall. The wall height uses the perpendicular distance to the camera
  plane, not the Euclidean distance, which removes the fisheye effect.
- **Camera as vectors.** The player has a position, a direction vector and a
  camera plane perpendicular to it. A plane length of 0.66 gives a field of
  view of about 66 degrees. Turning rotates both vectors with the same
  rotation matrix.
- **Texture convention.** Looking north you see the `NO` texture. The texture
  column is mirrored on the two faces that would otherwise appear flipped with
  the `map[y][x]` layout of the `.cub` file.
- **Frame buffer.** Each frame is drawn into an image in memory and sent to
  the window once, instead of drawing pixel by pixel on the window.
- **Map validation with flood fill.** The parser starts a flood fill from every
  walkable cell, not only from the player, so an open area that the player
  cannot reach is also rejected. Spaces and positions past the end of a short
  line count as outside the map.
- **One owner for each pointer.** The parser fills its own `t_data`.
  `parse_scene` then moves the grid and texture paths into the engine's `t_map`
  without copying them. If parsing fails, the parser frees everything itself
  and the engine's `t_map` stays empty, so nothing is freed twice.
- **Clean exit from any point.** The game struct starts zeroed, and `cleanup`
  only destroys what was actually created, so the same function works for a
  normal exit, `ESC`, the close button, or an error during start-up.

## Project structure

```
include/     cub3d.h (engine), parser.h and error_utils.h (parser)
src/         engine: main, window and textures, player, loop, events,
             movement, rendering, raycasting, wall drawing, utilities, cleanup
src/parsing/ parser, plus parse_scene.c, the bridge to the engine
libft/       the libft functions the project uses and get_next_line
maps/        test scenes
textures/    placeholder wall textures
```

## Resources

- [Lode's Computer Graphics Tutorial: Raycasting](https://lodev.org/cgtutor/raycasting.html)
  : the main reference for the DDA algorithm, the camera plane, the
  perpendicular distance and texture mapping.
- [MiniLibX documentation by Harm Smits](https://harm-smits.github.io/42docs/libs/minilibx)
  : images, the pixel address formula, hooks and events.
- [42Paris minilibx-linux](https://github.com/42Paris/minilibx-linux)
  : the MiniLibX sources and their man pages.
- [cub3D approach by fran byte](https://42-fran-byte-f94097.gitlab.io/docs/cub3d/cub3d-approach-en/)
  : an overview of how to organize the project and common pitfalls.
- [norminette](https://github.com/42School/norminette)
  : used to check every `.c` and `.h` file against the Norm.
- `man` pages for `open`, `read`, `close`, `malloc`, `free`, `exit`,
  `gettimeofday` and the math library.

### How AI was used

Claude (by Anthropic) was used during this project, as follows:

- **Rendering engine.** The first version of the engine files in `src/` was
  written with Claude from the requirements of the subject, then compiled and
  tested (headless display, valgrind, norminette). Claude was then used as a
  tutor to study that code line by line: a study plan, a beginner's guide to C,
  graphics and vector math, a video lesson with quizzes, and simulated defense
  questions. The study plan includes working through the formulas (DDA, field
  of view, texture coordinates, color encoding) by hand.
- **Integration.** Claude wrote the `parse_scene.c` bridge, merged the two
  Makefiles, assembled `libft/` around the existing `get_next_line`, added the
  missing 42 headers, wrote the test maps and placeholder textures, and ran the
  tests (compilation with warnings as errors, norminette, valgrind on valid and
  invalid scenes).
- **Tracking.** Claude built a shared panel listing every file and function,
  the contract between the two halves and a checklist for the defense.
