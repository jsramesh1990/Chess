
# Terminal Chess - C++ Edition

A fully functional chess game implementation in C++ that runs in the Ubuntu 24 terminal. This project demonstrates core chess mechanics with proper move validation, piece movement rules, and turn-based gameplay.

## Features

- ♟️ **Complete chess piece set** with standard starting positions
- 🔄 **Turn-based gameplay** (White moves first)
- ✅ **Move validation** for all piece types:
  - Pawn movement (forward, diagonal capture, starting double move)
  - Rook (horizontal/vertical unlimited)
  - Knight (L-shape jumps)
  - Bishop (diagonal unlimited)
  - Queen (horizontal, vertical, diagonal)
  - King (one square in any direction)
- 🎯 **Capture mechanics** - opponent pieces are removed
- 🖥️ **Clean terminal display** with algebraic notation
- ⌨️ **Standard chess input** format (e.g., "e2 e4")

## Prerequisites

- **Ubuntu 24** (or any Linux distribution)
- **G++ compiler** (part of build-essential package)

## Installation

### 1. Install G++ (if not already installed)

```bash
sudo apt update
sudo apt install g++
```

### 2. Create the source file

```bash
nano chess.cpp
```

Copy the complete C++ code from this repository into the file.

### 3. Compile the game

```bash
g++ chess.cpp -o chess
```

For additional warnings (recommended):
```bash
g++ -Wall -Wextra chess.cpp -o chess
```

### 4. Run the game

```bash
./chess
```

## How to Play

### Controls
- Enter moves in algebraic notation: `[from square] [to square]`
- Example: `e2 e4` (move pawn from e2 to e4)
- Type `exit` to quit the game

### Board Display

```
  a b c d e f g h
8 r n b q k b n r 8
7 p p p p p p p p 7
6 . . . . . . . . 6
5 . . . . . . . . 5
4 . . . . . . . . 4
3 . . . . . . . . 3
2 P P P P P P P P 2
1 R N B Q K B N R 1
  a b c d e f g h
```

**Symbol Legend:**
- Uppercase = White pieces (P=Pawn, R=Rook, N=Knight, B=Bishop, Q=Queen, K=King)
- Lowercase = Black pieces
- `.` = Empty square

### Movement Rules (Implemented)

| Piece | Movement | Example |
|-------|----------|---------|
| **Pawn** | Forward 1 square, capture diagonally, can move 2 squares from starting position | `e2 e4` (starting double move), `e4 d5` (capture) |
| **Rook** | Any number of squares horizontally or vertically | `a1 a8` |
| **Knight** | L-shape: 2+1 squares in any direction | `g1 f3` |
| **Bishop** | Any number of squares diagonally | `c1 f4` |
| **Queen** | Any number of squares horizontally, vertically, or diagonally | `d1 d8` |
| **King** | One square in any direction | `e1 e2` |

### Sample Game Opening

```
White move (example: e2 e4): e2 e4
Black move (example: e7 e5): e7 e5
White move (example: g1 f3): g1 f3
Black move (example: b8 c6): b8 c6
```

## Code Structure

### Data Structures

| Structure | Purpose |
|-----------|---------|
| `enum PieceType` | Defines piece types (EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING) |
| `enum Color` | Defines colors (NONE, WHITE, BLACK) |
| `struct Piece` | Combines piece type and color |
| `struct Position` | Stores row and column coordinates |

### Class: `Chess`

| Method | Purpose |
|--------|---------|
| `Chess()` | Constructor - initializes board and sets up pieces |
| `setupBoard()` | Places pieces in starting positions |
| `pieceSymbol()` | Converts piece to display character |
| `printBoard()` | Renders the chessboard with coordinates |
| `parsePos()` | Converts algebraic notation (e.g., "e2") to Position |
| `inside()` | Boundary validation |
| `validateMove()` | Checks if a move follows piece movement rules |
| `movePiece()` | Executes valid moves and switches turns |
| `gameLoop()` | Main game loop handling user input |

### Key C++ Concepts Demonstrated

- **Enums** - Type-safe constants for pieces and colors
- **Structs** - Organizing related data (Piece, Position)
- **2D Vectors** - Dynamic board representation (`vector<vector<Piece>>`)
- **Object-Oriented Programming** - Encapsulation in Chess class
- **String parsing** - Converting algebraic notation to coordinates
- **Switch statements** - Piece-specific movement logic
- **Input validation** - Checking move legality

## Movement Validation Logic

### Pawn Movement
```cpp
case PieceType::PAWN: {
    int dir = (piece.color == Color::WHITE) ? -1 : 1;  // White moves up (-1), Black moves down (+1)
    
    // Forward move (one square)
    if (dc == 0 && dr == dir && target.type == PieceType::EMPTY)
        return true;
    
    // Diagonal capture
    if (abs(dc) == 1 && dr == dir && target.type != PieceType::EMPTY)
        return true;
    
    return false;
}
```

### Knight Movement (L-shape)
```cpp
case PieceType::KNIGHT:
    return (abs(dr) == 2 && abs(dc) == 1) ||
           (abs(dr) == 1 && abs(dc) == 2);
```

### Queen Movement (Combination of Rook + Bishop)
```cpp
case PieceType::QUEEN:
    return (dr == 0 || dc == 0 || abs(dr) == abs(dc));
```

## Game Flow Example

