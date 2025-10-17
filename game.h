#ifndef GAME_H
#define GAME_H

#include <stdint.h>
#include <stdio.h>
#include "bitstuff.h"

typedef struct {
	uint64_t bpieces;
	uint64_t rpieces;
	uint64_t kings;
	int turn;
} GameState;

void InitializeGame(GameState *state);
void PrintBoard(GameState *state);
int IsValidMove(GameState *state, int from, int to);
int MakeMove(GameState *state, int from, int to);
int IsGameOver(GameState *state);

#endif
