#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include "piece.h"
#include "board.h"
#include "turn.h"

int main() {
    Piece **board = generateEmptyBoard();
    resetBoardPiece(board);
    displayBoard(board);
    turn(board);
    deleteBoard(board);
    return 0;
}