# Breakthrough

This repository contains a C++17 engine for **Breakthrough**, the two-player
board game. It builds an agent that selects moves; it does not provide a
graphical interface.

## The game

Breakthrough is played on an 8 × 8 board. Each player starts with two rows of
pawns on opposite sides. White moves toward Black's home edge, and Black moves
toward White's home edge. On a turn, a player advances one pawn one square
forward, or one square diagonally forward to capture an opposing pawn. A pawn
cannot move onto a square occupied by one of its own pawns.

A player wins by reaching the opponent's home edge with a pawn or by capturing
all of the opponent's pawns.

The standard rules only allow a diagonal move when it captures. The current
move generator also permits diagonal advances to empty squares.

## Engine

The agent represents the board with bitboards and searches moves using
alpha-beta pruning with iterative deepening. Its evaluation combines material,
positional, defensive, and offensive heuristics. The agent uses a 900 ms move
budget and reports its current best move as its search deepens.

### Docker

The included Dockerfile builds a portable Linux agent:

```sh
docker build -t breakthrough-agent .
```

The image starts the agent executable. Connect it to a game host that supplies
the expected standard-input protocol.

## Agent I/O

The agent communicates through standard input and output, so it is intended to
be run by a compatible game host. At startup it writes `1 1` as its coordinate
format declaration. It then reads the board dimensions and player ID (`0` for White), and
outputs moves as four space-separated, zero-based coordinates:

```text
x_from y_from x_to y_to
```

The process flushes each move as it is selected. It does not render a board or
provide an interactive human-play mode.
