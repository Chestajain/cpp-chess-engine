# C++ Chess Engine

A chess engine built from scratch in C++ featuring legal move generation, Minimax search with Alpha-Beta pruning, position evaluation, check/checkmate detection, FEN parsing, and move undo functionality.

## Features

* Complete chess board representation
* Legal move generation for all pieces
* Check, checkmate, and stalemate detection
* Minimax search algorithm
* Alpha-Beta pruning optimization
* Position evaluation based on material balance
* FEN (Forsyth–Edwards Notation) position loading
* Move execution and undo support
* Command-line gameplay against the engine
* Emscripten bindings for browser integration

## Algorithms Used

### Minimax Search

The engine explores possible future positions and selects the move that maximizes its evaluation while assuming the opponent plays optimally.

### Alpha-Beta Pruning

Alpha-Beta pruning eliminates branches that cannot influence the final decision, significantly reducing the number of positions searched.

### Static Evaluation

Positions are evaluated using piece values:

| Piece  | Value |
| ------ | ----- |
| Pawn   | 100   |
| Knight | 320   |
| Bishop | 330   |
| Rook   | 500   |
| Queen  | 900   |
| King   | 20000 |

## Build

### Linux / macOS

```bash
g++ *.cpp -std=c++17 -O2 -o chess
./chess
```

### Windows (MinGW)

```bash
g++ *.cpp -std=c++17 -O2 -o chess.exe
chess.exe
```

## Usage

Moves are entered using coordinate notation:

```text
e2e4
g1f3
e7e8q
```

Commands:

```text
undo
quit
exit
```

## Example

```text
White to move

Your move: e2e4

AI plays: e7e5
```

## Technologies

* C++
* STL
* Minimax
* Alpha-Beta Pruning
* Emscripten
* WebAssembly
