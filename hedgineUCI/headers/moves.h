#ifndef MOVES_H
#define MOVES_H

#include "structs.h"
#include "hash.h"
#include "output.h"

#ifdef DEBUG
	#include "debugmalloc.h"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>

squarenums makesquarenum(square a);

move initializemove(squarenums from, squarenums to, int promotion);

void setmove(move *m, square from, square to, int promotion);

//bits:
int makeMoveIfLegal(bitboard* board, const sidetomove tomove, const move m);

bitboard boardConvert(char board2d[12][12], int castling[4], squarenums enpass, sidetomove tomove);

void addPieceOnBoard(char board2d[12][12], u64 piece, char piecesymbol);

void boardConvertBack(char board2d[12][12], bitboard board);

bool compareBitMoveToMove(const bitMove bm, const move m);

move convertBitMoveToMove(const bitMove m);

bitMove convertMoveToBitMove(bitboard* board, sidetomove tomove, const move m);

bool lastMoveWasCapture(const bitboard* lastboard, const move m, const sidetomove tomove);

int pieceValue(int index);

void setMailBox(const bitboard* board);

void printMailBox();

void hashNullMove(bitboard* board);

bitUndo makeMove(bitboard* board, const bitMove* m);

void undoMove(bitboard* board, const bitMove* m, const bitUndo* u);

int attackValue(int from, int to);

#endif
