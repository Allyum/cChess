//
// Created by rribe on 2/19/2025.
//

#ifndef TURN_H
#define TURN_H
#include "piece.h"
#include "board.h"

Piece select();

int isWhite(Piece piece);

void whitePlay(Piece **board);

void blackPlay(Piece **board);

void turn(Piece** board);

#endif //TURN_H
