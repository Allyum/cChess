#ifndef MOVES_H
#define MOVES_H

#include "board.h"

int checkDirection(int startPosx, int startPosy, int endPosx, int endPosy);

int pawnMove(Piece** board,Column startPosx, int startPosy, Column endPosx, int endPosy);

int jesterMove(Piece** board,Column startPosx, int startPosy, Column endPosx, int endPosy);

int bishopMove(Piece** board,Column startPosx, int startPosy, Column endPosx, int endPosy);

int knightMove(Piece** board,Column startPosx, int startPosy, Column endPosx, int endPosy);

int rookMove(Piece** board,Column startPosx, int startPosy, Column endPosx, int endPosy);

int kingMove(Piece** board,Column startPosx, int startPosy, Column endPosx, int endPosy);

int queenMove(Piece** board,Column startPosx, int startPosy, Column endPosx, int endPosy);

int limitMovement(Piece** board,Column startPosx, int startPosy, Column endPosx, int endPosy);

#endif //MOVES_H