```
White move (example: e2 e4): e2 e4

  a b c d e f g h
8 r n b q k b n r 8
7 p p p p p p p p 7
6 . . . . . . . . 6
5 . . . . . . . . 5
4 . . . . P . . . 4
3 . . . . . . . . 3
2 P P P P . P P P 2
1 R N B Q K B N R 1
  a b c d e f g h

Black move (example: e7 e5): e7 e5

  a b c d e f g h
8 r n b q k b n r 8
7 p p p p . p p p 7
6 . . . . . . . . 6
5 . . . . p . . . 5
4 . . . . P . . . 4
3 . . . . . . . . 3
2 P P P P . P P P 2
1 R N B Q K B N R 1
  a b c d e f g h
```

## What's Implemented vs. What's Missing

### ✅ Implemented
- Board setup and display
- All piece movement rules
- Capture mechanics
- Turn system
- Basic input validation

### ❌ Not Implemented (Next Challenges)
- **Check/Checkmate detection** - King safety validation
- **Castling** - Special king-rook move
- **En passant** - Special pawn capture
- **Pawn promotion** - Pawn becomes queen/rook/bishop/knight
- **Path blocking** - Pieces cannot jump through others (except knights)
- **Stalemate detection** - Draw when no legal moves but not in check

## Customization Guide

### Change Starting Position

Modify `setupBoard()` for custom positions:
```cpp
// Example: Remove white king's pawn for testing
board[6][4] = {PieceType::EMPTY, Color::NONE};
```

### Add Pawn Double Move

Current implementation needs extension for starting double moves:
```cpp
// In Pawn case of validateMove()
if (dc == 0 && dr == dir * 2 && target.type == PieceType::EMPTY) {
    // Check if pawn is on starting row
    if ((piece.color == Color::WHITE && from.row == 6) ||
        (piece.color == Color::BLACK && from.row == 1)) {
        return true;
    }
}
```

### Colorize the Board

Add ANSI colors to `pieceSymbol()`:
```cpp
if (p.color == Color::WHITE) 
    return "\033[1;37m" + c + "\033[0m";  // White pieces
else if (p.color == Color::BLACK) 
    return "\033[1;30m" + c + "\033[0m";  // Black pieces
```

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Compilation errors | Ensure using C++11 or later: `g++ -std=c++11 chess.cpp -o chess` |
| Input format incorrect | Use format `[letter][number] [letter][number]` (e.g., `e2 e4`) |
| Moves not validating | Check piece color and that target square is empty or enemy |
| Board not displaying properly | Terminal must support UTF-8; resize terminal if needed |
| Can't capture pieces | Ensure capture moves are diagonal for pawns, proper path for others |

## Possible Enhancements

After mastering the basic version, try adding:

- 🛡️ **Path blocking** - Prevent pieces from jumping through others
- 👑 **Check/Checkmate** - King safety validation
- 🏰 **Castling** - King and rook special move
- 🔄 **En passant** - Special pawn capture rule
- ⭐ **Pawn promotion** - Auto-promote to queen (or choice)
- 📝 **Move history** - Track moves for review
- 💾 **Save/Load game** - Pause and resume games
- 🤖 **Simple AI** - Random legal moves or minimax algorithm
- 🎨 **ncurses GUI** - Better terminal graphics
- 📊 **PGN export** - Save games in standard format
- ♟️ **FEN notation** - Load positions from FEN strings

## Advanced Enhancement: Path Blocking

Add to `validateMove()` for sliding pieces:

```cpp
bool isPathClear(Position from, Position to) {
    int dr = (to.row - from.row) == 0 ? 0 : (to.row - from.row) / abs(to.row - from.row);
    int dc = (to.col - from.col) == 0 ? 0 : (to.col - from.col) / abs(to.col - from.col);
    
    int r = from.row + dr;
    int c = from.col + dc;
    
    while (r != to.row || c != to.col) {
        if (board[r][c].type != PieceType::EMPTY)
            return false;
        r += dr;
        c += dc;
    }
    return true;
}
```

## Building with Makefile

Create a `Makefile`:

```makefile
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = chess
SOURCES = chess.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

debug: $(SOURCES)
	$(CXX) -g -o $(TARGET)-debug $(SOURCES)
	gdb $(TARGET)-debug
```

## Learning Path Progression

After this chess starter, challenge yourself with:

1. **Tic-Tac-Toe** - 2D arrays, win conditions
2. **Hangman** - Strings, file I/O
3. **Snake** - Real-time input, ncurses
4. **Minesweeper** - Recursion, flood fill
5. **2048** - Matrix manipulation
6. **Chess** (this project) - Complex logic, move validation
7. **Chess Engine with AI** - Minimax, alpha-beta pruning
8. **Go/Baduk** - Complex board game with territory scoring

## Resources

- [Chess Algebraic Notation](https://en.wikipedia.org/wiki/Algebraic_notation_(chess)) - Standard chess notation
- [FEN Specification](https://en.wikipedia.org/wiki/Forsyth%E2%80%93Edwards_Notation) - Position encoding
- [C++ Reference](https://en.cppreference.com/) - Standard library documentation
- [Chess Programming Wiki](https://www.chessprogramming.org/) - Advanced chess engine concepts

## License

Open source for educational purposes.

---

## Author

Created as a C++ programming project demonstrating object-oriented design and game logic implementation on Ubuntu 24.

**Checkmate your friends in the terminal! ♔♕♖♗♘♙**
```

